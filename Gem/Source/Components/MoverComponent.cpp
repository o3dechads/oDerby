
#include <Source/Components/MoverComponent.h>

#include <AzCore/Debug/Trace.h>
#include <AzCore/Serialization/SerializeContext.h>
#include <AzCore/Serialization/EditContext.h>
#include <AzCore/RTTI/BehaviorContext.h>
#include <O3deUtils/Core/AzCoreUtils.h>
#include <O3deUtils/Core/AzCoreUtils.inl>
#include <AzCore/Component/TransformBus.h>
#include <AzFramework/Physics/Common/PhysicsSceneQueries.h>
#include <AzFramework/Physics/PhysicsScene.h>
#include <PhysX/CharacterControllerBus.h>
#include <AzFramework/Physics/CharacterBus.h>
#include <AzFramework/Physics/Character.h>
#include <AzCore/std/math.h>
#include <AzCore/std/algorithm.h>
#include <CppUtils/Core/Algorithm.h>
#include <GameState/GameStateRequestBus.h>
#include <Source/GameStates/GameOver.h>

namespace
{
    // @Christian: TODO: [techdebt][log] There might be a better way to control logs than this. The `AZLOG` macro does
    // have a tag you can specify, but it's disabled by default and I don't know how to enable them easily. But try to see
    // if we can use log tags rather than console variables like this. Also, one thing that's weird is that the `AZLOG` macro
    // doesn't let you specify the log level (info, warning, error, etc.).
    AZ_CVAR(bool, oDerby_moverComponent_enableInputLogs, false, nullptr, AZ::ConsoleFunctorFlags::Null, "Enables logs for local gameplay input values whenever ticked.");
}

AZ_INSTANTIATE_EBUS_MULTI_ADDRESS(ODERBY_API, oDerby::MoverNotificationInterface);

namespace oDerby
{
    AZ_COMPONENT_IMPL(MoverComponent, "MoverComponent", "{401F5608-412F-4FB0-B0F0-C6586A9C6040}");

    void MoverComponent::Reflect(AZ::ReflectContext* context)
    {
        if (AZ::SerializeContext* serializeContext = azrtti_cast<AZ::SerializeContext*>(context))
        {
            serializeContext->Class<MoverComponent, AZ::Component>()
                ->Version(1)
                ->Field("QueryOriginEntityRef", &MoverComponent::m_queryOriginEntityRef)
                ->Field("MoveInputSpeedX", &MoverComponent::m_moveInputSpeedX)
                ->Field("MoveInputSpeedY", &MoverComponent::m_moveInputSpeedY)
                ->Field("SlideForwardDir", &MoverComponent::m_slideForwardDir)
                ->Field("AutoSlideSpeed", &MoverComponent::m_autoSlideSpeed)
                ->Field("Gravity", &MoverComponent::m_gravity)
                ->Field("FinalRampLaunchMultiplier", &MoverComponent::m_finalRampLaunchMultiplier)
                ->Field("SteepnessSpeedMultiplier", &MoverComponent::m_steepnessSpeedMultiplier)
                ->Field("PreserveSpeedRatio", &MoverComponent::m_preserveSpeedRatio)
                ->Field("AirbornePreserveSpeedRatio", &MoverComponent::m_airbornePreserveSpeedRatio)
                ->Field("ObstaclePushBackVelocity", &MoverComponent::m_obstaclePushBackVelocity)
                ;

            if (AZ::EditContext* editContext = serializeContext->GetEditContext())
            {
                editContext->Class<MoverComponent>("MoverComponent", "[Description of functionality provided by this component]")
                    ->ClassElement(AZ::Edit::ClassElements::EditorData, "")
                    ->Attribute(AZ::Edit::Attributes::Category, "ComponentCategory")
                    ->Attribute(AZ::Edit::Attributes::Icon, "Icons/Components/Component_Placeholder.svg")
                    ->Attribute(AZ::Edit::Attributes::AppearsInAddComponentMenu, AZ_CRC_CE("Game"))
                    ->DataElement(AZ::Edit::UIHandlers::Default, &MoverComponent::m_queryOriginEntityRef, "QueryOriginEntityRef", "")
                    ->DataElement(AZ::Edit::UIHandlers::Default, &MoverComponent::m_moveInputSpeedX, "MoveInputSpeedX", "")
                    ->DataElement(AZ::Edit::UIHandlers::Default, &MoverComponent::m_moveInputSpeedY, "MoveInputSpeedY", "")
                    ->DataElement(AZ::Edit::UIHandlers::Default, &MoverComponent::m_slideForwardDir, "SlideForwardDir", "")
                    ->DataElement(AZ::Edit::UIHandlers::Default, &MoverComponent::m_autoSlideSpeed, "AutoSlideSpeed", "")
                    ->DataElement(AZ::Edit::UIHandlers::Default, &MoverComponent::m_gravity, "Gravity", "")
                    ->DataElement(AZ::Edit::UIHandlers::Default, &MoverComponent::m_finalRampLaunchMultiplier, "FinalRampLaunchMultiplier", "")
                    ->DataElement(AZ::Edit::UIHandlers::Default, &MoverComponent::m_steepnessSpeedMultiplier, "SteepnessSpeedMultiplier", "")
                    ->DataElement(AZ::Edit::UIHandlers::Default, &MoverComponent::m_preserveSpeedRatio, "PreserveSpeedRatio", "")
                    ->DataElement(AZ::Edit::UIHandlers::Default, &MoverComponent::m_airbornePreserveSpeedRatio, "AirbornePreserveSpeedRatio", "")
                    ->DataElement(AZ::Edit::UIHandlers::Default, &MoverComponent::m_obstaclePushBackVelocity, "ObstaclePushBackVelocity", "")
                    ;
            }
        }

        if (AZ::BehaviorContext* behaviorContext = azrtti_cast<AZ::BehaviorContext*>(context))
        {
            behaviorContext->Class<MoverComponent>("MoverComponent Group")
                ->Attribute(AZ::Script::Attributes::Category, "oDerby Gem Group")
                ;
        }
    }

    void MoverComponent::GetProvidedServices([[maybe_unused]] AZ::ComponentDescriptor::DependencyArrayType& provided)
    {
        provided.push_back(AZ_CRC_CE("MoverComponent"));
    }

    void MoverComponent::GetIncompatibleServices([[maybe_unused]] AZ::ComponentDescriptor::DependencyArrayType& incompatible)
    {
        incompatible.push_back(AZ_CRC_CE("MoverComponent"));
    }

    void MoverComponent::GetRequiredServices([[maybe_unused]] AZ::ComponentDescriptor::DependencyArrayType& required)
    {
        // @Christian: Note: We only use O3DE's character controller as a nice simple wrapper to PhysX's character controller. We ignore the additional features added on top.
        required.push_back(AZ_CRC_CE("PhysicsCharacterControllerService"));
    }

    void MoverComponent::GetDependentServices([[maybe_unused]] AZ::ComponentDescriptor::DependencyArrayType& dependent)
    {
    }

    void MoverComponent::Activate()
    {
        MoverRequestBus::Handler::BusConnect(GetEntityId());
        AZ::TickBus::Handler::BusConnect();
        TriggerDetectNotificationBus::Handler::BusConnect(GetEntityId());
    }

    void MoverComponent::Deactivate()
    {
        MoverRequestBus::Handler::BusDisconnect(GetEntityId());
        AZ::TickBus::Handler::BusDisconnect();
        TriggerDetectNotificationBus::Handler::BusDisconnect(GetEntityId());
    }

    void MoverComponent::TickGameplay(float deltaTime)
    {
        // Log current gameplay input values.
        if (oDerby_moverComponent_enableInputLogs)
        {
            AZStd::fixed_string<256> logString;

            logString += __func__;
            logString += " executing. `m_localGameplayInputs.m_moveForwardAxis`: '";

            {
                AZStd::fixed_string<32> valueString;
                AZStd::to_string(valueString, m_localGameplayInputs.m_moveForwardAxis);

                logString += valueString;
            }

            logString += "'. `m_localGameplayInputs.m_moveRightAxis`: '";

            {
                AZStd::fixed_string<32> valueString;
                AZStd::to_string(valueString, m_localGameplayInputs.m_moveRightAxis);

                logString += valueString;
            }

            logString += "'.";

            AZLOG_INFO(logString.data());
        }

        if (!m_isGameOver)
        {
            // Now, actually move the entity.
            if (GetIsGrounded())
            {
                TickGroundedMovement(deltaTime);
            }
            else
            {
                TickAirborneMovement(deltaTime);
            }
        }

        m_previousTickDeltaTime = deltaTime;
    }

    float MoverComponent::GetMoveForwardAxis() const
    {
        return m_localGameplayInputs.m_moveForwardAxis;
    }

    float MoverComponent::GetMoveRightAxis() const
    {
        return m_localGameplayInputs.m_moveRightAxis;
    }

    void MoverComponent::SetMoveForwardAxis(float newValue)
    {
        m_localGameplayInputs.m_moveForwardAxis = newValue;
    }

    void MoverComponent::SetMoveRightAxis(float newValue)
    {
        m_localGameplayInputs.m_moveRightAxis = newValue;
    }

    float MoverComponent::GetAutoSlideSpeed() const
    {
        return m_autoSlideSpeed;
    }

    void MoverComponent::SetAutoSlideSpeed(float newValue)
    {
        m_autoSlideSpeed = newValue;
    }

    float MoverComponent::GetMoveInputSpeedX() const
    {
        return m_moveInputSpeedX;
    }

    void MoverComponent::SetMoveInputSpeedX(float newValue)
    {
        m_moveInputSpeedX = newValue;
    }

    void MoverComponent::OnMovedThroughTrigger(const LmbrCentral::Tags& triggerEntityTags)
    {
        // @Christian: TODO: [techdebt] Move this gameplay logic of entering triggers outside of this mover component. This "mover" component is
        // starting to turn into a monolithic gameplay handling component. That's okay for now since it makes things really easy for this game jam, but
        // we should have a better design for our gameplay code.

        if (CppUtils::contains(triggerEntityTags, oDerbyTriggerObstacleTag))
        {
            OnEnteredObstacle();
        }

        if (CppUtils::contains(triggerEntityTags, oDerbyTriggerRampTag))
        {
            OnEnteredRamp();
        }
    }

    AZ::Vector3 MoverComponent::GetQueryOrigin() const
    {
        if (m_queryOriginEntityRef.IsValid())
        {
            AZ::Vector3 queryOrigin{};
            AZ::TransformBus::EventResult(queryOrigin, m_queryOriginEntityRef, &AZ::TransformBus::Events::GetWorldTranslation);
            return queryOrigin;
        }

        {
            AZStd::fixed_string<128> logString;

            logString += __func__;
            logString += ": Query location entity ref ID is invalid. Falling back on current entity's location.";

            AZLOG_WARN(logString.data());
        }

        AZ::Vector3 currentTranslation{};
        AZ::TransformBus::EventResult(currentTranslation, GetEntityId(), &AZ::TransformBus::Events::GetWorldTranslation);
        return currentTranslation;
    }

    void MoverComponent::OnEnteredRamp()
    {
        m_nextTickLaunchVelocity += GetUpDir() * m_currentTickNetMoveDisplacement.GetLength() * m_finalRampLaunchMultiplier;
        SetIsGrounded(false);
    }

    void MoverComponent::OnEnteredObstacle()
    {
        // TODO: untested
        m_nextTickLaunchVelocity += (m_slideForwardDir * -1) * m_obstaclePushBackVelocity;
    }

    void MoverComponent::OnGameOver()
    {
        // @Christian: [editor] Usages of the GameState gem are disabled in editor because the GameState gem does not provide an editor version of their target. So
        // their system component does not activate or anything.
#ifndef EDITOR
        GameState::GameStateRequests::CreateAndPushNewOverridableGameStateOfType<oDerby::GameStates::GameOver>();
#endif // #ifndef EDITOR
    }

    void MoverComponent::OnTick(float deltaTime, [[maybe_unused]] AZ::ScriptTimePoint time)
    {
        TickGameplay(deltaTime);
    }

    int MoverComponent::GetTickOrder()
    {
        return AZ::ComponentTickBus::TICK_GAME;
    }

    AZ::Vector3 MoverComponent::GetUpDir() const
    {
        return AZ::Vector3::CreateAxisZ(1);
    }

    AZ::Vector3 MoverComponent::GetCurrentSlideVelocity() const
    {
        AZ::Vector3 resultVelocity{};

        // Preserve momentum from previous tick's velocity.
        {
            resultVelocity = GetPreviousTickNetMoveVelocity() * m_preserveSpeedRatio;
        }

        // Apply auto-slide velocity.
        resultVelocity += m_slideForwardDir * m_autoSlideSpeed;

        // Apply speed multiplier for steeper slopes. We simply use the previous displacement vector to determine the "steepness" of
        // what we just moved on. The more downward the previous displacement vector is pointing, the steeper we consider it.
        {
            const AZ::Vector3 previousTickMoveDir = m_previousTickNetMoveDisplacement.GetNormalizedSafe();
            const float previousTickMoveDirUpComponent = previousTickMoveDir.Dot(GetUpDir());

            if (previousTickMoveDirUpComponent < 0)
            {
                const float steepnessAngle = AZStd::asin(-previousTickMoveDirUpComponent);
                const float steepnessRatio = steepnessAngle / AZ::Constants::HalfPi;

                constexpr float maxSteepAngleRatio = 5.f / 6.f; // 75 out of 90 degrees

                resultVelocity += resultVelocity * (std::min(maxSteepAngleRatio, steepnessRatio) * m_steepnessSpeedMultiplier);
            }
        }

        return resultVelocity;
    }

    AZ::Vector3 MoverComponent::GetCurrentFallVelocity() const
    {
        AZ::Vector3 resultVelocity{};

        // Preserve momentum from previous tick's velocity.
        {
            resultVelocity = GetPreviousTickNetMoveVelocity() * m_airbornePreserveSpeedRatio;
        }

        // Apply gravity.
        resultVelocity += (GetUpDir() * -1) * m_gravity;

        return resultVelocity;
    }

    AZ::Vector2 MoverComponent::GetGameplayInputVectorUnnormalized() const
    {
        return AZ::Vector2(m_localGameplayInputs.m_moveRightAxis, m_localGameplayInputs.m_moveForwardAxis);
    }

    AZ::Vector3 MoverComponent::GetPreviousTickNetMoveVelocity() const
    {
        if (m_previousTickDeltaTime == 0.f)
        {
            return {};
        }

        return m_previousTickNetMoveDisplacement / m_previousTickDeltaTime;
    }

    void MoverComponent::SetIsGrounded(bool newValue)
    {
        m_isGrounded = newValue;
    }

    bool MoverComponent::GetIsGrounded() const
    {
        return m_isGrounded;
    }

    void MoverComponent::TickGroundedMovement(float deltaTime)
    {
        // Initial writing of kinematic movement physics, very rough, very undocumented, very not handling edge cases, etc.:

        // @Christian: Note: We only use O3DE's character controller as a nice simple wrapper to PhysX's character controller. We ignore the additional features added on top.
        Physics::Character* character{};
        Physics::CharacterRequestBus::EventResult(character, GetEntityId(), &Physics::CharacterRequestBus::Events::GetCharacter);

        if (!character)
        {
            AZStd::fixed_string<256> logString;

            logString += __func__;
            logString += ": PhysX character is null!";

            AZLOG_ERROR(logString.data());
            return;
        }

        const AZ::Vector3 characterCenterPosition = character->GetCenterPosition();
        const AZ::Vector3 characterBasePosition = character->GetBasePosition();

        AZ::Vector2 moveAxisInputVector = GetGameplayInputVectorUnnormalized();

        const AZ::Vector3 inputVelocity = AZ::Vector3(moveAxisInputVector.m_x * m_moveInputSpeedX, moveAxisInputVector.m_y * m_moveInputSpeedY, 0.f);
        const AZ::Vector3 inputDisplacement = inputVelocity * deltaTime;

        const AZ::Vector3 slideVelocity = GetCurrentSlideVelocity();
        const AZ::Vector3 slideDisplacement = slideVelocity * deltaTime;

        const AZ::Vector3 launchVelocity = m_nextTickLaunchVelocity;
        const AZ::Vector3 launchDisplacement = launchVelocity * deltaTime;
        m_nextTickLaunchVelocity = AZ::Vector3{};

        const AZ::Vector3 combinedVelocity = inputVelocity + slideVelocity + launchVelocity;
        const AZ::Vector3 combinedDisplacement = inputDisplacement + slideDisplacement + launchDisplacement;

        // Start the ground scene cast at where we will be displaced in this tick.
        const AZ::Vector3 upDir = GetUpDir();
        const AZ::Vector3 groundCastStart = characterBasePosition + combinedDisplacement + (upDir * 10.f);
        constexpr float groundRayCastDistance = 200.f;

        AzPhysics::RayCastRequest groundRayCastRequest;
        groundRayCastRequest.m_start = groundCastStart;
        groundRayCastRequest.m_direction = upDir * -1;
        groundRayCastRequest.m_distance = groundRayCastDistance;
        groundRayCastRequest.m_collisionGroup = AzPhysics::CollisionGroup::All;
        groundRayCastRequest.m_queryType = AzPhysics::SceneQuery::QueryType::Static;
        groundRayCastRequest.m_filterCallback =
            [selfEntityId = GetEntityId()](const AzPhysics::SimulatedBody* body, const Physics::Shape* /*shape*/) -> AzPhysics::SceneQuery::QueryHitType
            {
                AZ_Assert(body, "Hit body shouldn't ever be null.");
                if (body->GetEntityId() == selfEntityId)
                {
                    return AzPhysics::SceneQuery::QueryHitType::None;
                }

                return AzPhysics::SceneQuery::QueryHitType::Block;
            };

        AzPhysics::SceneInterface* sceneInterface = AZ::Interface<AzPhysics::SceneInterface>::Get();
        if (!sceneInterface)
        {
            return;
        }

        AzPhysics::SceneHandle sceneHandle = sceneInterface->GetSceneHandle(AzPhysics::DefaultPhysicsSceneName);
        if (sceneHandle == AzPhysics::InvalidSceneHandle)
        {
            return;
        }

        AzPhysics::SceneQueryHits hits = sceneInterface->QueryScene(sceneHandle, &groundRayCastRequest);

        AZ_Assert(hits.m_hits.size() <= 1, "We only did not query for multiple hits.");
        if (hits.m_hits.empty())
        {
            return;
        }

        const AzPhysics::SceneQueryHit& hit = hits.m_hits.at(0);

        AZ::Vector3 queryStartToHitPositionDelta = hit.m_position - groundCastStart;

        AZ::Vector3 positionPreMove = character->GetBasePosition();

        // Finally, move ourselves, snapping to the ground using our results from the scene cast, and with our displacements applied.
        character->Move(queryStartToHitPositionDelta + combinedDisplacement, deltaTime);

        AZ::Vector3 positionPostMove = character->GetBasePosition();

        const AZ::Vector3 actualDisplacement = positionPostMove - positionPreMove;

        m_currentTickNetMoveDisplacement = actualDisplacement;

        {
            AZStd::fixed_string<128> logString;

            logString += "actualDisplacement.m_z: ";
            AZStd::fixed_string<32> valueString;
            AZStd::to_string(valueString, actualDisplacement.m_z);

            logString += valueString;
            AZLOG_INFO(logString.data());
        }

        MoverNotificationBus::Event(GetEntityId(), &MoverNotificationBus::Events::OnMoved, actualDisplacement);

        m_previousTickNetMoveDisplacement = actualDisplacement;
        m_previousTickGroundNormal = hit.m_normal;
    }

    void MoverComponent::TickAirborneMovement(float deltaTime)
    {
        // @Christian: Note: We only use O3DE's character controller as a nice simple wrapper to PhysX's character controller. We ignore the additional features added on top.
        Physics::Character* character{};
        Physics::CharacterRequestBus::EventResult(character, GetEntityId(), &Physics::CharacterRequestBus::Events::GetCharacter);

        if (!character)
        {
            AZStd::fixed_string<256> logString;

            logString += __func__;
            logString += ": PhysX character is null!";

            AZLOG_ERROR(logString.data());
            return;
        }

        const AZ::Vector3 characterCenterPosition = character->GetCenterPosition();
        const AZ::Vector3 characterBasePosition = character->GetBasePosition();

        AZ::Vector2 moveAxisInputVector = GetGameplayInputVectorUnnormalized();

        const AZ::Vector3 inputVelocity = AZ::Vector3(moveAxisInputVector.m_x * m_moveInputSpeedX, moveAxisInputVector.m_y * m_moveInputSpeedY, 0.f);
        const AZ::Vector3 inputDisplacement = inputVelocity * deltaTime;

        const AZ::Vector3 fallVelocity = GetCurrentFallVelocity();
        const AZ::Vector3 fallDisplacement = fallVelocity * deltaTime;

        const AZ::Vector3 launchVelocity = m_nextTickLaunchVelocity;
        const AZ::Vector3 launchDisplacement = launchVelocity * deltaTime;
        m_nextTickLaunchVelocity = AZ::Vector3{};

        const AZ::Vector3 combinedVelocity = inputVelocity + fallVelocity + launchVelocity;
        const AZ::Vector3 combinedDisplacement = inputDisplacement + fallDisplacement + launchDisplacement;

        AZ::Vector3 positionPreMove = character->GetBasePosition();

        character->Move(combinedDisplacement, deltaTime);

        AZ::Vector3 positionPostMove = character->GetBasePosition();

        const AZ::Vector3 actualDisplacement = positionPostMove - positionPreMove;

        m_currentTickNetMoveDisplacement = actualDisplacement;

        {
            AZStd::fixed_string<128> logString;

            logString += "actualDisplacement.m_z: ";
            AZStd::fixed_string<32> valueString;
            AZStd::to_string(valueString, actualDisplacement.m_z);

            logString += valueString;
            AZLOG_INFO(logString.data());
        }

        MoverNotificationBus::Event(GetEntityId(), &MoverNotificationBus::Events::OnMoved, actualDisplacement);

        const AZ::Vector3 actualNetVelocity = actualDisplacement / deltaTime;
        if (actualNetVelocity.GetLengthSq() < AZStd::pow(10.f, 2.f)) // GAME OVER CONDITION
        {
            m_isGameOver = true;
            OnGameOver();
        }

        m_previousTickNetMoveDisplacement = actualDisplacement;
        m_previousTickGroundNormal = AZ::Vector3{};
    }
}

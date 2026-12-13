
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

namespace
{
    // @Christian: TODO: [techdebt][log] There might be a better way to control logs than this. The `AZLOG` macro does
    // have a tag you can specify, but it's disabled by default and I don't know how to enable them easily. But try to see
    // if we can use log tags rather than console variables like this. Also, one thing that's weird is that the `AZLOG` macro
    // doesn't let you specify the log level (info, warning, error, etc.).
    AZ_CVAR(bool, oDerby_moverComponent_enableInputLogs, false, nullptr, AZ::ConsoleFunctorFlags::Null, "Enables logs for local gameplay input values whenever ticked.");
}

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
                ;

            if (AZ::EditContext* editContext = serializeContext->GetEditContext())
            {
                editContext->Class<MoverComponent>("MoverComponent", "[Description of functionality provided by this component]")
                    ->ClassElement(AZ::Edit::ClassElements::EditorData, "")
                    ->Attribute(AZ::Edit::Attributes::Category, "ComponentCategory")
                    ->Attribute(AZ::Edit::Attributes::Icon, "Icons/Components/Component_Placeholder.svg")
                    ->Attribute(AZ::Edit::Attributes::AppearsInAddComponentMenu, AZ_CRC_CE("Game"))
                    ->DataElement(AZ::Edit::UIHandlers::Default, &MoverComponent::m_queryOriginEntityRef, "Query Origin Entity Ref", "")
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
        required.push_back(AZ_CRC_CE("PhysicsCharacterControllerService"));
    }

    void MoverComponent::GetDependentServices([[maybe_unused]] AZ::ComponentDescriptor::DependencyArrayType& dependent)
    {
    }

    void MoverComponent::Activate()
    {
        MoverRequestBus::Handler::BusConnect(GetEntityId());
        AZ::TickBus::Handler::BusConnect();
    }

    void MoverComponent::Deactivate()
    {
        MoverRequestBus::Handler::BusDisconnect(GetEntityId());
        AZ::TickBus::Handler::BusDisconnect();
    }

    void MoverComponent::TickGameplay(float deltaTime) const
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

        // Now, actually move the entity.

        //const AZ::Vector3 trackForwardDir = AZ::Vector3::CreateAxisY(1);

        // Initial writing of kinematic movement physics, very rough, very undocumented, very not handling edge cases, etc.:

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

        AZ::Vector2 moveAxisInputVector = AZ::Vector2(m_localGameplayInputs.m_moveRightAxis, m_localGameplayInputs.m_moveForwardAxis);
        constexpr float maxMoveSpeed = 4.f;

        const AZ::Vector3 inputVelocity = AZ::Vector3(moveAxisInputVector.GetNormalizedSafe(), 0.f) * maxMoveSpeed;
        const AZ::Vector3 inputDisplacement = inputVelocity * deltaTime;

        // Start the ground scene cast at where we will be displaced in this tick.
        const AZ::Vector3 upDir = AZ::Vector3::CreateAxisZ(1);
        const AZ::Vector3 groundCastStart = characterBasePosition + inputDisplacement + (upDir * 0.1f);
        constexpr float groundRayCastDistance = 100.f;

        AzPhysics::RayCastRequest groundRayCastRequest;
        groundRayCastRequest.m_start = groundCastStart;
        groundRayCastRequest.m_direction = upDir * -1;
        groundRayCastRequest.m_distance = groundRayCastDistance;
        groundRayCastRequest.m_collisionGroup = AzPhysics::CollisionGroup::All;
        groundRayCastRequest.m_queryType = AzPhysics::SceneQuery::QueryType::Static;
        groundRayCastRequest.m_filterCallback =
            [selfEntityId = GetEntityId()](const AzPhysics::SimulatedBody* body, const Physics::Shape* /*shape*/) -> AzPhysics::SceneQuery::QueryHitType
            {
                if (!body)
                {
                    return AzPhysics::SceneQuery::QueryHitType::Block;
                }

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

        AzPhysics::SceneQueryHit& hit = hits.m_hits.at(0);

        AZ::Vector3 hitPositionToCurrentQueryOriginDelta = hit.m_position - groundCastStart;

        // Finally, move ourselves, snapping to the ground using our results from the scene cast, and with input displacement applied.
        character->Move(hitPositionToCurrentQueryOriginDelta + inputDisplacement, deltaTime);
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

            AZLOG_INFO(logString.data());
        }

        AZ::Vector3 currentTranslation{};
        AZ::TransformBus::EventResult(currentTranslation, GetEntityId(), &AZ::TransformBus::Events::GetWorldTranslation);
        return currentTranslation;
    }

    void MoverComponent::OnTick(float deltaTime, [[maybe_unused]] AZ::ScriptTimePoint time)
    {
        TickGameplay(deltaTime);
    }

    int MoverComponent::GetTickOrder()
    {
        return AZ::ComponentTickBus::TICK_GAME;
    }
}


#include <Source/Components/TriggerDetectComponent.h>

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
#include <PhysX/ColliderComponentBus.h>
#include <LmbrCentral/Scripting/TagComponentBus.h>
#include <CppUtils/Core/Algorithm.h>

namespace
{
}

AZ_INSTANTIATE_EBUS_MULTI_ADDRESS(ODERBY_API, oDerby::TriggerDetectNotificationInterface);

namespace oDerby
{
    AZ_COMPONENT_IMPL(TriggerDetectComponent, "TriggerDetectComponent", "{FA5B8C43-1633-4371-8138-BFB64C1F1238}");

    void TriggerDetectComponent::Reflect(AZ::ReflectContext* context)
    {
        if (AZ::SerializeContext* serializeContext = azrtti_cast<AZ::SerializeContext*>(context))
        {
            serializeContext->Class<TriggerDetectComponent, AZ::Component>()
                ->Version(1)
                ->Field("SelfColliderEntityRef", &TriggerDetectComponent::m_selfColliderEntityRef)
                ;

            if (AZ::EditContext* editContext = serializeContext->GetEditContext())
            {
                editContext->Class<TriggerDetectComponent>("TriggerDetectComponent", "[Description of functionality provided by this component]")
                    ->ClassElement(AZ::Edit::ClassElements::EditorData, "")
                    ->Attribute(AZ::Edit::Attributes::Category, "ComponentCategory")
                    ->Attribute(AZ::Edit::Attributes::Icon, "Icons/Components/Component_Placeholder.svg")
                    ->Attribute(AZ::Edit::Attributes::AppearsInAddComponentMenu, AZ_CRC_CE("Game"))
                    ->DataElement(AZ::Edit::UIHandlers::Default, &TriggerDetectComponent::m_selfColliderEntityRef, "Self Collider Entity Ref", "")
                    ;
            }
        }

        if (AZ::BehaviorContext* behaviorContext = azrtti_cast<AZ::BehaviorContext*>(context))
        {
            behaviorContext->Class<TriggerDetectComponent>("TriggerDetectComponent Group")
                ->Attribute(AZ::Script::Attributes::Category, "oDerby Gem Group")
                ;
        }
    }

    void TriggerDetectComponent::GetProvidedServices([[maybe_unused]] AZ::ComponentDescriptor::DependencyArrayType& provided)
    {
        provided.push_back(AZ_CRC_CE("TriggerDetectComponent"));
    }

    void TriggerDetectComponent::GetIncompatibleServices([[maybe_unused]] AZ::ComponentDescriptor::DependencyArrayType& incompatible)
    {
        incompatible.push_back(AZ_CRC_CE("TriggerDetectComponent"));
    }

    void TriggerDetectComponent::GetRequiredServices([[maybe_unused]] AZ::ComponentDescriptor::DependencyArrayType& required)
    {
        required.push_back(AZ_CRC_CE("MoverComponent"));
    }

    void TriggerDetectComponent::GetDependentServices([[maybe_unused]] AZ::ComponentDescriptor::DependencyArrayType& dependent)
    {
    }

    void TriggerDetectComponent::Activate()
    {
        TriggerDetectRequestBus::Handler::BusConnect(GetEntityId());
        MoverNotificationBus::Handler::BusConnect(GetEntityId());
    }

    void TriggerDetectComponent::Deactivate()
    {
        TriggerDetectRequestBus::Handler::BusDisconnect(GetEntityId());
        MoverNotificationBus::Handler::BusDisconnect(GetEntityId());
    }

    void TriggerDetectComponent::OnMoved(const AZ::Vector3& displacement)
    {
        const AZ::Transform colliderTransform = GetSelfColliderTransform();

        const AZ::Vector3 preMovePos = colliderTransform.GetTranslation() - displacement;

        AzPhysics::ShapeCastRequest shapeCastRequest;

        shapeCastRequest.m_start = colliderTransform;
        shapeCastRequest.m_start.SetTranslation(preMovePos);

        shapeCastRequest.m_direction = displacement.GetNormalizedSafe();
        shapeCastRequest.m_distance = displacement.GetLength();
        shapeCastRequest.m_shapeConfiguration = GetSelfShapeColliderPair().second;
        shapeCastRequest.m_collisionGroup = AzPhysics::CollisionGroup::All;
        shapeCastRequest.m_queryType = AzPhysics::SceneQuery::QueryType::Static;
        shapeCastRequest.m_reportMultipleHits = true;
        shapeCastRequest.m_filterCallback =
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

        AzPhysics::SceneQueryHits hits = sceneInterface->QueryScene(sceneHandle, &shapeCastRequest);

        for (const AzPhysics::SceneQueryHit& hit : hits.m_hits)
        {
            const AZ::EntityId hitEntityId = hit.m_entityId;

            const LmbrCentral::Tags hitEntityTags = GetTags(hitEntityId);

            if (CppUtils::contains(hitEntityTags, oDerbyTriggerTag))
            {
                TriggerDetectNotificationBus::Event(GetEntityId(), &TriggerDetectNotificationBus::Events::OnMovedThroughTrigger, hitEntityTags);
            }
        }
    }

    AzPhysics::ShapeColliderPair TriggerDetectComponent::GetSelfShapeColliderPair() const
    {
        if (m_selfColliderEntityRef.IsValid())
        {
            AzPhysics::ShapeColliderPairList shapeConfigurations{};
            PhysX::ColliderComponentRequestBus::EventResult(shapeConfigurations, m_selfColliderEntityRef, &PhysX::ColliderComponentRequestBus::Events::GetShapeConfigurations);
            if (shapeConfigurations.empty())
            {
                AZStd::fixed_string<128> logString;

                logString += __func__;
                logString += ": Found no colliders. Returning empty collider.";

                AZLOG_ERROR(logString.data());
                return {};
            }

            if (shapeConfigurations.size() > 1)
            {
                AZStd::fixed_string<128> logString;

                logString += __func__;
                logString += ": Found more than 1 collider. Returning the first collider.";

                AZLOG_ERROR(logString.data());
            }

            return shapeConfigurations.at(0);
        }

        {
            AZStd::fixed_string<128> logString;

            logString += __func__;
            logString += ": Self collider entity ref ID is invalid. Returning empty collider.";

            AZLOG_ERROR(logString.data());
        }

        return {};
    }

    AZ::Transform TriggerDetectComponent::GetSelfColliderTransform() const
    {
        if (m_selfColliderEntityRef.IsValid())
        {
            AZ::Transform result{};
            AZ::TransformBus::EventResult(result, m_selfColliderEntityRef, &AZ::TransformBus::Events::GetWorldTM);
            return result;
        }

        {
            AZStd::fixed_string<128> logString;

            logString += __func__;
            logString += ": Self collider entity ref ID is invalid. Falling back on current entity's transform.";

            AZLOG_WARN(logString.data());
        }

        AZ::Transform currentTransform{};
        AZ::TransformBus::EventResult(currentTransform, GetEntityId(), &AZ::TransformBus::Events::GetWorldTM);
        return currentTransform;
    }

    LmbrCentral::Tags TriggerDetectComponent::GetTags(const AZ::EntityId entityId)
    {
        // @Christian: TODO: [todo][techdebt][tag] Use a proper "gameplay tag" system instead of LmbrCentral's tag component.
        LmbrCentral::Tags result{};
        LmbrCentral::TagComponentRequestBus::EventResult(result, entityId, &LmbrCentral::TagComponentRequestBus::Handler::GetTags);
        return result;
    }
}


#pragma once

#include <AzCore/Component/Component.h>
#include <oDerby/TriggerDetectInterface.h>
#include <oDerby/MoverInterface.h>
#include <AzCore/Math/Vector3.h>
#include <AzCore/Math/Transform.h>
#include <AzFramework/Physics/Common/PhysicsTypes.h>
#include <LmbrCentral/Scripting/TagComponentBus.h>

namespace oDerby
{
    // @Christian: TODO: [techdebt][tag] Use a proper "gameplay tag" system instead of LmbrCentral's tag component.
    constexpr LmbrCentral::Tag oDerbyTriggerTag = AZ_CRC_CE("oDerby.Trigger");

    //! @class TriggerDetectComponent
    class TriggerDetectComponent
        : public AZ::Component
        , protected TriggerDetectRequestBus::Handler
        , protected MoverNotificationBus::Handler
    {
    public:

        AZ_COMPONENT_DECL(TriggerDetectComponent);

        //! Component descriptor interface.
        //! @{
        static void Reflect(AZ::ReflectContext* context);
        static void GetProvidedServices(AZ::ComponentDescriptor::DependencyArrayType& provided);
        static void GetIncompatibleServices(AZ::ComponentDescriptor::DependencyArrayType& incompatible);
        static void GetRequiredServices(AZ::ComponentDescriptor::DependencyArrayType& required);
        static void GetDependentServices(AZ::ComponentDescriptor::DependencyArrayType& dependent);
        //! @}

    protected:

        //! AZ::Component protected overrides.
        //! @{
        void Activate() override;
        void Deactivate() override;
        //! @}

        //! TriggerDetectRequestBus::Handler overrides.
        //! @{
        //! @}

        //! MoverNotificationBus::Handler overrides.
        //! @{
        void OnMoved(const AZ::Vector3& displacement) override;
        //! @}

        AzPhysics::ShapeColliderPair GetSelfShapeColliderPair() const;

        AZ::Transform GetSelfColliderTransform() const;

        static LmbrCentral::Tags GetTags(const AZ::EntityId entityId);

    private:

        AZ::EntityId m_selfColliderEntityRef{};
    };
}

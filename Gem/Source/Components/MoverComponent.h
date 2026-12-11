
#pragma once

#include <AzCore/Component/Component.h>
#include <oDerby/MoverInterface.h>
#include <AzCore/Component/TickBus.h>

namespace oDerby
{
    //! @class MoverComponent
    //! @brief Local gameplay functionality of movement. This is driven by local input values and manually ticked which
    //! can be controlled by the `MoverRequestBus`.
    class MoverComponent
        : public AZ::Component
        , protected MoverRequestBus::Handler
        , private AZ::TickBus::Handler
    {
    public:

        AZ_COMPONENT_DECL(MoverComponent);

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

        //! MoverRequestBus::Handler overrides.
        //! @{
        void TickGameplay(float deltaTime) const override;
        float GetMoveForwardAxis() const override;
        float GetMoveRightAxis() const override;
        void SetMoveForwardAxis(float newValue) override;
        void SetMoveRightAxis(float newValue) override;
        //! @}

        AZ::Vector3 GetQueryOrigin() const;

    private:

        //! AZ::TickBus::Handler overrides.
        //! @{
        void OnTick(float deltaTime, AZ::ScriptTimePoint time) override;
        int GetTickOrder() override;
        //! @}

    private:

        AZ::EntityId m_queryOriginEntityRef;

        //! @brief Local values that will determine the gameplay of this component whenever ticked.
        struct
        {
            float m_moveForwardAxis = 0.f;
            float m_moveRightAxis = 0.f;
        } m_localGameplayInputs;
    };
}

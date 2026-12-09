
#pragma once

#include <AzCore/Component/Component.h>

#include <oDerbyBus.h>
#include <CryCommon/CrySystemBus.h>

namespace oDerby
{
    class oDerbySystemComponent
        : public AZ::Component
        , protected oDerbyRequestBus::Handler
        , protected CrySystemEventBus::Handler
    {
    public:
        AZ_COMPONENT_DECL(oDerbySystemComponent);

        oDerbySystemComponent();
        ~oDerbySystemComponent() override;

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
        void Init() override;
        void Activate() override;
        void Deactivate() override;
        //! @}

        //! CrySystemEventBus::Handler overrides.
        //! @{
        void OnCrySystemInitialized(ISystem&, const SSystemInitParams&) override;
        //! @}
    };
}

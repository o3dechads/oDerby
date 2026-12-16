
#pragma once

#include <AzCore/Component/Component.h>
#include <AzCore/EBus/Event.h>

namespace oDerby
{
    class SnowFeatureLevelComponent
        : public AZ::Component
    {
    public:

        AZ_COMPONENT_DECL(SnowFeatureLevelComponent);

        //! Component descriptor interface.
        //! @{
        static void Reflect(AZ::ReflectContext* context);
        static void GetProvidedServices(AZ::ComponentDescriptor::DependencyArrayType& provided);
        static void GetIncompatibleServices(AZ::ComponentDescriptor::DependencyArrayType& incompatible);
        static void GetRequiredServices(AZ::ComponentDescriptor::DependencyArrayType& required);
        static void GetDependentServices(AZ::ComponentDescriptor::DependencyArrayType& dependent);
        //! @}

    protected:

        //! AZ::Component overrides.
        //! @{
        void Activate() override;
        void Deactivate() override;
        //! @}

    private:
        void LoadPassTemplateMappings();

        AZ::Event<>::Handler m_loadTemplatesHandler;
    };
}

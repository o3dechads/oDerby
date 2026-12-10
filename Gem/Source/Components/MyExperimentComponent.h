
#pragma once

#include <AzCore/Component/Component.h>
#include <oDerby/MyExperimentInterface.h>

namespace oDerby
{
    class MyExperimentComponent
        : public AZ::Component
        , protected MyExperimentRequestBus::Handler
    {
    public:

        AZ_COMPONENT_DECL(MyExperimentComponent);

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

        //! MyExperimentRequestBus::Handler overrides.
        //! @{
        AZ::EntityId GetMyEntity() const override;
        //! @}

    private:
        AZ::EntityId m_myEntity;
    };
}

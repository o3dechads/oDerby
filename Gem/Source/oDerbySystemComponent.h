
#pragma once

#include <AzCore/Component/Component.h>

#include <oDerby/oDerbyBus.h>

namespace oDerby
{
    class oDerbySystemComponent
        : public AZ::Component
        , protected oDerbyRequestBus::Handler
    {
    public:
        AZ_COMPONENT_DECL(oDerbySystemComponent);

        static void Reflect(AZ::ReflectContext* context);

        static void GetProvidedServices(AZ::ComponentDescriptor::DependencyArrayType& provided);
        static void GetIncompatibleServices(AZ::ComponentDescriptor::DependencyArrayType& incompatible);
        static void GetRequiredServices(AZ::ComponentDescriptor::DependencyArrayType& required);
        static void GetDependentServices(AZ::ComponentDescriptor::DependencyArrayType& dependent);

        oDerbySystemComponent();
        ~oDerbySystemComponent();

    protected:
        ////////////////////////////////////////////////////////////////////////
        // oDerbyRequestBus interface implementation

        ////////////////////////////////////////////////////////////////////////

        ////////////////////////////////////////////////////////////////////////
        // AZ::Component interface implementation
        void Init() override;
        void Activate() override;
        void Deactivate() override;
        ////////////////////////////////////////////////////////////////////////
    };
}


#pragma once

#include <AzCore/Component/Component.h>
#if AZ_TRAIT_CLIENT
#include <Source/Client/Input/ClientMoverInputInjector.h>
#endif // #if AZ_TRAIT_CLIENT

namespace oDerby
{
    //! @class MoverClientInputInjectorComponent
    //! @brief Listens for local input events and injects values into the `MoverComponent` via the `MoverRequestBus`.
    class MoverClientInputInjectorComponent
        : public AZ::Component
    {
    public:

        AZ_COMPONENT_DECL(MoverClientInputInjectorComponent);

        MoverClientInputInjectorComponent();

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

#if AZ_TRAIT_CLIENT
        //! @brief The local input listening code, isolated from any multiplayer component logic.
        ClientMoverInputInjector m_implementation;
#endif // #if AZ_TRAIT_CLIENT
    };
}

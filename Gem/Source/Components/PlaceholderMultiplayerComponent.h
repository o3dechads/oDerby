
#pragma once

#include <Source/AutoGen/PlaceholderMultiplayerComponent.AutoComponent.h>
#include <Multiplayer/MultiplayerTypes.h>

namespace oDerby
{
    //! @class PlaceholderMultiplayerComponent
    //! @brief
    class PlaceholderMultiplayerComponent
        : public PlaceholderMultiplayerComponentBase
    {
    public:
        AZ_MULTIPLAYER_COMPONENT(PlaceholderMultiplayerComponent, s_placeholderMultiplayerComponentConcreteUuid, PlaceholderMultiplayerComponentBase);

        //! Component descriptor interface.
        //! @{
        static void Reflect(AZ::ReflectContext* context);
        static void GetRequiredServices(AZ::ComponentDescriptor::DependencyArrayType& required);
        static void GetDependentServices(AZ::ComponentDescriptor::DependencyArrayType& dependent);
        //! @}

        //! PlaceholderMultiplayerComponentBase public overrides.
        //! @{
        void OnActivate(Multiplayer::EntityIsMigrating entityIsMigrating) override;
        void OnDeactivate(Multiplayer::EntityIsMigrating entityIsMigrating) override;
        //! @}
    };
}

#include <Source/Components/PlaceholderMultiplayerComponentController.h>

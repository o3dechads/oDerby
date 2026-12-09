
#pragma once

#include <Source/AutoGen/PlaceholderMultiplayerComponent.AutoComponent.h>
#include <Multiplayer/MultiplayerTypes.h>

namespace oDerby
{
    class PlaceholderMultiplayerComponent;
}

namespace oDerby
{
    //! @class PlaceholderMultiplayerComponentController
    class PlaceholderMultiplayerComponentController
        : public PlaceholderMultiplayerComponentControllerBase
    {
    public:
        explicit PlaceholderMultiplayerComponentController(PlaceholderMultiplayerComponent& parent);

        //! PlaceholderMultiplayerComponentControllerBase public overrides.
        //! @{
        void OnActivate(Multiplayer::EntityIsMigrating entityIsMigrating) override;
        void OnDeactivate(Multiplayer::EntityIsMigrating entityIsMigrating) override;
        //! @}

    protected:
        AZ_INLINE ComponentType& GetOwnerCasted()
        {
            return static_cast<ComponentType&>(GetOwner());
        }
    };
}

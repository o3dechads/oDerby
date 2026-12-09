
#include <Source/Components/PlaceholderMultiplayerComponentController.h>

#include <Source/Components/PlaceholderMultiplayerComponent.h>
#include <AzCore/Component/Entity.h>

namespace oDerby
{
    PlaceholderMultiplayerComponentController::PlaceholderMultiplayerComponentController(PlaceholderMultiplayerComponent& parent)
        : PlaceholderMultiplayerComponentControllerBase(parent)
    {
    }

    void PlaceholderMultiplayerComponentController::OnActivate([[maybe_unused]] Multiplayer::EntityIsMigrating entityIsMigrating)
    {
    }

    void PlaceholderMultiplayerComponentController::OnDeactivate([[maybe_unused]] Multiplayer::EntityIsMigrating entityIsMigrating)
    {
    }
}

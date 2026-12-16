
#include <Source/Client/Input/RestartLevelInputListener.h>

#include <AzCore/Component/TickBus.h>
#include <AzCore/Console/ILogger.h>
#include <AzCore/std/string/string.h>
#include <AzFramework/API/ApplicationAPI.h>
#include <AzFramework/Input/Channels/InputChannel.h>
#include <AzFramework/Input/Devices/Keyboard/InputDeviceKeyboard.h>
#include <GameState/GameStateRequestBus.h>
#include <O3deUtils/Misc/LevelSystemUtils.h>
#include <Source/GameStates/GameOver.h>

namespace oDerby
{
    // ==================================================================================================
    // Construction
    // ==================================================================================================

    // UI priority: R is seen before gameplay listeners, but debug UI (ImGui) still gets first claim on typing.
    // Not auto-connected: the owning system component connects it on Activate.
    RestartLevelInputListener::RestartLevelInputListener()
        : AzFramework::InputChannelEventListener(GetPriorityUI(), false)
    {
    }

    // ==================================================================================================
    // Input
    // ==================================================================================================

    bool RestartLevelInputListener::OnInputChannelEventFiltered(const AzFramework::InputChannel& inputChannel)
    {
        if (inputChannel.GetInputChannelId() == AzFramework::InputDeviceKeyboard::Key::AlphanumericR
            && inputChannel.IsStateBegan())
        {
            // Restart on the next tick, not inside input dispatch: unloading the level destroys entities whose
            // components are listening for input right now.
            AZ::TickBus::QueueFunction(&RestartLevelInputListener::RestartCurrentLevel);
        }

        // Never consume the key: anything else listening for R still gets it.
        return false;
    }

    // ==================================================================================================
    // Restart
    // ==================================================================================================

    void RestartLevelInputListener::RestartCurrentLevel()
    {
        AzFramework::ILevelSystemLifecycle* levelSystem = AzFramework::LevelSystemLifecycleInterface::Get();
        if (!levelSystem || !levelSystem->IsLevelLoaded())
        {
            AZLOG_INFO("`RestartCurrentLevel`: No level is loaded. Doing nothing.");
            return;
        }

        // Copy the name: unloading the level clears the level system's own copy.
        const AZStd::string levelName = levelSystem->GetCurrentLevelName();

        // GameState gem calls are left out of the editor build, as elsewhere in this gem: it has no editor version of its target.
#ifndef EDITOR
        // A finished run leaves `GameOver` on the stack. Pop it and anything above it. (Popping "until of type" with no
        // such state on the stack would pop the whole stack, hence the check.)
        if (GameState::GameStateRequests::DoesStackContainGameStateOfType<GameStates::GameOver>())
        {
            GameState::GameStateRequests::PopActiveGameStateUntilOfType<GameStates::GameOver>();
            GameState::GameStateRequestBus::Broadcast(&GameState::GameStateRequests::PopActiveGameState);
        }
#endif // #ifndef EDITOR

        AZLOG_INFO("`RestartCurrentLevel`: Restarting level '%s'.", levelName.c_str());

        // The level system unloads the current level before loading, so the same level comes back from scratch.
        O3deUtils::TryLoadLevel(levelName);
    }
}

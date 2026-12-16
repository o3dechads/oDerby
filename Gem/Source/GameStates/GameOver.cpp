
#include <Source/GameStates/GameOver.h>

#include <oDerby/SettingsRegistryAccessors.h>
#if AZ_TRAIT_CLIENT
#include <LyShine/Bus/UiCanvasManagerBus.h>
#include <LyShine/Bus/UiCanvasBus.h>
#include <O3deUtils/Misc/Client/CanvasUtils.h>
#include <LyShine/Bus/UiCursorBus.h>
#include <oDerby/Client/UiActionNames.h>
#endif // #if AZ_TRAIT_CLIENT
#include <AzCore/Console/ILogger.h>
#include <AzCore/Component/ComponentApplicationBus.h>
#include <oDerby/LevelNames.h>
#include <O3deUtils/Misc/LevelSystemUtils.h>
#include <O3deUtils/Misc/MultiplayerUtils.h>
#include <Multiplayer/IMultiplayer.h>
#include <AzNetworking/ConnectionLayer/ConnectionEnums.h>
#include <O3deUtils/Core/AzCoreUtils.h>
#include <CryCommon/ISystem.h>
#include <GameState/GameStateRequestBus.h>
#include <oDerby/AudioCommandInterface.h>

namespace oDerby::GameStates
{
#if AZ_TRAIT_CLIENT
    void GameOver::OnAction([[maybe_unused]] AZ::EntityId entityId, const LyShine::ActionName& actionName)
    {
        {
            AZStd::fixed_string<128> logString;

            logString += '`';
            logString += __func__;
            logString += "` called.";
            logString += ' ';
            logString += "Entity id: ";
            logString += O3deUtils::EntityIdToString(entityId);
            logString += ".";
            logString += ' ';
            logString += "Action name: '";
            logString += actionName;
            logString += "'.";

            AZLOG_INFO(logString.data());
        }

        AudioCommandRequests::PlayAudioByTag(AZ_CRC_CE("oDerby.Audio.UiClick"));

        // @Christian: [editor] Usages of the GameState gem are disabled in editor because the GameState gem does not provide an editor version of their target. So
        // their system component does not activate or anything.
#ifndef EDITOR
            // First, pop any game states on top of the `GameOver` state.
        GameState::GameStateRequests::PopActiveGameStateUntilOfType<GameOver>();

        // Now, pop the `GameOver` state itself.
        GameState::GameStateRequestBus::Broadcast(&GameState::GameStateRequests::PopActiveGameState);

        // @Christian: [ui][bug[engine]] Note: When the game is shutdown, we get the assertion message: "The following font is being freed but still in use by a FontFamily". This is
        // okay. It's not caused by anything we're doing wrong. I debugged it, and all of the shared pointers to the loaded `FontFamily` get destructed and its ref count
        // decrements to zero, but it seems to be an engine but that `AZ::AtomFont::ReleaseFontFamily` is not getting called (which the code says it should be getting
        // called automatically when the "final FontFamily shared_ptr is destroyed"), so dangling pointers remain in their `AZ::AtomFont::m_fontFamilyReverseLookup` data
        // member. Dangling pointers sound bad, but it doesn't seem to be affecting our end product, the game is being shutdown anyway in this example and the `AZ::AtomFont` object
        // itself is in the process of destructing, so those dangling pointers are going to go away anyways right after. I guess the concern would be about possible crashes before
        // this point though. I guess there is a brief moment (maybe a few ticks Idk) where these dangling pointers are just hanging out.
#endif // #ifndef EDITOR

#if 0 // Retry button is disabled and now just behaves as main menu button for now since we need to make it properly reload the level. See TODO below.
        if (actionName == UiActionNames::GameOver_Retry)
        {
            // Make sure we aren't connected to any server before loading new levels.
            if (O3deUtils::IsClient())
            {
                AZStd::fixed_string<128> logString;
                logString += "Disconnecting from the server we're currently connected to, before loading to the new level.";
                AZLOG_INFO(logString.data());

                O3deUtils::GetMultiplayerAsserted().Terminate(AzNetworking::DisconnectReason::TerminatedByUser);
            }

#if AZ_TRAIT_SERVER
            // Make sure we are hosting before loading any network levels.
            if (!O3deUtils::IsHosting())
            {
                O3deUtils::PerformHostCommand();
            }
#endif // #if AZ_TRAIT_SERVER

            // @Christian: TODO: Can't load level that is already loaded!! We need to address this for a proper game loop!
            constexpr AZStd::string_view levelNameToLoad = LevelNames::SkiSlopeLevel;

            // Actually load the level now.
            O3deUtils::TryLoadLevel(levelNameToLoad);
            return;
        }
        else if (actionName == UiActionNames::GameOver_MainMenu)
#endif 0 // #if 0
        {
            // Make sure we aren't connected to any server before loading new levels.
            if (O3deUtils::IsClient())
            {
                AZStd::fixed_string<128> logString;
                logString += "Disconnecting from the server we're currently connected to, before loading to the new level.";
                AZLOG_INFO(logString.data());

                O3deUtils::GetMultiplayerAsserted().Terminate(AzNetworking::DisconnectReason::TerminatedByUser);
            }

            constexpr AZStd::string_view levelNameToLoad = LevelNames::MainMenuLevel;

            // Actually load the level now.
            O3deUtils::TryLoadLevel(levelNameToLoad);
            return;
        }
    }
#endif // #if AZ_TRAIT_CLIENT

    void GameOver::OnPushed()
    {
        GameState::IGameState::OnPushed();

#if AZ_TRAIT_CLIENT
        AZ_Assert(!m_canvasEntityId.IsValid(), "The current canvas entity ID should not have been set to anything yet!");

        // Note: [local_multiplayer] When it comes to stage selection, we want the UI to fill the entire screen, as this is a state of
        // the game where both players should see the same thing. They have to decide which stage they want to select together.
        UiCanvasManagerBus::BroadcastResult(m_canvasEntityId, &UiCanvasManagerBus::Events::LoadCanvas,
            AZStd::string(SettingsRegistryAccessors::Canvases::GetGameOverCanvasPathname()));
        if (!m_canvasEntityId.IsValid())
        {
            AZStd::fixed_string<256> message;
            message += "Failed to load canvas '";
            message += SettingsRegistryAccessors::Canvases::GetGameOverCanvasPathname();
            message += "'.";

            AZLOG_ERROR(message.data());
            return;
        }

        UiCanvasBus::Event(m_canvasEntityId, &UiCanvasInterface::SetEnabled, true);
#endif // #if AZ_TRAIT_CLIENT
    }

    void GameOver::OnPopped()
    {
#if AZ_TRAIT_CLIENT
        O3deUtils::UnloadCanvasIfStillActive(m_canvasEntityId);
        m_canvasEntityId = AZ::EntityId{AZ::EntityId::InvalidEntityId};
#endif // #if AZ_TRAIT_CLIENT

        GameState::IGameState::OnPopped();
    }

    void GameOver::OnEnter()
    {
        GameState::IGameState::OnEnter();

#if AZ_TRAIT_CLIENT
        UiCursorBus::Broadcast(&UiCursorInterface::IncrementVisibleCounter);

        if (m_canvasEntityId.IsValid())
        {
            UiCanvasNotificationBus::Handler::BusConnect(m_canvasEntityId);
        }
#endif // #if AZ_TRAIT_CLIENT
    }

    void GameOver::OnExit()
    {
#if AZ_TRAIT_CLIENT
        UiCursorBus::Broadcast(&UiCursorInterface::DecrementVisibleCounter);
        UiCanvasNotificationBus::Handler::BusDisconnect(m_canvasEntityId);
#endif // #if AZ_TRAIT_CLIENT

        GameState::IGameState::OnExit();
    }

    void GameOver::OnUpdate()
    {
        GameState::IGameState::OnUpdate();
    }
}

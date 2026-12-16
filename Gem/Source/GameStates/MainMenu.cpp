
#include <Source/GameStates/MainMenu.h>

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
#include <oDerby/AudioCommandInterface.h>

namespace oDerby::GameStates
{
#if AZ_TRAIT_CLIENT
    void MainMenu::OnAction([[maybe_unused]] AZ::EntityId entityId, const LyShine::ActionName& actionName)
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

        if (actionName == UiActionNames::MainMenu_Play)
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

            constexpr AZStd::string_view levelNameToLoad = LevelNames::SkiSlopeLevel;

            // Actually load the level now.
            O3deUtils::TryLoadLevel(levelNameToLoad);
            return;
        }
        else if (actionName == UiActionNames::MainMenu_Quit)
        {
            ISystem* system = GetISystem();
            AZ_Assert(system, "Shouldn't ever be null.");
            system->Quit();
            return;
        }
    }
#endif // #if AZ_TRAIT_CLIENT

    void MainMenu::OnPushed()
    {
        GameState::IGameState::OnPushed();

#if AZ_TRAIT_CLIENT
        AZ_Assert(!m_canvasEntityId.IsValid(), "The current canvas entity ID should not have been set to anything yet!");

        // Note: [local_multiplayer] When it comes to stage selection, we want the UI to fill the entire screen, as this is a state of
        // the game where both players should see the same thing. They have to decide which stage they want to select together.
        UiCanvasManagerBus::BroadcastResult(m_canvasEntityId, &UiCanvasManagerBus::Events::LoadCanvas,
            AZStd::string(SettingsRegistryAccessors::Canvases::GetMainMenuCanvasPathname()));
        if (!m_canvasEntityId.IsValid())
        {
            AZStd::fixed_string<256> message;
            message += "Failed to load canvas '";
            message += SettingsRegistryAccessors::Canvases::GetMainMenuCanvasPathname();
            message += "'.";

            AZLOG_ERROR(message.data());
            return;
        }

        UiCanvasBus::Event(m_canvasEntityId, &UiCanvasInterface::SetEnabled, true);
#endif // #if AZ_TRAIT_CLIENT
    }

    void MainMenu::OnPopped()
    {
#if AZ_TRAIT_CLIENT
        O3deUtils::UnloadCanvasIfStillActive(m_canvasEntityId);
        m_canvasEntityId = AZ::EntityId{AZ::EntityId::InvalidEntityId};
#endif // #if AZ_TRAIT_CLIENT

        GameState::IGameState::OnPopped();
    }

    void MainMenu::OnEnter()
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

    void MainMenu::OnExit()
    {
#if AZ_TRAIT_CLIENT
        UiCursorBus::Broadcast(&UiCursorInterface::DecrementVisibleCounter);
        UiCanvasNotificationBus::Handler::BusDisconnect(m_canvasEntityId);
#endif // #if AZ_TRAIT_CLIENT

        GameState::IGameState::OnExit();
    }

    void MainMenu::OnUpdate()
    {
        GameState::IGameState::OnUpdate();
    }
}

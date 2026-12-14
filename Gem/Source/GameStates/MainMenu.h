
#pragma once

#include <GameState/GameState.h>
#include <AzCore/Component/EntityId.h>
#if AZ_TRAIT_CLIENT
#include <LyShine/Bus/UiCanvasBus.h>
#endif // #if AZ_TRAIT_CLIENT

namespace oDerby::GameStates
{
    //! @class MainMenu
    class MainMenu
        : public GameState::IGameState
#if AZ_TRAIT_CLIENT
        , protected UiCanvasNotificationBus::Handler
#endif // #if AZ_TRAIT_CLIENT
    {
    public:

        AZ_CLASS_ALLOCATOR(GameStates::MainMenu, AZ::SystemAllocator);

        AZ_RTTI(GameStates::MainMenu, "{9704FC67-7C1F-496E-A779-09E914E6C0A2}", GameState::IGameState);

    protected:

#if AZ_TRAIT_CLIENT
        //! UiCanvasNotificationBus::Handler overrides.
        //! @{
        void OnAction(AZ::EntityId entityId, const LyShine::ActionName& actionName) override;
        //! @}
#endif // #if AZ_TRAIT_CLIENT

    protected:

        //! GameState::IGameState protected overrides.
        //! @{
        void OnPushed() override;
        void OnPopped() override;
        void OnEnter() override;
        void OnExit() override;
        void OnUpdate() override;
        //! @}

    private:

        AZ::EntityId m_canvasEntityId{AZ::EntityId::InvalidEntityId};
    };
}

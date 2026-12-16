
#pragma once

#if !AZ_TRAIT_CLIENT
#error "This file assumes it's being used for client code."
#endif // #if !AZ_TRAIT_CLIENT

#ifdef IMGUI_ENABLED
#include <ImGuiBus.h>

namespace oDerby
{
    //! @class oDerbyImGuiMenu
    //! @brief The "oDerby" menu in the ImGui main menu bar (Home key in the launchers).
    //! Its "Sleigh Tuning" window edits the sleigh speed and the left-right speed live, on every mover in the
    //! level, and shows the live left-right axis input. A level reload (R) brings back the level's own values.
    class oDerbyImGuiMenu
        : private ImGui::ImGuiUpdateListenerBus::Handler
    {
    public:

        void Activate();
        void Deactivate();

    private:

        //! ImGui::ImGuiUpdateListenerBus::Handler private overrides.
        //! @{
        void OnImGuiMainMenuUpdate() override;
        void OnImGuiUpdate() override;
        //! @}

        void DrawSleighTuningWindow();

    private:

        bool m_showSleighTuning = false;
    };
}
#endif // #ifdef IMGUI_ENABLED

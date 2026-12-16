
#include <Source/Client/Debug/oDerbyImGuiMenu.h>

#ifdef IMGUI_ENABLED
#include <imgui/imgui.h>
#include <oDerby/MoverInterface.h>

namespace oDerby
{
    namespace
    {
        // Slider ranges, around the level's values (sleigh speed 0.25, left-right speed 0.2).
        // Ctrl+click a slider to type a value outside its range.
        constexpr float SleighSpeedMax = 1.0f;
        constexpr float LeftRightSpeedMax = 1.0f;
    }

    // ==================================================================================================
    // Lifecycle
    // ==================================================================================================

    void oDerbyImGuiMenu::Activate()
    {
        ImGui::ImGuiUpdateListenerBus::Handler::BusConnect();
    }

    void oDerbyImGuiMenu::Deactivate()
    {
        ImGui::ImGuiUpdateListenerBus::Handler::BusDisconnect();
    }

    // ==================================================================================================
    // Main menu bar
    // ==================================================================================================

    void oDerbyImGuiMenu::OnImGuiMainMenuUpdate()
    {
        if (ImGui::BeginMenu("oDerby"))
        {
            ImGui::MenuItem("Sleigh Tuning", nullptr, &m_showSleighTuning);
            ImGui::EndMenu();
        }
    }

    // ==================================================================================================
    // Windows
    // ==================================================================================================

    void oDerbyImGuiMenu::OnImGuiUpdate()
    {
        if (m_showSleighTuning)
        {
            DrawSleighTuningWindow();
        }
    }

    void oDerbyImGuiMenu::DrawSleighTuningWindow()
    {
        if (ImGui::Begin("oDerby Sleigh Tuning", &m_showSleighTuning, ImGuiWindowFlags_AlwaysAutoResize))
        {
            if (!MoverRequestBus::HasHandlers())
            {
                ImGui::TextUnformatted("No sleigh in this level. Press Play first.");
            }
            else
            {
                // The values shown are read back from a mover; a change goes to every mover in the level.
                float sleighSpeed = 0.f;
                MoverRequestBus::BroadcastResult(sleighSpeed, &MoverRequestBus::Events::GetAutoSlideSpeed);
                if (ImGui::SliderFloat("Sleigh speed", &sleighSpeed, 0.f, SleighSpeedMax, "%.3f"))
                {
                    MoverRequestBus::Broadcast(&MoverRequestBus::Events::SetAutoSlideSpeed, sleighSpeed);
                }

                float leftRightSpeed = 0.f;
                MoverRequestBus::BroadcastResult(leftRightSpeed, &MoverRequestBus::Events::GetMoveInputSpeedX);
                if (ImGui::SliderFloat("Left-right speed", &leftRightSpeed, 0.f, LeftRightSpeedMax, "%.3f"))
                {
                    MoverRequestBus::Broadcast(&MoverRequestBus::Events::SetMoveInputSpeedX, leftRightSpeed);
                }

                // The axis itself is player input, written every frame, so it is shown and not edited.
                float leftRightAxis = 0.f;
                MoverRequestBus::BroadcastResult(leftRightAxis, &MoverRequestBus::Events::GetMoveRightAxis);
                ImGui::Text("Left-right axis input: %+.2f", leftRightAxis);

                ImGui::Separator();
                ImGui::TextDisabled("Live values: R (restart) brings back the level's own.");
            }
        }
        ImGui::End();
    }
}
#endif // #ifdef IMGUI_ENABLED


#pragma once

#include <AzCore/Component/Component.h>

#include <oDerbyBus.h>
#include <CryCommon/CrySystemBus.h>
#if AZ_TRAIT_CLIENT && !defined(EDITOR)
#include <Source/Client/Input/RestartLevelInputListener.h>
#endif // #if AZ_TRAIT_CLIENT && !defined(EDITOR)
#if AZ_TRAIT_CLIENT && defined(IMGUI_ENABLED)
#include <Source/Client/Debug/oDerbyImGuiMenu.h>
#endif // #if AZ_TRAIT_CLIENT && defined(IMGUI_ENABLED)

namespace oDerby
{
    class oDerbySystemComponent
        : public AZ::Component
        , protected oDerbyRequestBus::Handler
        , protected CrySystemEventBus::Handler
    {
    public:
        AZ_COMPONENT_DECL(oDerbySystemComponent);

        oDerbySystemComponent();
        ~oDerbySystemComponent() override;

        //! Component descriptor interface.
        //! @{
        static void Reflect(AZ::ReflectContext* context);
        static void GetProvidedServices(AZ::ComponentDescriptor::DependencyArrayType& provided);
        static void GetIncompatibleServices(AZ::ComponentDescriptor::DependencyArrayType& incompatible);
        static void GetRequiredServices(AZ::ComponentDescriptor::DependencyArrayType& required);
        static void GetDependentServices(AZ::ComponentDescriptor::DependencyArrayType& dependent);
        //! @}

    protected:

        //! AZ::Component protected overrides.
        //! @{
        void Init() override;
        void Activate() override;
        void Deactivate() override;
        //! @}

        //! CrySystemEventBus::Handler overrides.
        //! @{
        void OnCrySystemInitialized(ISystem&, const SSystemInitParams&) override;
        //! @}

    private:

#if AZ_TRAIT_CLIENT && !defined(EDITOR)
        //! Global "R" key that restarts the current level (game launchers only, not the editor).
        RestartLevelInputListener m_restartLevelInputListener;
#endif // #if AZ_TRAIT_CLIENT && !defined(EDITOR)

#if AZ_TRAIT_CLIENT && defined(IMGUI_ENABLED)
        //! The "oDerby" ImGui menu: live sleigh tuning.
        oDerbyImGuiMenu m_imGuiMenu;
#endif // #if AZ_TRAIT_CLIENT && defined(IMGUI_ENABLED)
    };
}

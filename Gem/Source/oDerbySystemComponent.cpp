
#include <Source/oDerbySystemComponent.h>

#include <oDerbyTypeIds.h>
#include <AzCore/Serialization/SerializeContext.h>
#include <Source/AutoGen/AutoComponentTypes.h>
#if AZ_TRAIT_CLIENT
#include <LyShine/Bus/UiCursorBus.h>
#endif // #if AZ_TRAIT_CLIENT
#include <oDerby/SettingsRegistryAccessors.h>
#include <AzCore/Component/TickBus.h>

namespace oDerby
{
    AZ_COMPONENT_IMPL(oDerbySystemComponent, "oDerbySystemComponent",
        oDerbySystemComponentTypeId);

    void oDerbySystemComponent::Reflect(AZ::ReflectContext* context)
    {
        if (auto serializeContext = azrtti_cast<AZ::SerializeContext*>(context))
        {
            serializeContext->Class<oDerbySystemComponent, AZ::Component>()
                ->Version(0)
                ;
        }
    }

    void oDerbySystemComponent::GetProvidedServices(AZ::ComponentDescriptor::DependencyArrayType& provided)
    {
        provided.push_back(AZ_CRC_CE("oDerbyService"));
    }

    void oDerbySystemComponent::GetIncompatibleServices(AZ::ComponentDescriptor::DependencyArrayType& incompatible)
    {
        incompatible.push_back(AZ_CRC_CE("oDerbyService"));
    }

    void oDerbySystemComponent::GetRequiredServices([[maybe_unused]] AZ::ComponentDescriptor::DependencyArrayType& required)
    {
    }

    void oDerbySystemComponent::GetDependentServices([[maybe_unused]] AZ::ComponentDescriptor::DependencyArrayType& dependent)
    {
        // @Christian: TODO: [todo][techdebt][workaround][engine] Fix this properly with an engine pull request to allow multiplayer components to exist in
        // multiple gems without worrying about the order that they are registered in. We add this dependency on the multiplayer system component to make sure
        // it activates (and registers its multiplayer components) before we activate (and register our multiplayer components). In editor, it seems that
        // the O3deFramework_Misc system component activates before the Multiplayer system component, but the opposite happens in non-editor. This would cause the
        // net component IDs to get mismatched between the different targets, and then testing dedicated server in editor would break.
        dependent.push_back(AZ_CRC_CE("MultiplayerService"));
    }

    oDerbySystemComponent::oDerbySystemComponent()
    {
        if (oDerbyInterface::Get() == nullptr)
        {
            oDerbyInterface::Register(this);
        }
    }

    oDerbySystemComponent::~oDerbySystemComponent()
    {
        if (oDerbyInterface::Get() == this)
        {
            oDerbyInterface::Unregister(this);
        }
    }

    void oDerbySystemComponent::Init()
    {
    }

    void oDerbySystemComponent::Activate()
    {
        oDerbyRequestBus::Handler::BusConnect();

        // Register our auto-components.
        RegisterMultiplayerComponents();

        CrySystemEventBus::Handler::BusConnect();

#if AZ_TRAIT_CLIENT && !defined(EDITOR)
        m_restartLevelInputListener.Connect();
#endif // #if AZ_TRAIT_CLIENT && !defined(EDITOR)

#if AZ_TRAIT_CLIENT && defined(IMGUI_ENABLED)
        m_imGuiMenu.Activate();
#endif // #if AZ_TRAIT_CLIENT && defined(IMGUI_ENABLED)
    }

    void oDerbySystemComponent::Deactivate()
    {
#if AZ_TRAIT_CLIENT && defined(IMGUI_ENABLED)
        m_imGuiMenu.Deactivate();
#endif // #if AZ_TRAIT_CLIENT && defined(IMGUI_ENABLED)

#if AZ_TRAIT_CLIENT && !defined(EDITOR)
        m_restartLevelInputListener.Disconnect();
#endif // #if AZ_TRAIT_CLIENT && !defined(EDITOR)

        oDerbyRequestBus::Handler::BusDisconnect();

        CrySystemEventBus::Handler::BusDisconnect();
    }

    void oDerbySystemComponent::OnCrySystemInitialized(ISystem&, const SSystemInitParams&)
    {
#if AZ_TRAIT_CLIENT
        // Schedule UI cursor to be set after this event is finished broadcasting, because we want our code to happen after `LyShineSystemComponent`'s callback.
        AZ::TickBus::QueueFunction(
            []()
            {
                UiCursorBus::Broadcast(&UiCursorInterface::SetUiCursor, SettingsRegistryAccessors::UI::GetCursorTexturePathname().data());
            }
        );
#endif // #if AZ_TRAIT_CLIENT
    }
}

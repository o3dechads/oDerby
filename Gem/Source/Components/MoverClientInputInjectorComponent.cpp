
#include <Source/Components/MoverClientInputInjectorComponent.h>

#include <AzCore/Serialization/SerializeContext.h>
#include <AzCore/Serialization/EditContext.h>
#include <AzCore/RTTI/BehaviorContext.h>

namespace oDerby
{
    AZ_COMPONENT_IMPL(MoverClientInputInjectorComponent, "MoverClientInputInjectorComponent", "{6BCD5E3F-4BA9-4913-8DE7-881AE83B27C8}");

    MoverClientInputInjectorComponent::MoverClientInputInjectorComponent()
#if AZ_TRAIT_CLIENT
        : m_implementation(*this)
#endif // #if AZ_TRAIT_CLIENT
    {
    }

    void MoverClientInputInjectorComponent::Reflect(AZ::ReflectContext* context)
    {
        if (AZ::SerializeContext* serializeContext = azrtti_cast<AZ::SerializeContext*>(context))
        {
            serializeContext->Class<MoverClientInputInjectorComponent, AZ::Component>()
                ->Version(1)
                ;

            if (AZ::EditContext* editContext = serializeContext->GetEditContext())
            {
                editContext->Class<MoverClientInputInjectorComponent>("MoverClientInputInjectorComponent", "[Description of functionality provided by this component]")
                    ->ClassElement(AZ::Edit::ClassElements::EditorData, "")
                    ->Attribute(AZ::Edit::Attributes::Category, "ComponentCategory")
                    ->Attribute(AZ::Edit::Attributes::Icon, "Icons/Components/Component_Placeholder.svg")
                    ->Attribute(AZ::Edit::Attributes::AppearsInAddComponentMenu, AZ_CRC_CE("Game"))
                    ;
            }
        }

        if (AZ::BehaviorContext* behaviorContext = azrtti_cast<AZ::BehaviorContext*>(context))
        {
            behaviorContext->Class<MoverClientInputInjectorComponent>("MoverClientInputInjectorComponent Group")
                ->Attribute(AZ::Script::Attributes::Category, "oDerby Gem Group")
                ;
        }
    }

    void MoverClientInputInjectorComponent::GetProvidedServices([[maybe_unused]] AZ::ComponentDescriptor::DependencyArrayType& provided)
    {
    }

    void MoverClientInputInjectorComponent::GetIncompatibleServices([[maybe_unused]] AZ::ComponentDescriptor::DependencyArrayType& incompatible)
    {
    }

    void MoverClientInputInjectorComponent::GetRequiredServices([[maybe_unused]] AZ::ComponentDescriptor::DependencyArrayType& required)
    {
#if AZ_TRAIT_CLIENT
        ClientMoverInputInjector::GetRequiredServices(required);
#endif // #if AZ_TRAIT_CLIENT
    }

    void MoverClientInputInjectorComponent::GetDependentServices([[maybe_unused]] AZ::ComponentDescriptor::DependencyArrayType& dependent)
    {
#if AZ_TRAIT_CLIENT
        ClientMoverInputInjector::GetDependentServices(dependent);
#endif // #if AZ_TRAIT_CLIENT
    }

    void MoverClientInputInjectorComponent::Activate()
    {
#if AZ_TRAIT_CLIENT
        m_implementation.OnActivate();
#endif // #if AZ_TRAIT_CLIENT
    }

    void MoverClientInputInjectorComponent::Deactivate()
    {
#if AZ_TRAIT_CLIENT
        m_implementation.OnDeactivate();
#endif // #if AZ_TRAIT_CLIENT
    }
}

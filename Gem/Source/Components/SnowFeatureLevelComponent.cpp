
#include <Source/Components/SnowFeatureLevelComponent.h>

#include <AzCore/Serialization/SerializeContext.h>
#include <AzCore/Serialization/EditContext.h>
#include <AzCore/RTTI/BehaviorContext.h>

namespace oDerby
{
    AZ_COMPONENT_IMPL(SnowFeatureLevelComponent, "SnowFeatureLevelComponent", "{EC99C62B-1D4D-4370-9375-A032B6A2559F}");

    void SnowFeatureLevelComponent::Reflect(AZ::ReflectContext* context)
    {
        if (AZ::SerializeContext* serializeContext = azrtti_cast<AZ::SerializeContext*>(context))
        {
            serializeContext->Class<SnowFeatureLevelComponent, AZ::Component>()
                ->Version(1)
                ;

            if (AZ::EditContext* editContext = serializeContext->GetEditContext())
            {
                editContext->Class<SnowFeatureLevelComponent>("SnowFeatureLevelComponent", "[Description of functionality provided by this component]")
                    ->ClassElement(AZ::Edit::ClassElements::EditorData, "")
                    ->Attribute(AZ::Edit::Attributes::Category, "ComponentCategory")
                    ->Attribute(AZ::Edit::Attributes::Icon, "Icons/Components/Component_Placeholder.svg")
                    ->Attribute(AZ::Edit::Attributes::AppearsInAddComponentMenu, AZ_CRC_CE("Level"))
                    ;
            }
        }

        if (AZ::BehaviorContext* behaviorContext = azrtti_cast<AZ::BehaviorContext*>(context))
        {
            behaviorContext->Class<SnowFeatureLevelComponent>("SnowFeatureLevelComponent Group")
                ->Attribute(AZ::Script::Attributes::Category, "oDerby Gem Group")
                ;
        }
    }

    void SnowFeatureLevelComponent::GetProvidedServices(AZ::ComponentDescriptor::DependencyArrayType& provided)
    {
        provided.push_back(AZ_CRC_CE("SnowFeatureLevelComponentService"));
    }

    void SnowFeatureLevelComponent::GetIncompatibleServices([[maybe_unused]] AZ::ComponentDescriptor::DependencyArrayType& incompatible)
    {
        incompatible.push_back(AZ_CRC_CE("SnowFeatureLevelComponentService"));
    }

    void SnowFeatureLevelComponent::GetRequiredServices([[maybe_unused]] AZ::ComponentDescriptor::DependencyArrayType& required)
    {
    }

    void SnowFeatureLevelComponent::GetDependentServices([[maybe_unused]] AZ::ComponentDescriptor::DependencyArrayType& dependent)
    {
    }

    void SnowFeatureLevelComponent::Activate()
    {
    }

    void SnowFeatureLevelComponent::Deactivate()
    {
    }
}

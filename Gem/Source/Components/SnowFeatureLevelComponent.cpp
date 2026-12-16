
#include <Source/Components/SnowFeatureLevelComponent.h>

#include <AzCore/Serialization/SerializeContext.h>
#include <AzCore/Serialization/EditContext.h>
#include <AzCore/RTTI/BehaviorContext.h>
#include <Atom/RPI.Public/Pass/PassSystemInterface.h>
#include <O3deUtils/Core/AzCoreUtils.h>
#include <AzCore/Console/ILogger.h>
#include <Atom/RPI.Public/FeatureProcessorFactory.h>
#include <Source/Atom/SnowFeatureProcessor.h>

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

        // Reflect the FeatureProcessor so the factory can create instances.
        SnowFeatureProcessor::Reflect(context);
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
        auto* featureProcessorFactory = AZ::RPI::FeatureProcessorFactory::Get();
        AZ_Assert(featureProcessorFactory, "Shouldn't be null.");

        featureProcessorFactory->RegisterFeatureProcessor<SnowFeatureProcessor>();

#if 0
        {
            auto& passSystemInterface = O3deUtils::GetInterfaceAsserted<AZ::RPI::PassSystemInterface>();

            m_loadTemplatesHandler = AZ::RPI::PassSystemInterface::OnReadyLoadTemplatesEvent::Handler{ [this]() { LoadPassTemplateMappings(); } };
            passSystemInterface.ConnectEvent(m_loadTemplatesHandler);
        }
#endif // #if 0

        LoadPassTemplateMappings();
    }

    void SnowFeatureLevelComponent::Deactivate()
    {
        auto* featureProcessorFactory = AZ::RPI::FeatureProcessorFactory::Get();
        AZ_Assert(featureProcessorFactory, "Shouldn't be null.");

        featureProcessorFactory->UnregisterFeatureProcessor<SnowFeatureProcessor>();

#if 0
        m_loadTemplatesHandler.Disconnect();
#endif // #if 0

    }

    void SnowFeatureLevelComponent::LoadPassTemplateMappings()
    {
        auto& passSystemInterface = O3deUtils::GetInterfaceAsserted<AZ::RPI::PassSystemInterface>();

        const bool isSuccess = passSystemInterface.LoadPassTemplateMappings("Assets/Passes/PassTemplates.azasset");
        if (!isSuccess)
        {
            AZLOG_ERROR("Failed to load PassTemplates.azasset!");
        }
    }
}

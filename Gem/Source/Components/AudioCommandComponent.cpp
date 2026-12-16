
#include <Source/Components/AudioCommandComponent.h>

#include <AzCore/Debug/Trace.h>
#include <AzCore/Serialization/SerializeContext.h>
#include <AzCore/Serialization/EditContext.h>
#include <AzCore/RTTI/BehaviorContext.h>
#include <O3deUtils/Core/AzCoreUtils.h>
#include <O3deUtils/Core/AzCoreUtils.inl>
#include <AzCore/std/math.h>
#include <AzCore/std/algorithm.h>
#include <CppUtils/Core/Algorithm.h>
#include <MiniAudio/MiniAudioPlaybackBus.h>

namespace
{
}

namespace oDerby
{
    AZ_COMPONENT_IMPL(AudioCommandComponent, "AudioCommandComponent", "{49EC087D-D706-41D2-93B8-9E76EF5B56C5}");

    void AudioCommandComponent::Reflect(AZ::ReflectContext* context)
    {
        if (AZ::SerializeContext* serializeContext = azrtti_cast<AZ::SerializeContext*>(context))
        {
            serializeContext->Class<AudioCommandComponent, AZ::Component>()
                ->Version(1)
                ;

            if (AZ::EditContext* editContext = serializeContext->GetEditContext())
            {
                editContext->Class<AudioCommandComponent>("AudioCommandComponent", "[Description of functionality provided by this component]")
                    ->ClassElement(AZ::Edit::ClassElements::EditorData, "")
                    ->Attribute(AZ::Edit::Attributes::Category, "ComponentCategory")
                    ->Attribute(AZ::Edit::Attributes::Icon, "Icons/Components/Component_Placeholder.svg")
                    ->Attribute(AZ::Edit::Attributes::AppearsInAddComponentMenu, AZ_CRC_CE("Game"))
                    ;
            }
        }

        if (AZ::BehaviorContext* behaviorContext = azrtti_cast<AZ::BehaviorContext*>(context))
        {
            behaviorContext->Class<AudioCommandComponent>("AudioCommandComponent Group")
                ->Attribute(AZ::Script::Attributes::Category, "oDerby Gem Group")
                ;
        }
    }

    void AudioCommandComponent::GetProvidedServices([[maybe_unused]] AZ::ComponentDescriptor::DependencyArrayType& provided)
    {
        provided.push_back(AZ_CRC_CE("AudioCommandComponent"));
    }

    void AudioCommandComponent::GetIncompatibleServices([[maybe_unused]] AZ::ComponentDescriptor::DependencyArrayType& incompatible)
    {
        incompatible.push_back(AZ_CRC_CE("AudioCommandComponent"));
    }

    void AudioCommandComponent::GetRequiredServices([[maybe_unused]] AZ::ComponentDescriptor::DependencyArrayType& required)
    {
    }

    void AudioCommandComponent::GetDependentServices([[maybe_unused]] AZ::ComponentDescriptor::DependencyArrayType& dependent)
    {
    }

    void AudioCommandComponent::Activate()
    {
        AudioCommandRequestBus::Handler::BusConnect();
    }

    void AudioCommandComponent::Deactivate()
    {
        AudioCommandRequestBus::Handler::BusDisconnect();
    }

    void AudioCommandComponent::PlayAudioByTag(const LmbrCentral::Tag& tag)
    {
        const LmbrCentral::Tags selfTags = GetTags(GetEntityId());
        if (CppUtils::contains(selfTags, tag))
        {
            MiniAudio::MiniAudioPlaybackRequestBus::Event(GetEntityId(), &MiniAudio::MiniAudioPlaybackRequestBus::Events::Play);
        }
    }

    LmbrCentral::Tags AudioCommandComponent::GetTags(const AZ::EntityId entityId)
    {
        // @Christian: TODO: [todo][techdebt][tag] Use a proper "gameplay tag" system instead of LmbrCentral's tag component.
        LmbrCentral::Tags result{};
        LmbrCentral::TagComponentRequestBus::EventResult(result, entityId, &LmbrCentral::TagComponentRequestBus::Handler::GetTags);
        return result;
    }
}

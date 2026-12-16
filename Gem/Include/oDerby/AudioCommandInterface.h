
#pragma once

#include <AzCore/Component/ComponentBus.h>
#include <LmbrCentral/Scripting/TagComponentBus.h>

namespace oDerby
{
    class AudioCommandRequestInterface
    {
    public:

        AZ_RTTI(oDerby::AudioCommandRequestInterface, "{B9B59B63-A8C5-4420-8F68-10B6EEAFB0A8}");

        virtual ~AudioCommandRequestInterface() = default;

        virtual void PlayAudioByTag(const LmbrCentral::Tag& tag) = 0;
    };

    class AudioCommandRequestBusTraits
        : public AZ::EBusTraits
    {
    public:

        //! AZ::EBusTraits overrides.
        //! @{
        static constexpr AZ::EBusHandlerPolicy HandlerPolicy = AZ::EBusHandlerPolicy::Multiple;
        static constexpr AZ::EBusAddressPolicy AddressPolicy = AZ::EBusAddressPolicy::Single;
        //! @}
    };

    using AudioCommandRequestBus = AZ::EBus<AudioCommandRequestInterface, AudioCommandRequestBusTraits>;

    namespace AudioCommandRequests
    {
        inline void PlayAudioByTag(const LmbrCentral::Tag& tag)
        {
            AudioCommandRequestBus::Broadcast(&AudioCommandRequestBus::Events::PlayAudioByTag, tag);
        }
    }
}

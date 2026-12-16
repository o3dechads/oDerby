
#pragma once

#include <AzCore/Component/Component.h>
#include <oDerby/AudioCommandInterface.h>
#include <LmbrCentral/Scripting/TagComponentBus.h>

namespace oDerby
{
    class AudioCommandComponent
        : public AZ::Component
        , protected AudioCommandRequestBus::Handler
    {
    public:

        AZ_COMPONENT_DECL(AudioCommandComponent);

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
        void Activate() override;
        void Deactivate() override;
        //! @}

        //! AudioCommandRequestBus::Handler overrides.
        //! @{
        void PlayAudioByTag(const LmbrCentral::Tag& tag) override;
        //! @}

        static LmbrCentral::Tags GetTags(const AZ::EntityId entityId);
    };
}

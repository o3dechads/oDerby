
#include <AzCore/Serialization/SerializeContext.h>

#include "oDerbySystemComponent.h"

#include <oDerby/oDerbyTypeIds.h>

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
    }

    void oDerbySystemComponent::Deactivate()
    {
        oDerbyRequestBus::Handler::BusDisconnect();
    }
}

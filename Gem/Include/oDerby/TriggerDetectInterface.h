
#pragma once

#include <AzCore/Component/ComponentBus.h>
#include <oDerbyConfiguration.h>
#include <LmbrCentral/Scripting/TagComponentBus.h>

namespace oDerby
{
    class TriggerDetectNotificationInterface
        : public AZ::ComponentBus
    {
    public:
        virtual ~TriggerDetectNotificationInterface() = default;

        virtual void OnMovedThroughTrigger(const LmbrCentral::Tags& triggerEntityTags) = 0;
    };

    using TriggerDetectNotificationBus = AZ::EBus<TriggerDetectNotificationInterface>;

    class TriggerDetectRequestInterface
        : public AZ::ComponentBus
    {
    public:

        AZ_RTTI(oDerby::TriggerDetectRequestInterface, "{2894A3E4-9FB3-44C6-91E7-5863A98EBC10}");
    };

    using TriggerDetectRequestBus = AZ::EBus<TriggerDetectRequestInterface>;

    namespace TriggerDetectRequests
    {
    }
}

AZ_DECLARE_EBUS_MULTI_ADDRESS(ODERBY_API, oDerby::TriggerDetectNotificationInterface);

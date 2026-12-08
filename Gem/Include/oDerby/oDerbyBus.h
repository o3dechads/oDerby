
#pragma once

#include <oDerby/oDerbyTypeIds.h>

#include <AzCore/EBus/EBus.h>
#include <AzCore/Interface/Interface.h>

namespace oDerby
{
    class oDerbyRequests
    {
    public:
        AZ_RTTI(oDerbyRequests, oDerbyRequestsTypeId);
        virtual ~oDerbyRequests() = default;
        // Put your public methods here
    };

    class oDerbyBusTraits
        : public AZ::EBusTraits
    {
    public:
        //////////////////////////////////////////////////////////////////////////
        // EBusTraits overrides
        static constexpr AZ::EBusHandlerPolicy HandlerPolicy = AZ::EBusHandlerPolicy::Single;
        static constexpr AZ::EBusAddressPolicy AddressPolicy = AZ::EBusAddressPolicy::Single;
        //////////////////////////////////////////////////////////////////////////
    };

    using oDerbyRequestBus = AZ::EBus<oDerbyRequests, oDerbyBusTraits>;
    using oDerbyInterface = AZ::Interface<oDerbyRequests>;

} // namespace oDerby


#pragma once

#include <oDerbyTypeIds.h>

#include <AzCore/EBus/EBus.h>
#include <AzCore/Interface/Interface.h>

namespace oDerby
{
    class oDerbyRequests
    {
    public:

        AZ_RTTI(oDerbyRequests, oDerbyRequestsTypeId);

        virtual ~oDerbyRequests() = default;
    };

    class oDerbyBusTraits
        : public AZ::EBusTraits
    {
    public:

        //! AZ::EBusTraits overrides
        //! @{
        static constexpr AZ::EBusHandlerPolicy HandlerPolicy = AZ::EBusHandlerPolicy::Single;
        static constexpr AZ::EBusAddressPolicy AddressPolicy = AZ::EBusAddressPolicy::Single;
        //! @}
    };

    using oDerbyRequestBus = AZ::EBus<oDerbyRequests, oDerbyBusTraits>;
    using oDerbyInterface = AZ::Interface<oDerbyRequests>;

}

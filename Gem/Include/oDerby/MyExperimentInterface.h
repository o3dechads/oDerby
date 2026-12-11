
#pragma once

#include <AzCore/Component/ComponentBus.h>
#include <AzCore/Component/EntityId.h>

namespace oDerby
{
    class MyExperimentRequests
        : public AZ::ComponentBus
    {
    public:
        AZ_RTTI(oDerby::MyExperimentRequests, "{6E2D5066-21C6-4F9F-A2FD-AA88EBD4C655}");

        virtual AZ::EntityId GetMyEntity() const = 0;
    };

    using MyExperimentRequestBus = AZ::EBus<MyExperimentRequests>;

    namespace MyExperimentRequestFunctions
    {
        inline AZ::EntityId GetMyEntity(const AZ::EntityId& entityId)
        {
            AZ::EntityId result{};
            MyExperimentRequestBus::EventResult(result, entityId, &MyExperimentRequestBus::Events::GetMyEntity);
            return result;
        }
    }
}


#pragma once

#include <AzCore/Component/ComponentBus.h>

namespace oDerby
{
    class MoverRequests
        : public AZ::ComponentBus
    {
    public:

        AZ_RTTI(oDerby::MoverRequests, "{35B456CC-FE8F-41B5-80EB-AB07C13F3AB4}");

        virtual void TickGameplay(float deltaTime) const = 0;

        virtual float GetMoveForwardAxis() const = 0;
        virtual float GetMoveRightAxis() const = 0;

        virtual void SetMoveForwardAxis(float newValue) = 0;
        virtual void SetMoveRightAxis(float newValue) = 0;
    };

    using MoverRequestBus = AZ::EBus<MoverRequests>;

    namespace MoverRequestFunctions
    {
        AZ_FORCE_INLINE float TickGameplay(const AZ::EntityId& entityId, float deltaTime)
        {
            MoverRequestBus::Event(entityId, &MoverRequestBus::Events::TickGameplay, deltaTime);
        }

        AZ_FORCE_INLINE float GetMoveForwardAxis(const AZ::EntityId& entityId)
        {
            float result{};
            MoverRequestBus::EventResult(result, entityId, &MoverRequestBus::Events::GetMoveForwardAxis);
            return result;
        }

        AZ_FORCE_INLINE float GetMoveRightAxis(const AZ::EntityId& entityId)
        {
            float result{};
            MoverRequestBus::EventResult(result, entityId, &MoverRequestBus::Events::GetMoveRightAxis);
            return result;
        }

        AZ_FORCE_INLINE void SetMoveForwardAxis(const AZ::EntityId& entityId, float newValue)
        {
            MoverRequestBus::Event(entityId, &MoverRequestBus::Events::SetMoveForwardAxis, newValue);
        }

        AZ_FORCE_INLINE void SetMoveRightAxis(const AZ::EntityId& entityId, float newValue)
        {
            MoverRequestBus::Event(entityId, &MoverRequestBus::Events::SetMoveRightAxis, newValue);
        }
    }

}

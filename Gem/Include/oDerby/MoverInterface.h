
#pragma once

#include <AzCore/Component/ComponentBus.h>
#include <oDerbyConfiguration.h>
#include <AzCore/Math/Vector3.h>

namespace oDerby
{
    class MoverNotificationInterface
        : public AZ::ComponentBus
    {
    public:
        virtual ~MoverNotificationInterface() = default;

        virtual void OnMoved(const AZ::Vector3& displacement) = 0;
    };

    using MoverNotificationBus = AZ::EBus<MoverNotificationInterface>;

    class MoverRequestInterface
        : public AZ::ComponentBus
    {
    public:

        AZ_RTTI(oDerby::MoverRequestInterface, "{35B456CC-FE8F-41B5-80EB-AB07C13F3AB4}");

        virtual void TickGameplay(float deltaTime) = 0;

        virtual float GetMoveForwardAxis() const = 0;
        virtual float GetMoveRightAxis() const = 0;

        virtual void SetMoveForwardAxis(float newValue) = 0;
        virtual void SetMoveRightAxis(float newValue) = 0;

        //! Live tuning, used by the oDerby ImGui menu. A level reload brings back the level's own values.
        //! @{
        virtual float GetAutoSlideSpeed() const = 0;
        virtual void SetAutoSlideSpeed(float newValue) = 0;

        virtual float GetMoveInputSpeedX() const = 0;
        virtual void SetMoveInputSpeedX(float newValue) = 0;
        //! @}
    };

    using MoverRequestBus = AZ::EBus<MoverRequestInterface>;

    namespace MoverRequests
    {
        inline float TickGameplay(const AZ::EntityId& entityId, float deltaTime)
        {
            MoverRequestBus::Event(entityId, &MoverRequestBus::Events::TickGameplay, deltaTime);
        }

        inline float GetMoveForwardAxis(const AZ::EntityId& entityId)
        {
            float result{};
            MoverRequestBus::EventResult(result, entityId, &MoverRequestBus::Events::GetMoveForwardAxis);
            return result;
        }

        inline float GetMoveRightAxis(const AZ::EntityId& entityId)
        {
            float result{};
            MoverRequestBus::EventResult(result, entityId, &MoverRequestBus::Events::GetMoveRightAxis);
            return result;
        }

        inline void SetMoveForwardAxis(const AZ::EntityId& entityId, float newValue)
        {
            MoverRequestBus::Event(entityId, &MoverRequestBus::Events::SetMoveForwardAxis, newValue);
        }

        inline void SetMoveRightAxis(const AZ::EntityId& entityId, float newValue)
        {
            MoverRequestBus::Event(entityId, &MoverRequestBus::Events::SetMoveRightAxis, newValue);
        }
    }
}

AZ_DECLARE_EBUS_MULTI_ADDRESS(ODERBY_API, oDerby::MoverNotificationInterface);

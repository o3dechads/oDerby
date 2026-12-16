
#pragma once

#include <AzCore/Component/Component.h>
#include <oDerby/MoverInterface.h>
#include <AzCore/Component/TickBus.h>
#include <AzCore/Math/Vector3.h>
#include <AzCore/Math/Vector2.h>
#include <oDerby/TriggerDetectInterface.h>

namespace oDerby
{
    // @Christian: TODO: [techdebt][tag] Use a proper "gameplay tag" system instead of LmbrCentral's tag component.
    constexpr LmbrCentral::Tag oDerbyTriggerRampTag = AZ_CRC_CE("oDerby.Trigger.Ramp");
    constexpr LmbrCentral::Tag oDerbyTriggerObstacleTag = AZ_CRC_CE("oDerby.Trigger.Obstacle");

    //! @class MoverComponent
    //! @brief Local gameplay functionality of movement. This is driven by local input values and manually ticked which
    //! can be controlled by the `MoverRequestBus`.
    class MoverComponent
        : public AZ::Component
        , protected MoverRequestBus::Handler
        , private AZ::TickBus::Handler
        // @Christian: TODO: [techdebt] Move this gameplay logic of entering triggers outside of this mover component. This "mover" component is
        // starting to turn into a monolithic gameplay handling component. That's okay for now since it makes things really easy for this game jam, but
        // we should have a better design for our gameplay code.
        , protected TriggerDetectNotificationBus::Handler
    {
    public:

        AZ_COMPONENT_DECL(MoverComponent);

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

        //! MoverRequestBus::Handler overrides.
        //! @{
        void TickGameplay(float deltaTime) override;
        float GetMoveForwardAxis() const override;
        float GetMoveRightAxis() const override;
        void SetMoveForwardAxis(float newValue) override;
        void SetMoveRightAxis(float newValue) override;
        float GetAutoSlideSpeed() const override;
        void SetAutoSlideSpeed(float newValue) override;
        float GetMoveInputSpeedX() const override;
        void SetMoveInputSpeedX(float newValue) override;
        //! @}

        //! TriggerDetectNotificationBus::Handler overrides.
        //! @{
        void OnMovedThroughTrigger(const LmbrCentral::Tags& triggerEntityTags) override;
        //! @}

        AZ::Vector3 GetQueryOrigin() const;

        void OnEnteredRamp();

        void OnEnteredObstacle();

        void OnGameOver();

    private:

        //! AZ::TickBus::Handler overrides.
        //! @{
        void OnTick(float deltaTime, AZ::ScriptTimePoint time) override;
        int GetTickOrder() override;
        //! @}

        AZ::Vector3 GetUpDir() const;

        AZ::Vector3 GetCurrentSlideVelocity() const;

        AZ::Vector3 GetCurrentFallVelocity() const;

        AZ::Vector2 GetGameplayInputVectorUnnormalized() const;

        AZ::Vector3 GetPreviousTickNetMoveVelocity() const;

        void SetIsGrounded(bool newValue);
        bool GetIsGrounded() const;

        void TickGroundedMovement(float deltaTime);

        void TickAirborneMovement(float deltaTime);

    private:

        AZ::EntityId m_queryOriginEntityRef{};

        //! @todo @Christian: TODO: This should not be configured on the character. Instead, this is information that is related to the
        //!       level. Maybe a level component along with a request bus to get this data would work better. We could also imagine there might
        //!       be a spline in the level to determine the direction of the track, if we decided to scope this out to be that complex.
        AZ::Vector3 m_slideForwardDir{};

        AZ::Vector3 m_nextTickLaunchVelocity{};

        AZ::Vector3 m_currentTickNetMoveDisplacement{};

        AZ::Vector3 m_previousTickNetMoveDisplacement{};

        AZ::Vector3 m_previousTickGroundNormal{};

        //! @brief Local values that will determine the gameplay of this component whenever ticked.
        struct
        {
            float m_moveForwardAxis = 0.f;
            float m_moveRightAxis = 0.f;
        } m_localGameplayInputs;

        float m_moveInputSpeedX{0.75f};

        float m_moveInputSpeedY{0.5f};

        float m_autoSlideSpeed{0.5f};

        float m_gravity{0.5f};

        float m_finalRampLaunchMultiplier{20.f};

        float m_steepnessSpeedMultiplier{0.5f};

        // This is basically like friction, but, the lower the value, the higher the friction.
        float m_preserveSpeedRatio{0.95f};

        // This is basically like air resistance, but, the lower the value, the higher the friction.
        float m_airbornePreserveSpeedRatio{0.95f};

        float m_obstaclePushBackVelocity{20.f};

        float m_previousTickDeltaTime{};

        bool m_isGrounded{true};

        bool m_isGameOver{false};
    };
}

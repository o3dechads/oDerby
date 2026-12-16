
#pragma once

#if !AZ_TRAIT_CLIENT
#error "This file assumes it's being used for client code."
#endif // #if !AZ_TRAIT_CLIENT

#include <AzFramework/Input/Events/InputChannelEventListener.h>

namespace oDerby
{
    //! @class RestartLevelInputListener
    //! @brief Global "R" key: restarts the current level from scratch by loading it again on top of itself.
    //! A `GameOver` state left by a finished run is popped first, so its canvas does not stay up over the
    //! reloaded level. Level-owned states (such as `MainMenu`) pop and push themselves with their level.
    class RestartLevelInputListener
        : public AzFramework::InputChannelEventListener
    {
    public:

        RestartLevelInputListener();

    protected:

        //! AzFramework::InputChannelEventListener protected overrides.
        //! @{
        bool OnInputChannelEventFiltered(const AzFramework::InputChannel& inputChannel) override;
        //! @}

    private:

        //! Pops a `GameOver` state if one is on the stack, then loads the current level again.
        static void RestartCurrentLevel();
    };
}

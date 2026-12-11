
#pragma once

#if !AZ_TRAIT_CLIENT
#error "This file assumes it's being used for client code."
#endif // #if !AZ_TRAIT_CLIENT

namespace oDerby::InputEventNames
{
    constexpr char MoveForwardAxis[] = "MoveForwardAxis";
    constexpr char MoveRightAxis[] = "MoveRightAxis";
    constexpr char Jump[] = "Jump";
}

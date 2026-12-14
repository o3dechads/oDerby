
#pragma once

#if !AZ_TRAIT_CLIENT
#error "This file assumes it's being used for client code."
#endif // #if !AZ_TRAIT_CLIENT

namespace oDerby::UiActionNames
{
    constexpr char MainMenu_Play[] = "MainMenu_Play";
    constexpr char MainMenu_Quit[] = "MainMenu_Quit";
}

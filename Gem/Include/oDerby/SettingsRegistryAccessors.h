
#pragma once

#include <oDerbyConfiguration.h>
#include <AzCore/Settings/SettingsRegistry.h>

namespace oDerby::SettingsRegistryAccessors
{
#if AZ_TRAIT_CLIENT
    namespace Canvases
    {
        constexpr AZStd::string_view MainMenuCanvasPathnameRegistryPath = "/oDerby/Canvases/MainMenuPathname";

        ODERBY_API AZ::SettingsRegistryInterface::FixedValueString GetMainMenuCanvasPathname();
    }
#endif // #if AZ_TRAIT_CLIENT

#if AZ_TRAIT_CLIENT
    namespace UI
    {
        constexpr AZStd::string_view CursorTexturePathnameRegistryPath = "/oDerby/UI/CursorTexturePathname";

        ODERBY_API AZ::SettingsRegistryInterface::FixedValueString GetCursorTexturePathname();
    }
#endif // #if AZ_TRAIT_CLIENT
}

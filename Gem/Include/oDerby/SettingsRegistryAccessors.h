
#pragma once

#include <oDerbyConfiguration.h>
#include <AzCore/Settings/SettingsRegistry.h>

namespace oDerby::SettingsRegistryAccessors
{
#if AZ_TRAIT_CLIENT
    namespace Canvases
    {
        constexpr AZStd::string_view MainMenuCanvasPathnameRegistryPath = "/oDerby/Canvases/MainMenuPathname";
        constexpr AZStd::string_view GameOverCanvasPathnameRegistryPath = "/oDerby/Canvases/GameOverPathname";

        ODERBY_API AZ::SettingsRegistryInterface::FixedValueString GetMainMenuCanvasPathname();
        ODERBY_API AZ::SettingsRegistryInterface::FixedValueString GetGameOverCanvasPathname();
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

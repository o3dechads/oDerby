
#pragma once

#include <AzCore/PlatformDef.h>

#if defined(AZ_MONOLITHIC_BUILD)
#   define ODERBY_API
#else
#   if defined(ODERBY_EXPORTS)
#       define ODERBY_API AZ_DLL_EXPORT
#   else
#       define ODERBY_API AZ_DLL_IMPORT
#   endif
#endif

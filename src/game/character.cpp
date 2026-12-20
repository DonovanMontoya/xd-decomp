#include <global.h>
#include <dolphin/gx/GXStruct.h>
#pragma force_active on

// The retail split also owns the shared performance-bar color cache.
#pragma dollar_identifiers on
extern "C" {
__declspec(weak) GXColor c$localstatic3$GSgfxPerfColorToGSgfxCol ATTRIBUTE_ALIGN(4);
}

extern "C" void characterInit() {}
#pragma force_active reset

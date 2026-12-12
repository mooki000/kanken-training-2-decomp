/* SPDX-License-Identifier: GPL-3.0-only
 * Written for this project, 2026-12-12, from the accepted func_001ccff8.
 * [INFERENCE] NintendoWare4Ctr 15ddb5632db5a6f0d2f46e3827fc78df468684bd
 * declares the API in include/nw/lyt/lyt_Arc.h:67 but supplies no body in
 * lyt_Arc.cpp. The two callers pass ARCFastOpen's native ARCFileInfo.
 */
#define NW_RELEASE
#include <nw/lyt/lyt_Arc.h>

namespace nw { namespace lyt {

/* Preserve the offset-first access; the direct expression is four
 * bytes longer under the accepted sdk profile. */
void* ARCGetStartAddrInMem(ARCFileInfo* af)
{
    u32 offset = af->startOffset;
    ARCHandle* handle = af->handle;
    return static_cast<u8*>(handle->archiveStartAddr) + offset;
}

} }

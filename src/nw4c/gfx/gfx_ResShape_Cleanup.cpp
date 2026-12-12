/* SPDX-License-Identifier: GPL-3.0-only
 * NintendoWare4Ctr contributors; upstream sources/libraries/gfx/res/gfx_ResShape.cpp
 * https://github.com/ctrdecomp/NintendoWare4Ctr/tree/15ddb5632db5a6f0d2f46e3827fc78df468684bd
 * Pinned commit: 15ddb5632db5a6f0d2f46e3827fc78df468684bd
 * Modified 2026-12-12: select ResShape::Cleanup() and the particle callback;
 * reference the original two-slot table through the shared native contract.
 * Modified 2026-12-12: keep the external table at its sole use site.
 * GNU GPL version 3; see src/nw4c/LICENSE.txt and THIRD_PARTY.md.
 *
 * Retail differences (output-shaping spellings, qualifications):
 * - Both cases clear FLAG_HAS_BEEN_SETUP with
 *   SetFlags(DisableFlag(ref().m_Flags, ...)); upstream passes GetFlags().
 *   With this tree's ResCommon accessors the const GetFlags() load is not
 *   shared with SetFlags()' ref() load, so upstream's spelling reloads the
 *   data pointer. Semantics are unchanged.
 * - [INFERENCE] data_002434f4 is upstream's static s_Shape_CleanupTable
 *   ({ResSeparateDataShape_Cleanup, ResParticleShape_Cleanup}); this unit references it
 *   instead of defining it, since the table's own bytes are not emitted here.
 */
#include "game/geometry_resources.h"
#include <nw/gfx/res/gfx_ResParticleShape.h>

/* [INFERENCE] The first cell names func_001c8994 (game/geometry_resources.h),
 * the second func_001c7f1c below. Both receive a native resource by value. */
extern "C" {
extern void (*data_002434f4[2])(nw::gfx::ResShape shape);
}

/* [INFERENCE] Particle slot of s_Shape_CleanupTable. The public callback
 * (gfx_ResShape.cpp:272) only casts its argument to a particle shape. There
 * is no work in the retail callback; the caller clears the setup flag. */
extern "C" void func_001c7f1c(nw::gfx::ResShape)
{
}

namespace nw {
namespace gfx {
namespace res {

void ResShape::Cleanup()
{
    switch (this->ref().typeInfo)
    {
    case ResSeparateDataShape::TYPE_INFO:
        data_002434f4[0](*this);
        this->SetFlags(nw::ut::DisableFlag(ref().m_Flags, ResShape::FLAG_HAS_BEEN_SETUP));
        break;
    case ResParticleShape::TYPE_INFO:
        data_002434f4[1](*this);
        this->SetFlags(nw::ut::DisableFlag(ref().m_Flags, ResShape::FLAG_HAS_BEEN_SETUP));
        break;
    default:
        break;
    }
}

} // namespace res
} // namespace gfx
} // namespace nw

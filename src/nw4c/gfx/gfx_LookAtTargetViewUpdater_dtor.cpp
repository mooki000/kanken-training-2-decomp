/* SPDX-License-Identifier: GPL-3.0-only
 * Adapted from NintendoWare4Ctr, sources/libraries/gfx/gfx_LookAtTargetViewUpdater.cpp.
 * https://github.com/ctrdecomp/NintendoWare4Ctr/tree/15ddb5632db5a6f0d2f46e3827fc78df468684bd
 * Pinned commit: 15ddb5632db5a6f0d2f46e3827fc78df468684bd
 * Modified 2026-12-07: isolate the native complete/base destructor.
 * See src/nw4c/LICENSE.txt and THIRD_PARTY.md.
 */
#include <preinclude.h>
#include <nw/gfx/gfx_LookAtTargetViewUpdater.h>

namespace nw { namespace gfx {

LookAtTargetViewUpdater::~LookAtTargetViewUpdater()
{
    if (IsDynamic() && m_Resource.IsValid())
        GetAllocator().Free(m_Resource.ptr());
}

} }

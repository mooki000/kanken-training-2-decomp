/* SPDX-License-Identifier: GPL-3.0-only
 * Adapted from NintendoWare4Ctr, sources/libraries/gfx/gfx_LookAtTargetViewUpdater.cpp.
 * https://github.com/ctrdecomp/NintendoWare4Ctr/tree/15ddb5632db5a6f0d2f46e3827fc78df468684bd
 * Pinned commit: 15ddb5632db5a6f0d2f46e3827fc78df468684bd
 * Modified 2026-12-10: isolate the allocator-only factory; construct the resource
 * data with the explicitly global placement new before setting its fields.
 * See src/nw4c/LICENSE.txt and THIRD_PARTY.md.
 */
#include <preinclude.h>
#include <nw/gfx/gfx_LookAtTargetViewUpdater.h>
#include <nw/os/os_Memory.h>

namespace nw { namespace gfx {

/* ARMCC code shape: the resource fields overwrite both no-work default vectors;
 * the explicitly global placement overload preserves the retail allocation and
 * initialization order and the wrapper-null branch. */
LookAtTargetViewUpdater* LookAtTargetViewUpdater::Create(os::IAllocator* allocator)
{
    NW_NULL_ASSERT(allocator);
    void* updaterMemory = allocator->Alloc(sizeof(LookAtTargetViewUpdater));
    NW_NULL_ASSERT(updaterMemory);
    /* ORIGINAL BUG: AllocateAndFill writes through a failed resource allocation;
     * if only updaterMemory is null, the initialized resource is not released. */
    void* resourceMemory = AllocateAndFill<ResLookAtTargetViewUpdaterData>(allocator, 0);
    ResLookAtTargetViewUpdaterData* data = ::new(resourceMemory) ResLookAtTargetViewUpdaterData();
    data->typeInfo = ResLookAtTargetViewUpdater::TYPE_INFO;
    data->m_TargetPosition = VIEW_TARGET_POSITION;
    data->m_UpwardVector = VIEW_UPWARD_VECTOR;
    data->m_Flags = 0;
    ResLookAtTargetViewUpdater resource(data);
    return ::new(updaterMemory) LookAtTargetViewUpdater(allocator, true, resource);
}

} }

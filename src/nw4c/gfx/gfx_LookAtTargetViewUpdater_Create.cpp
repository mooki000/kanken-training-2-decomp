/* SPDX-License-Identifier: GPL-3.0-only
 * Adapted from NintendoWare4Ctr, sources/libraries/gfx/gfx_LookAtTargetViewUpdater.cpp.
 * https://github.com/ctrdecomp/NintendoWare4Ctr/tree/15ddb5632db5a6f0d2f46e3827fc78df468684bd
 * Modified: select the allocator-only factory and use the existing default-vector storage.
 * See src/nw4c/LICENSE.txt and THIRD_PARTY.md.
 */
#include <preinclude.h>
#include <nw/gfx/gfx_LookAtTargetViewUpdater.h>
#include <nw/os/os_Memory.h>
#include "game/runtime_type_initializers.h"

/* The resource fields overwrite both default vectors. No-work construction and
 * the explicitly global placement overload preserve the retail initialization order. */
inline nn::math::VEC3::VEC3() {}

namespace nw { namespace gfx {

inline LookAtTargetViewUpdater::LookAtTargetViewUpdater(os::IAllocator* allocator,
        bool isDynamic, ResLookAtTargetViewUpdater resource)
    : CameraViewUpdater(allocator, isDynamic), m_Resource(resource) {}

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
    /* [INFERENCE] VIEW_TARGET_POSITION (0,0,-1) and VIEW_UPWARD_VECTOR (0,1,0),
     * already constructed by the camera defaults initializer at 0x00215904. */
    data->m_TargetPosition = bss_004b97ec;
    data->m_UpwardVector = bss_004b97f8[0];
    data->m_Flags = 0;
    ResLookAtTargetViewUpdater resource(data);
    return ::new(updaterMemory) LookAtTargetViewUpdater(allocator, true, resource);
}

} }

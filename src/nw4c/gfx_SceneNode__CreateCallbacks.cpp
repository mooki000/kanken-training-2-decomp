/* SPDX-License-Identifier: GPL-3.0-only
 * NintendoWare4Ctr contributors; upstream sources/libraries/gfx/gfx_SceneNode.cpp
 * https://github.com/ctrdecomp/NintendoWare4Ctr/tree/15ddb5632db5a6f0d2f46e3827fc78df468684bd
 * Pinned commit: 15ddb5632db5a6f0d2f46e3827fc78df468684bd
 * Selected C++ definition from gfx_SceneNode.cpp; GNU GPL version 3;
 * see src/nw4c/LICENSE.txt and THIRD_PARTY.md.
 */
#include <preinclude.h>
#include <nw/gfx/gfx_SceneNode.h>
#include <nw/gfx/gfx_ISceneVisitor.h>
#include <nw/ut/ut_ResUtil.h>
#include <nw/ut/ut_ResDictionary.h>
#include <nw/ut/ut_Foreach.h>

namespace nw {
namespace gfx {

Result SceneNode::CreateCallbacks(os::IAllocator* allocator)
{
    Result result = INITIALIZE_RESULT_OK;

    if (m_Description.isFixedSizeMemory)
    {
        if (m_Description.maxCallbacks == 0)
        {
            m_PreUpdateSignal = UpdateSignal::CreateInvalidateSignal(allocator);
        }
        else
        {
            m_PreUpdateSignal = UpdateSignal::CreateFixedSizedSignal(m_Description.maxCallbacks, allocator);
        }
    }
    else
    {
        m_PreUpdateSignal = UpdateSignal::CreateVariableSizeSignal(allocator);
    }

    if (m_PreUpdateSignal == NULL)
    {
        result |= Result::MASK_FAIL_BIT;
    }

    return result;
}

} // namespace gfx
} // namespace nw

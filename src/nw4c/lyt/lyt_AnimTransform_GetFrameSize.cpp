/* SPDX-License-Identifier: GPL-3.0-only
 * NintendoWare4Ctr contributors; upstream sources/libraries/lyt/lyt_Animation.cpp:251-254
 * Pinned commit: 15ddb5632db5a6f0d2f46e3827fc78df468684bd
 * Modified 2026-12-12: select GetFrameSize alone and use the project's
 * standalone include paths; no algorithm or signature changes.
 */
#include <preinclude.h>
#include <nw/lyt/lyt_Animation.h>
#include <nw/lyt/lyt_Resources.h>

namespace nw {
namespace lyt {

u16 AnimTransform::GetFrameSize() const
{
    return m_pRes->frameSize;
}

} // namespace lyt
} // namespace nw

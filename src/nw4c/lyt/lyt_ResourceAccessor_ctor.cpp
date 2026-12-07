/* SPDX-License-Identifier: GPL-3.0-only
 * NintendoWare4Ctr contributors; upstream sources/libraries/lyt/lyt_ResourceAccessor.cpp
 * https://github.com/ctrdecomp/NintendoWare4Ctr/tree/15ddb5632db5a6f0d2f46e3827fc78df468684bd
 * Pinned commit: 15ddb5632db5a6f0d2f46e3827fc78df468684bd
 * Modified 2026-12-07: select the ResourceAccessor base constructor only; the destructor
 * (key function) and the vtable it would emit are not part of this unit.
 * GNU GPL version 3; see src/nw4c/LICENSE.txt and THIRD_PARTY.md.
 */
#include <preinclude.h>
#include <nw/lyt/lyt_ResourceAccessor.h>

namespace nw {
namespace lyt {

ResourceAccessor::ResourceAccessor()
{
}

}
}

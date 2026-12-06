/* SPDX-License-Identifier: GPL-3.0-only
 * NintendoWare4Ctr contributors; upstream sources/libraries/lyt/lyt_Group.cpp
 * https://github.com/ctrdecomp/NintendoWare4Ctr/tree/15ddb5632db5a6f0d2f46e3827fc78df468684bd
 * Pinned commit: 15ddb5632db5a6f0d2f46e3827fc78df468684bd
 * Modified 2026-12-06: standalone wrapper for GroupContainer::AppendGroup using public headers.
 * GNU GPL version 3; see LICENSE.txt.
 */
#include <preinclude.h>
#include <nw/lyt/lyt_Group.h>

extern "C" void func_001cc1d4(nw::lyt::GroupContainer *container, nw::lyt::Group *group)
{
    container->GetGroupList().PushBack(group);
}

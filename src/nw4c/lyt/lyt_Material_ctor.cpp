/* SPDX-License-Identifier: GPL-3.0-only
 * Adapted from NintendoWare4Ctr, sources/libraries/lyt/lyt_Material.cpp:100.
 * https://github.com/ctrdecomp/NintendoWare4Ctr/tree/15ddb5632db5a6f0d2f46e3827fc78df468684bd
 * Use the retail zero-fill entry rather than libc's aligned memory clear.
 * See src/nw4c/LICENSE.txt and THIRD_PARTY.md.
 */
#include <preinclude.h>
#include <nw/lyt/lyt_Material.h>
#include "game/screen.h"

nw::lyt::Material::Material()
{
    Init();
    /* The name uses the retail fill entry, not ARMCC's libc memset expansion. */
    func_0019cecc(m_Name, sizeof(m_Name));
}

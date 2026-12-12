/* SPDX-License-Identifier: GPL-3.0-only
 * NintendoWare4Ctr contributors; upstream sources/libraries/lyt/lyt_TextBox.cpp
 * https://github.com/ctrdecomp/NintendoWare4Ctr/tree/15ddb5632db5a6f0d2f46e3827fc78df468684bd
 * Pinned commit: 15ddb5632db5a6f0d2f46e3827fc78df468684bd
 * Modified 2026-12-11: select TextBox::SetString(const wchar_t*, u16) (upstream
 * line 270), body unchanged. It is a translation unit of its own, apart from
 * SetStringImpl (src/nw4c/lyt/lyt_TextBox_SetStringImpl.cpp): compiled in one
 * unit, ARMCC inlines SetStringImpl into this function (0xc8 bytes), because
 * the second upstream caller, SetString(const wchar_t*, u16, u16), is absent
 * from the image (TextBox vtable slot 31 is zero: eliminated by armlink).
 * Link-shaping qualification. GNU GPL version 3; see src/nw4c/LICENSE.txt and
 * THIRD_PARTY.md.
 */
#include <preinclude.h>
#include <cwchar>
#include <nw/lyt/lyt_TextBox.h>

namespace nw{
namespace lyt{

u16 TextBox::SetString(const wchar_t* str,u16 dstIdx)
{
    /* ORIGINAL BUG: a null str faults in wcslen before SetStringImpl's own
     * null test (retail) is reached. [INFERENCE] The program's callers pass
     * string buffers. */
    return SetStringImpl(str, dstIdx, std::wcslen(str));
}

}
}

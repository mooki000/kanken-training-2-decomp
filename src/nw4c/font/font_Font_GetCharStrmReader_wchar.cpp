/* SPDX-License-Identifier: GPL-3.0-only
 * Adapted from ctrdecomp/NintendoWare4Ctr at
 * 15ddb5632db5a6f0d2f46e3827fc78df468684bd.
 * See src/nw4c/LICENSE.txt and THIRD_PARTY.md.
 */
#include <preinclude.h>
#include <nw/font/font_Font.h>

namespace nw {
namespace font {

const CharStrmReader Font::GetCharStrmReader(wchar_t) const
{
    CharStrmReader::ReadNextCharFunc func = 0;
    if (GetCharacterCode() == 1)
        func = data_0021c64c[3];
    return CharStrmReader(func);
}

}
}

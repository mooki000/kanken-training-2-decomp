/* SPDX-License-Identifier: GPL-3.0-only
 * Adapted from NintendoWare4Ctr include/nw/ut/ut_Color.h (15ddb5632db5a6f0d2f46e3827fc78df468684bd).
 * The retail default constructor initializes a four-byte color to opaque white.
 * See src/nw4c/LICENSE.txt and THIRD_PARTY.md.
 */
#include <preinclude.h>
#include <nw/ut/ut_Color.h>
#include <cstring>

nw::ut::Color8::Color8()
{
    /* One representation copy, not four assignments to the channel bytes. */
    const u32 white = WHITE;
    std::memcpy(this, &white, sizeof(white));
}

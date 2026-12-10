/* SPDX-License-Identifier: GPL-3.0-only
 * TextureFlipInfo from NintendoWare4Ctr, sources/libraries/lyt/lyt_Window.cpp,
 * commit 15ddb5632db5a6f0d2f46e3827fc78df468684bd.
 * Modified 2026-12-07: external read-only use of the existing six-entry target table.
 * Modified 2026-12-10: declare the right-top corner helper beside the two bottom-corner helpers.
 * See src/nw4c/LICENSE.txt and THIRD_PARTY.md.
 */
#ifndef GAME_TEXTURE_COORDINATES_H
#define GAME_TEXTURE_COORDINATES_H

#include <preinclude.h>
#include <nw/lyt/lyt_Types.h>

namespace nw { namespace lyt { namespace local {
/* Layout of a flip-table entry from the public lyt_Window.cpp. */
struct TextureFlipInfo {
    u8 coords[VERTEX_MAX][2];
    u8 idx[2];
};

extern "C" {
extern TextureFlipInfo data_002436dc[6];
void func_00165420(math::VEC2 texCds[], const Size& polSize, const TexSize& texSize, u8 textureFlip);
void func_001651b8(math::VEC2 texCds[], const Size& polSize, const TexSize& texSize, u8 textureFlip);
void func_001652ec(math::VEC2 texCds[], const Size& polSize, const TexSize& texSize, u8 textureFlip);
}
} } }
#endif

/* SPDX-License-Identifier: GPL-3.0-only
 * NintendoWare4Ctr contributors; upstream sources/libraries/lyt/lyt_ArcResourceAccessor.cpp
 * https://github.com/ctrdecomp/NintendoWare4Ctr/tree/15ddb5632db5a6f0d2f46e3827fc78df468684bd
 * Pinned commit: 15ddb5632db5a6f0d2f46e3827fc78df468684bd
 * Modified 2026-12-07: select ArcResourceAccessor::GetTexture only; algorithm unchanged.
 * GNU GPL version 3; see src/nw4c/LICENSE.txt and THIRD_PARTY.md.
 */
#include <preinclude.h>
#include <nw/lyt/lyt_ArcResourceAccessor.h>

namespace nw {
namespace lyt {

const TextureInfo ArcResourceAccessor::GetTexture(const char *name)
{
    // ORIGINAL BUG: every TextureInfo copy here (and the registered copy) moves
    // the m_Padding tail bytes that no TextureInfo constructor initializes.
    TextureInfo texInfo = this->m_TextureList.FindTextureByName(name);
    if (texInfo.IsValid())
    {
        return texInfo;
    }
    else
    {
        texInfo = this->LoadTexture(name);

        if (texInfo.IsValid())
        {
            (void) m_TextureList.RegistTexture(name, texInfo);
        }

        return texInfo;
    }
}

}
}

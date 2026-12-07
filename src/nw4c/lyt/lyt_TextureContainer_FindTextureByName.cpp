/* SPDX-License-Identifier: GPL-3.0-only
 * NintendoWare4Ctr contributors; upstream sources/libraries/lyt/lyt_TextureContainer.cpp
 * https://github.com/ctrdecomp/NintendoWare4Ctr/tree/15ddb5632db5a6f0d2f46e3827fc78df468684bd
 * Pinned commit: 15ddb5632db5a6f0d2f46e3827fc78df468684bd
 * Modified 2026-12-07: select TextureContainer::FindTextureByName only; algorithm unchanged.
 * GNU GPL version 3; see src/nw4c/LICENSE.txt and THIRD_PARTY.md.
 */
#include <preinclude.h>
#include <cstring>
#include <nw/lyt/lyt_TextureContainer.h>

namespace nw {
namespace lyt {

const TextureInfo
TextureContainer::FindTextureByName(const char* name)
{
    for (Iterator iter = this->GetBeginIter(); iter != this->GetEndIter(); ++iter)
    {
        if (std::strcmp(name, iter->GetResourceName()) == 0)
        {
            // ORIGINAL BUG: the whole 20-byte record is copied, including the
            // m_Padding tail bytes that no TextureInfo constructor initializes.
            return iter->GetTextureInfo();
        }
    }

    // ORIGINAL BUG: the default TextureInfo sets only the texture object and
    // physical address; m_Size, m_RealSize, m_Format and m_Padding of the
    // returned miss record are uninitialized (only IsValid() is meaningful).
    return TextureInfo();
}

}
}

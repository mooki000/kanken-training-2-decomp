/* SPDX-License-Identifier: GPL-3.0-only
 * NintendoWare4Ctr contributors; upstream sources/libraries/lyt/lyt_ResourceAccessor.cpp
 * https://github.com/ctrdecomp/NintendoWare4Ctr/tree/15ddb5632db5a6f0d2f46e3827fc78df468684bd
 * Pinned commit: 15ddb5632db5a6f0d2f46e3827fc78df468684bd
 * Modified 2026-12-08: select ResourceAccessor::LoadTexture(const char*); algorithm unchanged.
 * GNU GPL version 3; see src/nw4c/LICENSE.txt and THIRD_PARTY.md.
 */
#include <preinclude.h>
#include <nw/lyt/lyt_ResourceAccessor.h>
#include <nw/lyt/lyt_Resources.h>
#include <nw/lyt/lyt_Util.h>

namespace nw {
namespace lyt {

const TextureInfo ResourceAccessor::LoadTexture(const char *name)
{
    u32 size = 0;
    void* pTexRes = this->GetResource(res::RESOURCETYPE_TEXTURE, name, &size);
    if (!pTexRes || size == 0)
    {
        return TextureInfo();
    }

    TextureInfo texInfo = lyt::LoadTexture(pTexRes, size);
    if (!texInfo.IsValid())
    {
        return TextureInfo();
    }

    return texInfo;
}

}
}

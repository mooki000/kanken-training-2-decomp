/* SPDX-License-Identifier: GPL-3.0-only
 * NintendoWare4Ctr contributors; upstream sources/libraries/lyt/lyt_Material.cpp
 * https://github.com/ctrdecomp/NintendoWare4Ctr/tree/15ddb5632db5a6f0d2f46e3827fc78df468684bd
 * Pinned commit: 15ddb5632db5a6f0d2f46e3827fc78df468684bd
 * Modified 2026-12-11: retain the non-const Material::GetBlendModePtr (upstream line 343) and
 * the four file-local offset helpers it uses (lines 32-50); body unchanged.
 * GNU GPL version 3; see src/nw4c/LICENSE.txt and THIRD_PARTY.md.
 */
#include <preinclude.h>
#include <nw/lyt/lyt_Common.h>
#include <nw/lyt/lyt_Material.h>

namespace nw {
namespace lyt {

namespace {

u32 CalcOffsetTexSRTAry(const internal::MatMemNums& bitNums)
{
    return sizeof(TexMap) * bitNums.texMap;
}

u32 CalcOffsetTexCoordGenAry(const internal::MatMemNums& bitNums)
{
    return CalcOffsetTexSRTAry(bitNums) + sizeof(TexSRT) * bitNums.texSRT;
}

u32 CalcOffsetGetAlphaCompare(const internal::MatMemNums& bitNums)
{
    return CalcOffsetTexCoordGenAry(bitNums) + sizeof(TexCoordGen) * bitNums.texCoordGen;
}

u32 CalcOffsetBlendMode(const internal::MatMemNums& bitNums)
{
    return CalcOffsetGetAlphaCompare(bitNums) + sizeof(AlphaCompare) * bitNums.alpComp;
}

}

BlendMode* Material::GetBlendModePtr()
{
    return internal::ConvertOffsToPtr<BlendMode>(this->m_pMem, CalcOffsetBlendMode(this->m_MemCap));
}

}
}

/* SPDX-License-Identifier: GPL-3.0-only
 * NintendoWare4Ctr contributors; upstream include/nw/snd/snd_Util.h
 * https://github.com/ctrdecomp/NintendoWare4Ctr/tree/15ddb5632db5a6f0d2f46e3827fc78df468684bd
 * Pinned commit: 15ddb5632db5a6f0d2f46e3827fc78df468684bd
 * Modified 2026-12-07: Util::BitFlag::GetValue, defined inline in the upstream header, is defined
 * here out of line (the header now only declares it): the original calls one shared copy at
 * 0x0018279c. The set-bit count of the inline GetTrueCount is restated by the file-local helper
 * CountTrueBits over the same flag word (the same computation; the header form reproduces the
 * instructions with a different register assignment). The value read is upstream's expression.
 * Replaces the accepted C provider. GNU GPL v3; see LICENSE.txt.
 */
#include <preinclude.h>
#include <nw/snd/snd_Util.h>

namespace nw {
namespace snd {
namespace internal {

namespace
{

// Number of set flag bits up to and including bitNumber, or 0 when bitNumber itself is clear
// (Util::BitFlag::GetTrueCount).
static u32 CountTrueBits(const nw::ut::ResU32* bitFlag, u32 bitNumber)
{
    bool ret = false;
    int count = 0;
    for (u32 i = 0; i <= bitNumber; ++i)
    {
        if (*bitFlag & (1u << i))
        {
            ++count;
            if (i == bitNumber)
            {
                ret = true;
            }
        }
    }
    if (ret)
    {
        return count;
    }
    return 0;
}

} // namespace

bool Util::BitFlag::GetValue(u32* value, u32 bitNumber) const
{
    u32 count = CountTrueBits(&bitFlag, bitNumber);

    if (count == 0)
    {
        return false;
    }

    *value = *reinterpret_cast<const nw::ut::ResU32*>(ut::AddOffsetToPtr(this, (count * sizeof(nw::ut::ResU32))));
    return true;
}

} // namespace internal
} // namespace snd
} // namespace nw

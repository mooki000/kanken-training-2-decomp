/* SPDX-License-Identifier: GPL-3.0-only
 * NintendoWare4Ctr contributors; declaration in upstream include/nw/snd/snd_BankFile.h;
 * packed option lookup adapted from Util::BitFlag::GetValueF32 in include/nw/snd/snd_Util.h.
 * https://github.com/ctrdecomp/NintendoWare4Ctr/tree/15ddb5632db5a6f0d2f46e3827fc78df468684bd
 * Pinned commit: 15ddb5632db5a6f0d2f46e3827fc78df468684bd
 * Modified 2026-12-12: implement the bank pitch getter at 0x001f4634 using the shared
 * GetTrueCount and the same ResF32 slot calculation, returning 1.0f when bit 3 is absent.
 * GNU GPL v3; see LICENSE.txt.
 */
#include <preinclude.h>
#include <nw/snd/snd_BankFile.h>

namespace nw {
namespace snd {
namespace internal {

f32 BankFile::VelocityRegion::GetPitch() const
{
    // Output-shaping: the options reference, non-const bit number, byte offset and
    // value locals reproduce the register assignment and separate return paths.
    const Util::BitFlag& options = optionParameter;
    u32 pitchBit = 3;
    const u32 count = options.GetTrueCount(pitchBit);
    if (count != 0)
    {
        // GetTrueCount is one-based: the flag word occupies slot zero.
        // ORIGINAL BUG: a truncated bank with the pitch bit set can end before
        // this slot; the packed option read does not check the file extent.
        const u32 offset = count * sizeof(ut::ResF32);
        const f32 value = *static_cast<const ut::ResF32*>(ut::AddOffsetToPtr(&options, offset));
        return value;
    }
    return 1.0f;
}

} // namespace internal
} // namespace snd
} // namespace nw

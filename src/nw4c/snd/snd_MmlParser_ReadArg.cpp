/* SPDX-License-Identifier: GPL-3.0-only
 * NintendoWare4Ctr contributors; upstream sources/libraries/snd/snd_MmlParser.cpp
 * https://github.com/ctrdecomp/NintendoWare4Ctr/tree/15ddb5632db5a6f0d2f46e3827fc78df468684bd
 * Pinned commit: 15ddb5632db5a6f0d2f46e3827fc78df468684bd
 * Modified 2026-12-12: ReadArg on the native sequence types. Its three private helpers
 *   are inline in snd_MmlParser.h. Use unsigned wrap for random scaling and the existing
 *   CalcRandom provider (0x00180418), which returns the upper half of the generator state.
 * GNU GPL version 3; see src/nw4c/LICENSE.txt and THIRD_PARTY.md.
 */
#include <preinclude.h>
#include <nw/snd/snd_MmlParser.h>
#include "game/audio_voice.h"

namespace nw {
namespace snd {
namespace internal {
namespace driver {

s32 MmlParser::ReadArg(const u8** ptr, SequenceSoundPlayer* player, SequenceTrack* track, SeqArgType argType) const
{
    /* ORIGINAL BUG: no remaining length is supplied. A truncated operand, including
     * an unterminated continuation sequence, can read past the sequence data. */
    s32 arg = 0;
    switch (argType)
    {
    case SEQ_ARG_U8:
        arg = ReadByte(ptr);
        break;
    case SEQ_ARG_S16:
        arg = Read16(ptr);
        break;
    case SEQ_ARG_VMIDI:
        arg = ReadVar(ptr);
        break;
    case SEQ_ARG_VARIABLE:
    {
        u8 varNo = ReadByte(ptr);
        const vs16* varPtr = GetVariablePtr(player, track, varNo);
        if (varPtr != NULL)
        {
            arg = *varPtr;
        }
        break;
    }
    case SEQ_ARG_RANDOM:
    {
        s32 min = static_cast<s16>(Read16(ptr));
        s32 max = static_cast<s16>(Read16(ptr));
        u32 rand = func_00180418();
        /* ORIGINAL BUG: for min = -32768, max = 32767 and rand = 32768, the product
         * wraps to a negative value before the shift, giving a result outside [min, max]. */
        s32 scaled = static_cast<s32>(static_cast<u32>(max - min + 1) * rand);
        arg = min + (scaled >> 16);
        break;
    }
    default:
        break;
    }
    return arg;
}

} // namespace driver
} // namespace internal
} // namespace snd
} // namespace nw

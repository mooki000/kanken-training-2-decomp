/* SPDX-License-Identifier: GPL-3.0-only
 * Adapted from NintendoWare4Ctr (commit 15ddb5632db5a6f0d2f46e3827fc78df468684bd).
 * https://github.com/ctrdecomp/NintendoWare4Ctr/tree/15ddb5632db5a6f0d2f46e3827fc78df468684bd
 * GNU GPL version 3; see src/nw4c/LICENSE.txt and THIRD_PARTY.md.
 */
#include "game/audio_voice.h"

typedef unsigned char u8;
typedef unsigned short u16;
typedef short s16;
typedef volatile short vs16;
typedef int s32;
typedef unsigned int u32;

struct MmlParser {
    u8 ReadByte(const u8 **ptr) const { return *(*ptr)++; }

    u16 Read16(const u8 **ptr) const
    {
        u16 val = ReadByte(ptr);
        val <<= 8;
        val |= ReadByte(ptr);
        return val;
    }

    s32 ReadVar(const u8 **ptr) const
    {
        /* ORIGINAL BUG: ReadVar shifts a 32-bit accumulator with no continuation-byte length bound;
         * computing in u32 avoids C++ signed left-shift UB while preserving exact 32-bit wrap. */
        u32 val = 0;
        u8 b;
        do {
            b = ReadByte(ptr);
            val = (val << 7) | (b & 0x7f);
        } while (b & 0x80);
        return static_cast<s32>(val);
    }

    vs16 *GetVariablePtr(struct SequencePlayer *player, struct AnimationTrack *track, int varNo) const
    {
        if (varNo < 0x20)
            return func_0016504c(player, varNo);
        if (varNo < 0x30)
            return func_00169f9c(track, varNo - 0x20);
        return 0;
    }
};

extern "C" s32 func_00164efc(const MmlParser *self, const u8 **ptr,
                             struct SequencePlayer *player,
                             struct AnimationTrack *track,
                             u32 argType)
{
    s32 arg = 0;
    switch (argType) {
    case 1:
        arg = self->ReadByte(ptr);
        break;
    case 2:
        arg = self->Read16(ptr);
        break;
    case 3:
        arg = self->ReadVar(ptr);
        break;
    case 5: {
        int varNo = self->ReadByte(ptr);
        vs16 *varPtr = self->GetVariablePtr(player, track, varNo);
        if (varPtr != 0) {
            arg = *varPtr;
        }
        break;
    }
    case 4: {
        s32 min = static_cast<s16>(self->Read16(ptr));
        s32 max = static_cast<s16>(self->Read16(ptr));
        u32 rand = func_00180418();
        /* ORIGINAL BUG: For min == -32768, max == 32767 and RNG output 32768, (max - min + 1) * rand
         * equals 0x80000000 and wraps to negative before >> 16, yielding a result outside [min, max].
         * Multiplying as u32 reproduces the original ARM 32-bit low-word arithmetic without signed UB. */
        s32 scaled = static_cast<s32>(static_cast<u32>(max - min + 1) * rand);
        arg = min + (scaled >> 16);
        break;
    }
    default:
        break;
    }
    return arg;
}

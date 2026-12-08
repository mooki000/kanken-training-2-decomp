/* SPDX-License-Identifier: GPL-3.0-only
 * NintendoWare4Ctr contributors; upstream sources/libraries/snd/snd_WaveSoundFile.cpp
 * https://github.com/ctrdecomp/NintendoWare4Ctr/tree/15ddb5632db5a6f0d2f46e3827fc78df468684bd
 * Pinned commit: 15ddb5632db5a6f0d2f46e3827fc78df468684bd
 * Modified 2026-12-07: select WaveSoundFile::WaveSoundInfo::GetSendValue and the file-local
 * constants/SendValue type it uses; algorithm unchanged.
 * GNU GPL version 3; see src/nw4c/LICENSE.txt and THIRD_PARTY.md.
 */
#include <preinclude.h>
#include <nw/snd/snd_WaveSoundFile.h>
#include <nw/ut/ut_Inlines.h>

namespace nw {
namespace snd {
namespace internal {

namespace {

const u8 DEFAULT_MAIN_SEND = 127;
const u8 DEFAULT_FX_SEND = 0;

enum WaveSoundInfoBitFlag
{
    WAVE_SOUND_INFO_PAN = 0x00,
    WAVE_SOUND_INFO_PITCH,
    WAVE_SOUND_INFO_SEND = 0x08,
    WAVE_SOUND_INFO_ENVELOPE,
    WAVE_SOUND_INFO_RANDOMIZER
};

struct SendValue
{
    u8 mainSend;
    Util::Table<u8,u8> fxSend;
};

} // namespace

void WaveSoundFile::WaveSoundInfo::GetSendValue(u8* mainSend, u8* fxSend, u8 fxSendCount) const
{
    u32 value;
    bool result = optionParameter.GetValue( &value, WAVE_SOUND_INFO_SEND );
    if (result == false)
    {
        *mainSend = DEFAULT_MAIN_SEND;
        for (int i = 0; i < fxSendCount; i++)
        {
            fxSend[i] = DEFAULT_FX_SEND;
        }
        return;
    }

    const SendValue& sendValue = *reinterpret_cast<const SendValue*>(ut::AddOffsetToPtr(this, value));

    NW_ASSERT(fxSendCount <= sendValue.fxSend.count);
    *mainSend = sendValue.mainSend;
    int countSize = sendValue.fxSend.count > AUX_BUS_NUM ? AUX_BUS_NUM : sendValue.fxSend.count;
    for (int i = 0; i < countSize; i++)
    {
        fxSend[i] = sendValue.fxSend.item[i];
    }
}

} // namespace internal
} // namespace snd
} // namespace nw

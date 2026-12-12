/* SPDX-License-Identifier: GPL-3.0-only
 * NintendoWare4Ctr contributors; upstream sources/libraries/snd/snd_SoundArchivePlayer.cpp
 * https://github.com/ctrdecomp/NintendoWare4Ctr/tree/15ddb5632db5a6f0d2f46e3827fc78df468684bd
 * Pinned commit: 15ddb5632db5a6f0d2f46e3827fc78df468684bd
 * Modified 2026-12-12: SequenceNoteOnCallback::NoteOn only. The retail Bank
 *   consumes the player's two readers. See snd_SoundArchivePlayer.h for the
 *   virtual override and its address-bound implementation entry.
 * GNU GPL version 3; see src/nw4c/LICENSE.txt and THIRD_PARTY.md.
 */
#include <preinclude.h>
#include <nw/snd/snd_SoundArchivePlayer.h>
#include <nw/snd/snd_Bank.h>

namespace nw {
namespace snd {

extern "C" internal::driver::Channel* func_001d1c10(
    SoundArchivePlayer::SequenceNoteOnCallback* callback,
    internal::driver::SequenceSoundPlayer* seqPlayer, u8 bankIndex,
    const internal::driver::NoteOnInfo& noteOnInfo)
{
    if (!callback->GetSoundArchivePlayer().IsAvailable())
        return NULL;

    // ORIGINAL BUG: MmlParser::CommandProc (0x001f31ac) accepts a bank-select
    // byte without limiting it to 0..3. A subsequent note with that track's
    // bankIndex >= 4 and an available archive indexes past both reader arrays.
    // No such value is assumed to occur in the game's shipped sequences.
    const internal::BankFileReader& bankReader = seqPlayer->GetBankFileReader(bankIndex);
    internal::driver::Bank bank;
    internal::driver::Channel* channel = bank.NoteOn(
        bankReader, seqPlayer->GetWaveArchiveFileReader(bankIndex), noteOnInfo);

    // The thread counts requests even when the bank returns no channel.
    internal::driver::SoundThread::GetInstance().IncrNoteOnCount();
    return channel;
}

} // namespace snd
} // namespace nw

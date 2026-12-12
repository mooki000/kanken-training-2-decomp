/* SPDX-License-Identifier: GPL-3.0-only
 * NintendoWare4Ctr contributors; upstream sources/libraries/snd/snd_SoundArchivePlayer.cpp
 * https://github.com/ctrdecomp/NintendoWare4Ctr/tree/15ddb5632db5a6f0d2f46e3827fc78df468684bd
 * Pinned commit: 15ddb5632db5a6f0d2f46e3827fc78df468684bd
 * Modified 2026-12-12: SequenceNoteOnCallback::NoteOn only, adapted from VoiceResume's
 *   retail reader-pair implementation. Keep the callback and archive-player prefixes,
 *   the address-bound Bank::NoteOn and the existing sound-thread counter.
 * GNU GPL version 3; see src/nw4c/LICENSE.txt and THIRD_PARTY.md.
 */
#include <preinclude.h>
#include <nw/snd/snd_SequenceSoundPlayer.h>
#include <nw/snd/snd_Bank.h>
#include "game/object_manager.h"

namespace nw {
namespace snd {

// [INFERENCE] At 0x001d1c10 the callback holds the player at +4 and the player the archive at +4.
struct W24eSoundLayer {
    unsigned reserved00;
    const SoundArchive* archive;
};
struct W24eSoundChannel {
    unsigned reserved00;
    const W24eSoundLayer* layer;
};

// [INFERENCE] Retail Bank::NoteOn takes the bank and wave archive readers directly.
// It reads a velocity region and wave and returns the allocated Channel or NULL.
extern "C" internal::driver::Channel* func_001f2f60(const internal::driver::Bank* bank,
    const internal::BankFileReader& bankReader, const internal::WaveArchiveFileReader& warcReader,
    const internal::driver::NoteOnInfo& noteOnInfo);

extern "C" internal::driver::Channel* func_001d1c10(W24eSoundChannel* callback,
    internal::driver::SequenceSoundPlayer* seqPlayer, u8 bankIndex,
    const internal::driver::NoteOnInfo& noteOnInfo)
{
    if (!callback->layer->archive || !callback->layer->archive->IsAvailable()) return NULL;

    /* ORIGINAL BUG: an available archive does not guarantee a valid bank number.
     * A bankIndex of four or more indexes both reader arrays out of bounds.
     * [INFERENCE] Well-formed sequences supply only bank numbers 0 through 3. */
    const internal::BankFileReader& bankReader = seqPlayer->GetBankFileReader(bankIndex);
    internal::driver::Bank bank;
    // [INFERENCE] Empty Bank construction and destruction share the folded identity 0x00125b54.
    func_00125b54(&bank);
    internal::driver::Channel* channel = func_001f2f60(
        &bank, bankReader, seqPlayer->GetWaveArchiveFileReader(bankIndex), noteOnInfo);
    ObjectManager* manager = func_00185d1c();
    ++manager->voice_requests;
    func_00125b54(&bank);
    return channel;
}

} // namespace snd
} // namespace nw

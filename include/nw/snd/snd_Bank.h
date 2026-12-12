/* SPDX-License-Identifier: GPL-3.0-only
 * NintendoWare4Ctr contributors; upstream include/nw/snd/snd_Bank.h
 * https://github.com/ctrdecomp/NintendoWare4Ctr/tree/15ddb5632db5a6f0d2f46e3827fc78df468684bd
 * Pinned commit: 15ddb5632db5a6f0d2f46e3827fc78df468684bd
 * Modified 2026-10-17: standalone UTF-8 and relative include normalization.
 * Modified 2026-12-12: retail NoteOn uses the sequence player's two file readers,
 *   not the 3.7.4 bank file, archive, archive player and player heap data manager.
 * GNU GPL version 3; see LICENSE.txt.
 */
#ifndef NW_SND_BANK_H_
#define NW_SND_BANK_H_

#include "snd_NoteOnCallback.h"
#include "snd_BankFileReader.h"
#include "snd_WaveArchiveFileReader.h"

namespace nw {
namespace snd {

namespace internal {
namespace driver {

struct Bank
{
    Bank();
    ~Bank();

    // [INFERENCE] 0x001f2f60 calls ReadVelocityRegionInfo and GetWaveFile on
    // the two readers and forwards the note's callback and data to AllocChannel.
    Channel* NoteOn(const BankFileReader& bankReader, const WaveArchiveFileReader& warcReader,
        const NoteOnInfo& noteOnInfo) const;
};

} // namespace driver
} // namespace internal
} // namespace snd
} // namespace nw


#endif // NW_SND_BANK_H_


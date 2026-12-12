/* SPDX-License-Identifier: GPL-3.0-only
 * NintendoWare4Ctr contributors; upstream sources/libraries/snd/snd_SequenceSound.cpp
 * https://github.com/ctrdecomp/NintendoWare4Ctr/tree/15ddb5632db5a6f0d2f46e3827fc78df468684bd
 * Pinned commit: 15ddb5632db5a6f0d2f46e3827fc78df468684bd
 * Modified 2026-12-12: selected Setup. Retail sends priority, release-priority
 *   fix and the sequence userproc in the same command. Use the existing queue.
 * GNU GPL version 3; see src/nw4c/LICENSE.txt and THIRD_PARTY.md.
 */
#include <preinclude.h>
#include <new>
#include <nw/snd/snd_SequenceSound.h>
#include <nw/snd/snd_DriverCommand.h>

namespace nw {
namespace snd {
namespace internal {

// [INFERENCE] Tool-driven split: separate allocation and typed event
// initialization as in the previous queue producer. Combining them changes
// when the command's trailing arguments are saved across the allocation.
static DriverCommandSeqInit* AllocateCommand(StreamManager* manager)
{
    DriverCommandSeqInit* command = new (func_0019147c(manager, sizeof(DriverCommandSeqInit) / sizeof(u32)))
        DriverCommandSeqInit;
    command->start = manager->write_index;
    return command;
}

void SequenceSound::Setup(driver::SequenceTrackAllocator* trackAllocator, u32 allocTracks,
    driver::NoteOnCallback* callback, u8 channelPriority, bool isReleasePriorityFix,
    SequenceUserprocCallback userprocCallback, void* userprocCallbackArg)
{
    StreamManager* manager = func_001916e8();
    DriverCommandSeqInit* command = AllocateCommand(manager);
    command->Initialize(&m_SequenceSoundPlayerInstance, trackAllocator, allocTracks, callback,
        channelPriority, isReleasePriorityFix, userprocCallback, userprocCallbackArg);
    func_00191458(manager, command);
}

} // namespace internal
} // namespace snd
} // namespace nw

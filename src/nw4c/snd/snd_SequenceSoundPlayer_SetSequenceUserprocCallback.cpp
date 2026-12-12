/* SPDX-License-Identifier: GPL-3.0-only
 * NintendoWare4Ctr contributors; upstream sources/libraries/snd/snd_SequenceSoundPlayer.cpp
 * https://github.com/ctrdecomp/NintendoWare4Ctr/tree/15ddb5632db5a6f0d2f46e3827fc78df468684bd
 * Pinned commit: 15ddb5632db5a6f0d2f46e3827fc78df468684bd
 * Modified 2026-12-12: selected SetSequenceUserprocCallback, called when
 *   DriverCommand::ProcessCommandList consumes the combined sequence setup command.
 * GNU GPL version 3; see src/nw4c/LICENSE.txt and THIRD_PARTY.md.
 */
#include <preinclude.h>
#include <nw/snd/snd_SequenceSoundPlayer.h>

namespace nw {
namespace snd {
namespace internal {
namespace driver {

void SequenceSoundPlayer::SetSequenceUserprocCallback(SequenceUserprocCallback callback, void* arg)
{
    m_SequenceUserprocCallback = callback;
    m_pSequenceUserprocCallbackArg = arg;
}

} // namespace driver
} // namespace internal
} // namespace snd
} // namespace nw

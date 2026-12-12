/* SPDX-License-Identifier: GPL-3.0-only
 * NintendoWare4Ctr contributors; upstream sources/libraries/snd/snd_SoundThread.cpp
 * https://github.com/ctrdecomp/NintendoWare4Ctr/tree/15ddb5632db5a6f0d2f46e3827fc78df468684bd
 * Pinned commit: 15ddb5632db5a6f0d2f46e3827fc78df468684bd
 * Modified 2026-12-12: UnregisterPlayerCallback only, against the retail SoundThread layout.
 * GNU GPL version 3; see src/nw4c/LICENSE.txt and THIRD_PARTY.md.
 */
#include <preinclude.h>
#include <nw/snd/snd_SoundThread.h>

namespace nw {
namespace snd {
namespace internal {
namespace driver {

void SoundThread::UnregisterPlayerCallback(PlayerCallback* callback)
{
    m_PlayerCallbackList.Erase(callback);
}

} // namespace driver
} // namespace internal
} // namespace snd
} // namespace nw

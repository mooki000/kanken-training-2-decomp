/* SPDX-License-Identifier: GPL-3.0-only
 * NintendoWare4Ctr contributors; upstream sources/libraries/snd/snd_ChannelManager.cpp:71
 * https://github.com/ctrdecomp/NintendoWare4Ctr/tree/15ddb5632db5a6f0d2f46e3827fc78df468684bd
 * Pinned commit: 15ddb5632db5a6f0d2f46e3827fc78df468684bd
 * Modified 2026-12-12: UpdateAllChannel only, using the retail Channel layout.
 * GNU GPL version 3; see src/nw4c/LICENSE.txt and THIRD_PARTY.md.
 */
#include <preinclude.h>
#include <nw/snd/snd_ChannelManager.h>

namespace nw { namespace snd { namespace internal { namespace driver {

void ChannelManager::UpdateAllChannel()
{
    for (ChannelList::Iterator itr = m_ChannelList.GetBeginIter(); itr != m_ChannelList.GetEndIter(); )
    {
        ChannelList::Iterator curItr = itr++;
        curItr->Update(true);
    }
}

} } } } // namespace nw::snd::internal::driver

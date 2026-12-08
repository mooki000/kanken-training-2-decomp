/* SPDX-License-Identifier: GPL-3.0-only
 * NintendoWare4Ctr contributors; upstream sources/libraries/snd/snd_SoundDataManager.cpp
 * https://github.com/ctrdecomp/NintendoWare4Ctr/tree/15ddb5632db5a6f0d2f46e3827fc78df468684bd
 * Pinned commit: 15ddb5632db5a6f0d2f46e3827fc78df468684bd
 * Modified 2026-12-08: select SoundDataManager::SoundDataManager(); body unchanged.
 * GNU GPL version 3; see src/nw4c/LICENSE.txt and THIRD_PARTY.md.
 */
#include <preinclude.h>
#include <nw/snd/snd_SoundDataManager.h>

namespace nw {
namespace snd {

SoundDataManager::SoundDataManager():
    m_pFileTable (NULL),
    m_pFileManager(NULL)
{
}

} // namespace nw::snd
} // namespace nw

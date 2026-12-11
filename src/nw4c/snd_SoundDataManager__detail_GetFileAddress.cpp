/* SPDX-License-Identifier: GPL-3.0-only
 * NintendoWare4Ctr contributors; upstream sources/libraries/snd/snd_SoundDataManager.cpp
 * https://github.com/ctrdecomp/NintendoWare4Ctr/tree/15ddb5632db5a6f0d2f46e3827fc78df468684bd
 * Pinned commit: 15ddb5632db5a6f0d2f46e3827fc78df468684bd
 * Modified 2026-12-10: select SoundDataManager::detail_GetFileAddress(SoundArchive::FileId) const;
 * body unchanged (a virtual call of GetFileAddressImpl). Replaces the accepted provider
 * src/wave8/func_0016a92c.cpp. GNU GPL v3; see LICENSE.txt.
 */
#include <preinclude.h>
#include <nw/snd/snd_SoundDataManager.h>

namespace nw {
namespace snd {

const void* SoundDataManager::detail_GetFileAddress(SoundArchive::FileId fileId) const
{
    return GetFileAddressImpl(fileId);
}

} // namespace nw::snd
} // namespace nw

/* SPDX-License-Identifier: GPL-3.0-only
 * NintendoWare4Ctr contributors; upstream sources/libraries/snd/snd_SoundArchive.cpp
 * https://github.com/ctrdecomp/NintendoWare4Ctr/tree/15ddb5632db5a6f0d2f46e3827fc78df468684bd
 * Pinned commit: 15ddb5632db5a6f0d2f46e3827fc78df468684bd
 * Modified 2026-12-07: selected GetItemLabel. With the retail parameters hook: a label from the
 * hook (vtable +0x0c) takes precedence over the file reader's. GNU GPL v3; see LICENSE.txt.
 */
#include <preinclude.h>
#include <nw/snd/snd_SoundArchive.h>
#include <nw/snd/snd_SoundArchiveFileReader.h>

namespace nw {
namespace snd {

const char* SoundArchive::GetItemLabel(ItemId id) const
{
    if (m_pParametersHook != NULL)
    {
        const char* label = m_pParametersHook->GetItemLabel(id);
        if (label != NULL)
        {
            return label;
        }
    }
    return m_pFileReader->GetItemLabel(id);
}

} // namespace snd
} // namespace nw

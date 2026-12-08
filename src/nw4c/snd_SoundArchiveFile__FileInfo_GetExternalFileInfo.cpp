/* SPDX-License-Identifier: GPL-3.0-only
 * NintendoWare4Ctr contributors; upstream sources/libraries/snd/snd_SoundArchiveFile.cpp
 * https://github.com/ctrdecomp/NintendoWare4Ctr/tree/15ddb5632db5a6f0d2f46e3827fc78df468684bd
 * Pinned commit: 15ddb5632db5a6f0d2f46e3827fc78df468684bd
 * Modified 2026-12-07: selected FileInfo::GetExternalFileInfo with GetFileLocationType written
 * inline (it is also out of line at 0x001441d4); body unchanged. Replaces the accepted C provider.
 * GNU GPL v3; see LICENSE.txt.
 */
#include <preinclude.h>
#include <nw/snd/snd_SoundArchiveFile.h>

namespace nw {
namespace snd {
namespace internal {

inline SoundArchiveFile::FileLocationType SoundArchiveFile::FileInfo::GetFileLocationType() const
{
    switch(toFileLocation.typeId)
    {
    case 8716:
        return FILE_LOCATION_TYPE_INTERNAL;
    case 8717:
        return FILE_LOCATION_TYPE_EXTERNAL;
    case 0:
        return FILE_LOCATION_TYPE_NONE;
    default:
        NW_ASSERTMSG(false, "invalid file location type");
        return FILE_LOCATION_TYPE_NONE;
    }
}

const SoundArchiveFile::ExternalFileInfo*
SoundArchiveFile::FileInfo::GetExternalFileInfo() const
{
    if(GetFileLocationType() != FILE_LOCATION_TYPE_EXTERNAL)
    {
        return NULL;
    }

    return reinterpret_cast<const ExternalFileInfo*>(
        ut::AddOffsetToPtr(this, toFileLocation.offset));
}

} // namespace internal
} // namespace snd
} // namespace nw

/* SPDX-License-Identifier: GPL-3.0-only
 * Adapted from ctrdecomp/NintendoWare4Ctr sources/libraries/snd/snd_SoundArchiveFileReader.cpp
 * https://github.com/ctrdecomp/NintendoWare4Ctr/tree/15ddb5632db5a6f0d2f46e3827fc78df468684bd
 * Pinned commit: 15ddb5632db5a6f0d2f46e3827fc78df468684bd
 * Modified 2026-12-06: isolated SoundArchiveFileReader::ReadWaveArchiveInfo (func_001f2b04)
 * using shared game/archive.h and game/archive_resource.h contracts.
 * GNU GPL version 3; see src/nw4c/LICENSE.txt and THIRD_PARTY.md.
 */
#include "game/archive.h"
#include "game/archive_resource.h"

namespace {
struct FileInfo {
    unsigned file_size;
    unsigned offset;
    const char *path;
    FileInfo() : file_size(0xffffffffu), offset(0xffffffffu), path(0) {}
};

static bool read_file_info(const SoundArchiveReader *reader, unsigned id, FileInfo *info)
{
    const ArchiveResourceReference *reference = func_00144114(reader->info, id);
    if (!reference)
        return false;
    switch (func_001441d4(reference)) {
    case 0: {
        const ArchiveInternalFile *file = func_001441f8(reference);
        info->file_size = file->size;
        break;
    }
    case 1:
        info->path = func_001441a8(reference);
        break;
    case 2:
        return false;
    }
    return true;
}
}

extern "C" bool func_001f2b04(const SoundArchiveReader *reader, unsigned id,
                              SoundArchiveWaveInfo *out)
{
    const ArchiveStreamInfo *info = func_001f2030(reader->info, id);
    if (!info)
        return false;
    out->file_id = info->file_id;
    FileInfo file_info;
    if (!read_file_info(reader, out->file_id, &file_info))
        return false;
    out->size = file_info.file_size;
    return true;
}

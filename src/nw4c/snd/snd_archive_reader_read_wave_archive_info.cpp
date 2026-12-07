#include "game/archive.h"
#include "game/archive_resource.h"

/* [INFERENCE] Sound-archive reader: wave-archive info lookup. Re-authored for
 * this checkpoint from the project's own analysis of this function's code; it
 * is not adapted from any upstream implementation file. */

namespace {
/* [INFERENCE] Local file-info record (same layout as ArchiveFileLocation);
 * construction marks the size and offset unknown and the path absent. */
struct LocalFileLocation : ArchiveFileLocation {
    LocalFileLocation()
    {
        size = 0xffffffffu;
        offset = 0xffffffffu;
        path = 0;
    }
};

/* [INFERENCE] File-info read for one file id: an internal entry supplies the
 * size, an external entry the path; a missing or type-2 entry fails and any
 * other type keeps the defaults. */
static bool read_file_location(const SoundArchiveReader *reader, unsigned file_id,
                               ArchiveFileLocation *location)
{
    const ArchiveResourceReference *reference = func_00144114(reader->info, file_id);
    if (!reference)
        return false;
    switch (func_001441d4(reference)) {
    case 0:
        /* ORIGINAL BUG: func_001441f8 returns null unless the reference is an
         * internal-file reference; its result is read without a null check. */
        location->size = func_001441f8(reference)->size;
        break;
    case 1:
        location->path = func_001441a8(reference);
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
    LocalFileLocation location;
    if (!read_file_location(reader, out->file_id, &location))
        return false;
    out->size = location.size;
    return true;
}

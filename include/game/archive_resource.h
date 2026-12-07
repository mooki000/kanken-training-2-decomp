#ifndef GAME_ARCHIVE_RESOURCE_H
#define GAME_ARCHIVE_RESOURCE_H
#include <stdbool.h>
#include "game/archive.h"
struct ArchiveIndex;
struct ArchiveResourceReference {
    unsigned short type, reserved02;
    int offset;
};
struct ArchiveReferenceTable {
    unsigned count;
#ifndef __cplusplus
    struct ArchiveResourceReference entries[];
#endif
};
struct SoundArchiveInfo;
struct SoundArchiveReader;
struct ArchiveInternalFile { unsigned group, offset, size; };
struct ArchiveFileLocation { unsigned size, offset; const char *path; };
struct ArchiveResourceInfo { unsigned file_id, size; unsigned char external; };
/* [INFERENCE] Leading file-id word of a type-6 archive info record. */
struct ArchiveStreamInfo {
    unsigned file_id;
};
#ifdef __cplusplus
extern "C" {
#endif
extern bool func_00140e88(const struct ArchiveIndex *index, unsigned resource_id,
                           struct ArchiveResourceInfo *out);
extern const struct ArchiveResourceReference *func_00144114(const struct SoundArchiveInfo *info,
                                                            unsigned resource_id);
extern unsigned func_001441d4(const struct ArchiveResourceReference *reference);
extern const struct ArchiveInternalFile *func_001441f8(const struct ArchiveResourceReference *reference);
extern const char *func_001441a8(const struct ArchiveResourceReference *reference);
extern const struct ArchiveStreamInfo *func_001f2030(const struct SoundArchiveInfo *info,
                                                     unsigned resource_id);
#ifdef __cplusplus
}
#endif
#endif

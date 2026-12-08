#ifndef GAME_SOUND_FORMAT_H
#define GAME_SOUND_FORMAT_H

struct ArchiveBlockHeader;
struct ArchiveBlockReference;
struct ArchiveFile;

#include <stdbool.h>

#include "game/archive.h"

struct SequenceFile {
    unsigned signature;
    unsigned char reserved04[4];
    unsigned version;
    unsigned char reserved0c[4];
    unsigned short block_count;
    unsigned char reserved12[2];
#ifndef __cplusplus
    struct ArchiveBlockReference blocks[];
#endif
};

struct SequenceLabelTable;
struct SequenceLabelEntry { unsigned reserved00, offset; };
struct SequenceLabelTable {
    int count;
#ifndef __cplusplus
    struct SequenceLabelEntry entries[];
#endif
};
struct SequenceLabelRecord {
    unsigned reserved00, value, reserved08;
#ifndef __cplusplus
    char name[];
#endif
};
struct SequenceReader {
    const struct SequenceFile *file;
    const unsigned char *data;
    const struct SequenceLabelTable *labels;
};

#ifdef __cplusplus
extern "C" {
#endif
extern const struct ArchiveBlockHeader *func_00153de8(const struct SequenceFile *file);
extern const struct ArchiveBlockHeader *func_00153e54(const struct SequenceFile *file);
extern int func_001f240c(const struct SequenceLabelTable *labels,
                         const char *name, unsigned *offset);
#ifdef __cplusplus
}
#endif

#endif

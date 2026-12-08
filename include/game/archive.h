#ifndef GAME_ARCHIVE_H
#define GAME_ARCHIVE_H

struct PackageAttribute;
struct PackageFile;
struct PackageView;
struct SoundWaveFile;
struct SoundWaveInfo;
struct SoundWaveReader;


#include <stdbool.h>

#ifdef __cplusplus
extern "C" {
#endif

/* Partial resource-file header views. Only accessed fields are named. */
struct ArchiveBlockReference {
    unsigned short type;                   /* 0x00 */
    unsigned char reserved02[2];
    unsigned offset;                       /* 0x04 */
    unsigned size;                         /* 0x08 */
};

struct ArchiveFile {
    unsigned signature;                    /* 0x00 */
    unsigned short byte_order, header_size;
    unsigned version;                      /* 0x08 */
    unsigned file_size;
    unsigned short block_count, reserved12;
#ifdef __cplusplus
    /* C++ units read only the fixed fields (signature, version); none indexes
     * blocks. The two references are an observed prefix, not the complete extent
     * of every resource file. */
    struct ArchiveBlockReference blocks[2];
#else
    /* Serialized files supply block_count records after the fixed header. */
    struct ArchiveBlockReference blocks[];
#endif
};

/* [INFERENCE] The stored tag is 16-bit, but the original comparisons consume
 * the full incoming core word. Do not truncate it at the shared endpoint. */
extern const struct ArchiveBlockReference *func_001650f8(
    const struct ArchiveFile *file, unsigned type);
extern unsigned func_001f1f20(const struct ArchiveFile *file);
extern unsigned func_001f1f34(const struct ArchiveFile *file);
extern unsigned func_001f1f4c(const struct ArchiveFile *file);
extern bool func_001f1ebc(const struct ArchiveFile *file);
extern bool func_001f1ed8(const struct ArchiveFile *file);

struct SoundContainerFile {
    unsigned char reserved00[0x14];
    struct ArchiveBlockReference blocks[3];
};

struct ArchiveBlockHeader {
    unsigned signature;                    /* 0x00 */
    unsigned char reserved04[4];
};

/* A typed, self-relative resource reference; unsupported types resolve to null. */
struct RelativeReference {
    unsigned short type;
    unsigned short reserved;
    int offset;
};

struct ResourceBlock {
    const struct ArchiveFile *file;
    const struct RelativeReference *reference;
};

/* Two consecutive words, also used by the pair setter at 0x00136448. */
struct WordPair {
    unsigned int first;
    unsigned int second;
};

/* ARMCC C++ clients use these fixed prefixes only. C's zero-size flexible tails
 * describe the following serialized storage without changing either ABI layout. */

extern unsigned func_0014766c(const struct SoundContainerFile *file);
extern unsigned func_001476ac(const struct SoundContainerFile *file);

/* [INFERENCE] Natural callers consume the returned result-object pointer. */
extern struct WordPair *func_00194a34(struct WordPair *out, unsigned result);
extern void func_00136448(struct WordPair *pair, unsigned int first, unsigned int second);
extern const void *func_0017ded4(const struct RelativeReference *reference);

#ifdef __cplusplus
}
#endif

struct SoundWaveReader {
    const struct SoundWaveFile *file;
    const struct SoundWaveInfo *info;
    const void *data;
    unsigned char relocated;
};

struct SoundWaveFile {
    unsigned signature;
    unsigned short byte_order;
    unsigned short header_size;
    unsigned version;
    unsigned file_size;
    unsigned short block_count;
    unsigned short reserved12;
#ifndef __cplusplus
    struct ArchiveBlockReference blocks[];
#endif
};

#ifdef __cplusplus
#endif

#ifdef __cplusplus
#endif

#ifdef __cplusplus
extern "C" {
#endif
extern void func_00136cdc(struct WordPair *out, int year, int month, int day,
                          int hour, int minute, int second, int millisecond);
extern unsigned func_0012d4d0(void *destination, unsigned char mode,
                              unsigned long long handle,
                              const unsigned short *source, unsigned count);
extern const struct ArchiveBlockHeader *func_001f481c(const struct SoundWaveFile *file);
extern const struct ArchiveBlockHeader *func_001f47b4(const struct SoundWaveFile *file);
extern struct WordPair *func_001861ec(struct WordPair *out, int year, int month, int day,
                              int hour, int minute, int second, int millisecond);
extern struct WordPair *func_00126554(struct WordPair *out,
                                         const struct PackageView *view,
                                         unsigned *transferred,
                                         void *destination, unsigned count,
                                         unsigned offset);
extern struct WordPair *func_00126988(struct WordPair *out,
                                         const struct PackageView *view,
                                         unsigned *transferred,
                                         void *destination, unsigned count,
                                         unsigned offset);
extern struct SoundWaveReader *func_001d3c78(struct SoundWaveReader *reader,
                                    const struct SoundWaveFile *file, int relocated);
extern struct WordPair *func_00194a34(struct WordPair *out, unsigned code);
#ifdef __cplusplus
}
#endif

#ifdef __cplusplus
extern "C" {
#endif
#ifdef __cplusplus
}
#endif

#ifdef __cplusplus
/* [INFERENCE] Native identities and roles; layouts follow matching consumers. */

extern "C" {
}
#endif

struct ResourceData {
    unsigned char flags[4];
    unsigned reserved04;
    unsigned range_start;
    unsigned range_end;
    unsigned parameters[8];
    struct WordPair first_reference;
    unsigned short kind;
    unsigned short reserved3a;
    struct WordPair second_reference;
    unsigned extended_start;
    unsigned extended_end;
};

#ifdef __cplusplus
extern "C" {
#endif
extern bool func_001f2894(const struct ResourceBlock *block, const struct ArchiveFile *file);
extern int func_001f28cc(const struct ResourceBlock *block, struct ResourceData *output);
#ifdef __cplusplus
}
#endif

#endif

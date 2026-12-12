#ifndef GAME_PACKED_RECORDS_H
#define GAME_PACKED_RECORDS_H

#include <stdbool.h>

struct PackedRecord {
    int text_offset;
    /* [INFERENCE] Reading lists use byte offsets from the table base. */
    unsigned katakana_offset;
    unsigned hiragana_offset;
    int value;
    unsigned short identifier;
    unsigned char reserved12;
    signed char flag;
};
struct PackedRecordSet {
    unsigned char reserved00[8];
    int state;
    struct PackedRecord *records;
    int count;
};
#ifdef __cplusplus
extern "C" {
#endif
extern struct PackedRecordSet *func_001dce40(void);
extern int func_0017731c(struct PackedRecordSet *state);
extern void func_001774e0(struct PackedRecordSet *state, int value);
extern int func_0017749c(struct PackedRecordSet *state, int character);
extern void func_001dcf4c(struct PackedRecordSet *list);
extern int func_001dcfc0(const struct PackedRecordSet *dictionary,
                         const unsigned short *text, unsigned short *results, int capacity);
extern bool func_001dcebc(const struct PackedRecordSet *state);
extern int func_00169878(struct PackedRecordSet *list, int value);
extern int func_00169874(struct PackedRecordSet *list, int value);
extern const unsigned short *func_001dcecc(struct PackedRecordSet *list, int value);
extern int func_001dcf0c(struct PackedRecordSet *list, int value);
#ifdef __cplusplus
}
#endif

#endif

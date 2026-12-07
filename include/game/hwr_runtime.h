#ifndef GAME_HWR_RUNTIME_H
#define GAME_HWR_RUNTIME_H
#include <stdbool.h>
#include <stdint.h>
#include "game/hwr_candidates.h"
#include "game/hwr_image.h"

struct HwrCharBucket;

struct RecognitionPattern {
    unsigned char min_pts;
    unsigned char max_pts;
};

struct RecognitionCandidate {
    unsigned short character;
    unsigned char reserved02, alternate_count;
    const struct RecognitionCandidate *next_in_bucket;
    const struct RecognitionPattern *pattern;
    const struct HwrCharBucket *owner;
    unsigned char reserved10[5];
    unsigned char strict_flag;
    unsigned char reserved16[2];
    unsigned char min_strokes;
    unsigned char max_strokes;
    unsigned char reserved1a;
    unsigned char direction_count;
#ifndef __cplusplus
    unsigned char directions[];
#endif
};

/* [INFERENCE] PUX HWR 2.0.1 character/radical tree node stored in bss_004e001c[].
 * Extends the earlier 16-byte HwrCharBucket view (head at +0x0c) with the
 * radical-decomposition fields read by func_0017d214 and func_00159e94. */
struct HwrCharBucket {
    unsigned short character;
    unsigned char reserved02;
    unsigned char split_flags;
    unsigned char min_strokes;
    unsigned char max_strokes;
    unsigned char reserved06[6];
    const struct RecognitionCandidate *head;
    const struct HwrCharBucket *left;
    const struct HwrCharBucket *right;
};

struct RecognitionEntry {
    const struct RecognitionCandidate *candidate;
    unsigned short score, first, second, flags;
};

struct RecognitionList {
    struct RecognitionEntry *entries;
    unsigned short capacity, count, worst_score, worst_index;
};

/* [INFERENCE] One candidate workspace rooted at bss_004de5cc and published by
 * func_0014db18; entry rows precede the per-stroke list descriptors. */
struct HwrCandidateStorage {
    struct RecognitionEntry entries[32][16];
    struct RecognitionList lists[32];
};

/* [INFERENCE] Packed direction/weight/active point descriptor stored in
 * bss_004e071c.point_data[0x40] by func_0017d8a8. */
struct HwrPackedPoint {
    unsigned char marker : 4;
    unsigned char weight : 3;
    unsigned char active : 1;
};

struct RecognitionState {
    struct HwrPackedPoint point_data[0x40];
    struct HwrPackedPoint *points;
    unsigned short point_count;
    unsigned short first_point;
    unsigned short last_point;
    unsigned short first_stroke, stroke_count;
    unsigned short starts[32], ends[32];
    unsigned char reservedce[2];
    struct RecognitionList *candidates;
};

struct HwrPoint {
    unsigned char x;
    unsigned char y;
};

/* [INFERENCE] Decoded stroke point buffer passed from func_0015d548 to
 * func_00156f74 and func_0015bb18. */
struct HwrStroke {
    unsigned short count;
    struct HwrPoint points[256];
};

/* [INFERENCE] 14-byte segment/tree node at HwrWorkspace+0x028a (320 nodes).
 * Previous HwrTreeNode started at +0x028c (end_pt) with the identical fields
 * prev (+0x28e), next (+0x290), weight (+0x292), marker (+0x294),
 * scaled_weight (+0x295), active (+0x296). */
struct HwrSegmentNode {
    unsigned short start_pt;
    unsigned short end_pt;
    unsigned short prev;
    unsigned short next;
    unsigned short weight;
    signed char marker;
    unsigned char scaled_weight;
    unsigned char active;
    unsigned char pad;
};

/* [INFERENCE] Unified PUX HWR 2.0.1 stroke workspace rooted at bss_004e07f0
 * and referenced through data_0024385c. Replaces the fragmented union views
 * (HwrDictionaryHeader / HwrTree / HwrStrokeLengths / HwrStrokeGeometry). */
struct HwrWorkspace {
    unsigned short stroke_count;
    unsigned short node_count;
    unsigned short field04;
    unsigned short field06;
    unsigned short field08;
    struct HwrPoint points[320];
    struct HwrSegmentNode nodes[320];
    unsigned char reserved140a[0x40];
    unsigned short stroke_first[32];
    unsigned short stroke_lengths[32];
    unsigned short field14ca[32];
    unsigned short field150a[32];
    unsigned char min_x[32], min_y[32], max_x[32], max_y[32];
    unsigned char reserved15ca[8];
    unsigned short total_len;
#ifndef __cplusplus
    unsigned short offsets[];
#endif
};

struct HwrCachedBounds { unsigned short max_y, max_x, min_y, min_x; };

struct HwrGridLut {
    unsigned short x_lo[32];
    unsigned short x_mid[128];
    unsigned short x_hi[32];
    unsigned short y_lo[32];
    unsigned short y_mid[128];
    unsigned short y_hi[32];
};

/* [INFERENCE] Unified contiguous PUX HWR scratch BSS block (0x004e1e04..0x004e3196).
 * Bounds cache (528 * 8 = 0x1080 B) and grid LUT (0x300 B) share the phase-reused
 * prefix at +0x0000; 32 twelve-byte secondary candidate records (+0x1080..+0x1200,
 * position halfword at +0x06 of each record), secondary list (+0x1200, formerly
 * bss_004e3004), and alignment scratch (+0x120c) follow contiguously. */
struct HwrScratchBuffer {
    union {
        struct HwrCachedBounds bounds_cache[528];
        struct HwrGridLut grid_lut;
    } scratch;
    struct W11IndexRecord secondary_records[32];
    struct W11CandidateList secondary_list;
    unsigned short align[195];
};

struct HwrTemplateMeta {
    unsigned int ch;
    unsigned int field04;
    unsigned short count;
    unsigned short field0a;
    unsigned char min_x;
    unsigned char min_y;
    unsigned char max_x;
    unsigned char max_y;
    unsigned int field10;
};

struct HwrFeatureWord {
    unsigned int marker : 4;
    unsigned int weight : 4;
    unsigned int pad8   : 7;
    unsigned int active : 1;
    unsigned int sx     : 3;
    unsigned int ex     : 3;
    unsigned int run    : 2;
    unsigned int sy     : 3;
    unsigned int ey     : 3;
    unsigned int pad30  : 2;
};

/* The reset/configuration/state-machine consumers use the same halfwords.
 * Current/previous are phase-dependent words, not separate shadow owners. */
struct HwrConfiguration {
    unsigned short state, current, previous;
    short width, height;
    unsigned short reserved0a;
    int area;
    unsigned short flags, mode_b, mode_a, limit_a, limit_b;
};
struct HwrCandidate {
    unsigned reserved00;
    unsigned short score, identifier;
    unsigned reserved08;
};
#ifdef __cplusplus
extern "C" {
#endif
/* [INFERENCE] Non-overlapping PUX HWR 2.0.1 .data globals (0x00243834..0x0024385f),
 * replacing the retired overlapping struct HwrContext aggregate. data_00243854 is
 * declared in game/hwr_image.h and defined alongside these slots in
 * src/hwr/hwr_collect_candidates.c. */
extern unsigned char data_00243834;
extern unsigned char data_00243835;
extern unsigned short data_00243836;
extern unsigned short data_00243838;
extern unsigned short data_0024383a;
extern unsigned short data_0024383c;
extern unsigned short data_0024383e;
extern unsigned short data_00243840;
extern unsigned short data_00243842;
extern unsigned short data_00243844;
extern unsigned short data_00243846;
extern unsigned short data_00243848;
extern unsigned short data_0024384a;
extern unsigned short data_0024384c;
extern unsigned short data_0024384e;
extern unsigned short data_00243850;
extern short data_00243852;
extern struct HwrDictTable *data_00243858;
extern struct HwrWorkspace *data_0024385c;
extern struct HwrCandidateStorage *data_00243830;
extern struct HwrCandidateStorage bss_004de5cc;
extern unsigned char *data_00243864;
extern const signed char *data_0024387c;
extern struct HwrWorkspace bss_004e07f0;
extern unsigned short *data_00243888;
extern unsigned char data_00243894[5];
extern unsigned char data_00243899[5];
extern unsigned short data_0024389e;
extern struct HwrCharBucket *bss_004e001c[];
extern struct HwrScratchBuffer bss_004e1e04;
extern struct RecognitionState bss_004e071c;
extern struct HwrConfiguration bss_004bfce0;
extern struct HwrPoint bss_004bfd0c[128];
extern struct HwrStroke bss_004b94e8;
extern unsigned short data_00243822;
extern const void *data_00243824;
extern const unsigned int *data_00243828;
extern const void *data_0024382c;
extern unsigned short data_002438a0;
extern const unsigned int *bss_004c110c[];
extern struct HwrPoint bss_004dff4c[];
extern unsigned short bss_004dffdc[];
extern int func_0014c4cc(unsigned flags, int mode_a, int mode_b,
                         int width, int height, unsigned limit_a, unsigned limit_b);
/* [INFERENCE] Caller func_0014c33c supplies r0=0; parameter unused by callee. */
extern unsigned func_0014dae0(unsigned unused);
extern int func_0014db64(void);
extern int func_00156f74(struct HwrStroke *stroke, int update_selection);
extern unsigned int func_001576d4(const struct HwrCharBucket *node,
                                  unsigned short first_a, unsigned short count_a,
                                  unsigned short first_b, unsigned short count_b);
extern void func_00157fe8(void);
extern unsigned short func_001580f4(const struct RecognitionCandidate *leaf_cand,
                                    unsigned short first_stroke,
                                    unsigned short stroke_count,
                                    unsigned short best);
extern void func_001582ac(unsigned short count, const struct HwrPoint *points);
extern void func_00158b64(unsigned short count, const struct HwrPoint *pts);
extern void func_00158f28(const unsigned short *hist, unsigned char *bounds);
extern int func_00159e94(struct HwrCandidate *output, int capacity);
extern int func_0015b07c(void);
extern void func_0015b950(unsigned short group_count, int option);
extern int func_0015bb18(struct HwrStroke *stroke);
extern void func_0015c5a4(struct RecognitionList *candidates);
extern int func_0015c5b4(unsigned short stroke_a, unsigned short stroke_b);
extern void func_0015c734(unsigned int unused_mode, unsigned short mode);
extern void func_0015c9a4(void);
extern short func_0015d1b8(struct HwrTemplateMeta *meta, struct HwrFeatureWord *out);
extern void func_0017ade4(void);
extern void func_0017af20(unsigned short start);
extern signed char func_0017affc(short x1, short y1, short x2, short y2,
                                unsigned short *out_weight);
extern void func_0017b260(struct RecognitionList *list,
                          const struct RecognitionCandidate *candidate,
                          unsigned short score, unsigned short first,
                          unsigned short second, unsigned short flags,
                          unsigned short mode);
extern void func_0017b4ac(struct RecognitionList *candidates, short first, short last);
extern unsigned int func_0017b5b4(const struct RecognitionPattern *pattern,
                                  unsigned short first_stroke,
                                  unsigned short stroke_count,
                                  unsigned int a, unsigned int b);
extern unsigned int func_0017cc9c(unsigned short *buf, const unsigned char *dirs,
                                  unsigned int dir_count, unsigned int limit);
extern unsigned short func_0017d214(const struct HwrCharBucket *node,
                                    unsigned short first_stroke,
                                    unsigned short stroke_count);
extern int func_0017d67c(uint16_t first, uint16_t count, uint16_t *min_x,
                         uint16_t *min_y, uint16_t *max_x, uint16_t *max_y);
extern void func_0017d8a8(unsigned short index);
#ifdef __cplusplus
}
#endif
#endif

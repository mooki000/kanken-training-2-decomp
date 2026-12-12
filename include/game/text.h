#ifndef GAME_TEXT_H
#define GAME_TEXT_H

/* UTF-16 text helpers and canonical MenuItem record (0x238 bytes). */

/* Fixed 0x84-byte counted UTF-16 pointer table; MenuItem embeds four of these
 * consecutively as tables[0..3] at +0x28, +0xac, +0x130, and +0x1b4
 * (zero-initialized in a 4-iteration stride-0x84 loop by func_001eb6bc). */
struct TextEntryList {
    signed char count;
    unsigned char reserved01[3];
    const unsigned short *entries[32];
};

struct MenuItem {
#ifdef __cplusplus
    /* [INFERENCE] Polymorphic vtable pointer at +0x00 (vtable 0x002238bc in
     * func_001eb6bc); C++ func_0015f5e4 invokes the deleting-destructor slot at
     * vtable +0x04 via `delete page->objects[i]`. Every field from +0x04..+0x237
     * is identical in C and C++ (sizeof == 0x238 in both languages). */
    virtual ~MenuItem();
#else
    const void *vtable;
#endif
    unsigned reserved04[2];                 /* +0x04..+0x0b */
    unsigned identifier;                    /* +0x0c */
    unsigned char reserved10;               /* +0x10 */
    signed char kind;                       /* +0x11 */
    unsigned char reserved12[6];            /* +0x12..+0x17 */
    const unsigned short *hint_text;        /* +0x18 */
    const unsigned short *hint_detail_text; /* +0x1c [INFERENCE] second hint line (func_001690a8) */
    int action_first;                       /* +0x20 */
    int action_second;                      /* +0x24 */
    struct TextEntryList tables[4];         /* +0x28..+0x237 (0: primary, 1: names, 2: alternate, 3: link) */
};

#ifdef __cplusplus
extern "C" {
#endif

extern int func_0017adc4(const unsigned short *text);   /* length in code units */
/* Search compares the full incoming word against zero-extended code units. */
extern const unsigned short *func_0015dd5c(const unsigned short *text, unsigned character);
extern int func_0016e5cc(const unsigned short *left, const unsigned short *right, int count);
extern const unsigned short *func_00179090(const struct MenuItem *item);
extern const unsigned short *func_001791e0(const struct MenuItem *item, int index);
extern unsigned short *func_00178f28(unsigned short *destination, unsigned byte_limit,
                                    const unsigned short *source);
extern unsigned short *func_00177bf4(unsigned short *destination, unsigned destination_bytes,
                                     const unsigned short *source, unsigned max_chars);
extern const unsigned short *func_00178f5c(const struct MenuItem *item, int index);
/* [INFERENCE] Candidate-only item accessor identities remain unrecovered. */
int r41279_item_identifier(const struct MenuItem *item);
int r41279_item_category(const struct MenuItem *item);
/* [INFERENCE] Same kind of candidate-only accessor: the signed kind byte at
 * +0x11, called twice by func_0017a49c (src/models/func_0017a49c/item_kind.c). */
int menu_item_kind(const struct MenuItem *item);
/* [INFERENCE] Wide-copy identity remains address-named, not authenticated wcsncpy. */
extern unsigned short *func_0018651c(unsigned short *destination,
                                   const unsigned short *source, unsigned count);
extern unsigned func_001949e4(unsigned short *destination, int *destination_count,
                             const char *source, int *source_count);
extern unsigned func_0012e930(unsigned short *destination, int *destination_count,
                             const char *source, int *source_count, unsigned newline);
extern unsigned func_00193168(unsigned short *destination, unsigned capacity,
                             const char *source);

#ifdef __cplusplus
}
#endif

#endif

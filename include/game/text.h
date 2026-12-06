#ifndef GAME_TEXT_H
#define GAME_TEXT_H

/* UTF-16 text helpers. */

/* Fixed prefix; the counted UTF-16 pointer vector follows at 0x2c. */
struct TextTable {
    unsigned reserved00[3];
    unsigned identifier;                    /* +0x0c */
    unsigned char reserved10;
    signed char kind;
    unsigned char reserved12[6];
    int hint_id;                            /* +0x18 */
    unsigned reserved1c;
    int action_first;
    int action_second;
    signed char count;
    unsigned char reserved29[3];
};

/* [INFERENCE] Names record with its counted table at the observed +0x84 member. */
struct W8TextTable {
    unsigned char reserved00[0x84];
    struct TextTable names;
};

struct MenuItem {
#ifdef __cplusplus
    /* [INFERENCE] Only the vtable pointer at object +0x00 and deleting-
     * destructor slot at vtable +0x04 are invoked from C++ (func_0015f5e4);
     * the remaining 0x234 bytes match the C TextTable/MenuItem layout
     * identically (sizeof == 0x238 in both C and C++). */
    virtual ~MenuItem();
    unsigned reserved04[2];
    unsigned identifier;                    /* +0x0c */
    unsigned char reserved10;
    signed char kind;
    unsigned char reserved12[6];
    int hint_id;                            /* +0x18 */
    unsigned reserved1c;
    int action_first;
    int action_second;
    signed char count;
    unsigned char reserved29[3];
#else
    struct TextTable text;
#endif
    unsigned char reserved2c[0xdc];
    struct TextTable alternate_text;
    unsigned char reserved134[0x80];
    signed char link_count;
    unsigned char reserved1b5[3];
    const unsigned short *link;
    unsigned char reserved1bc[0x7c];        /* allocation extent: 0x238 */
};

static __inline const unsigned short *const *text_table_entries(const struct TextTable *table)
{
    return (const unsigned short *const *)(table + 1);
}

#ifdef __cplusplus
extern "C" {
#endif

extern int func_0017adc4(const unsigned short *text);   /* length in code units */
/* Search compares the full incoming word against zero-extended code units. */
extern const unsigned short *func_0015dd5c(const unsigned short *text, unsigned character);
extern int func_0016e5cc(const unsigned short *left, const unsigned short *right, int count);
extern const unsigned short *func_00179090(const struct MenuItem *item);
extern const unsigned short *func_001791e0(const struct TextTable *table, int index);
extern unsigned short *func_00178f28(unsigned short *destination, unsigned byte_limit,
                                    const unsigned short *source);
extern const unsigned short *func_00178f5c(const struct W8TextTable *table, int index);
/* [INFERENCE] Candidate-only item accessor identities remain unrecovered. */
int r41279_item_identifier(const struct MenuItem *item);
int r41279_item_category(const struct MenuItem *item);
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

#ifndef GAME_ITEM_PAGES_H
#define GAME_ITEM_PAGES_H

/* Paged item lists. Child layout is shared with the typed glyph initializer. */
#include "game/text.h"
struct RecordSet;
struct ItemPage;

/* Explicit callable dispatch table for ItemPage at data_00223508
 * (docs/rulings/2026-10-25-explicit-dispatch-tables.md).
 * The address point has a null/VFE cell followed by func_0015f890.
 * [INFERENCE] Its 8-byte extent ends at the adjacent table's 8-byte ABI header
 * (data_00223518 - 8). Native C++ virtual ~ItemPage() cannot reproduce the
 * 44-byte func_0015f890 under ARMCC 5.04 because no second virtual function
 * exists in the 8-byte table to serve as an undefined key function: defining
 * ~ItemPage() unconditionally emits forbidden _ZTV/_ZTI/_ZTS definitions and
 * splits into a 36-byte D0 + 32-byte D1 pair instead of the 44-byte target. */
struct ItemPageVTable {
    unsigned null_entry;
    void (*destroy)(struct ItemPage *page);
};

struct ItemPage {
    const struct ItemPageVTable *vtable;
    short group;
    signed char kind;
    signed char configured;
    signed char cached_kind;                /* 0x08; getter compares signed kinds */
    unsigned char reserved09[3];
    int count;                              /* 0x0c */
    struct MenuItem **objects;
    signed char limit;
    unsigned char reserved15[3];
    unsigned short **values;                /* 0x18; eight code units per row */
    signed char *flags;                     /* 0x1c (signed: func_0015f834 reads it with ldrsb) */
};

struct ItemPageSet {
    unsigned char kind;
    signed char variant;
    signed char group;
    unsigned char reserved03;
    int index;
    short metric8;
    short metrica;
    int identifier;
    int count;                          /* 0x10 */
    struct ItemPage **pages;                /* 0x14 */
    /* [INFERENCE] The original configuration call follows this same +0x18
     * content binding; this is a partial receiver view, not a complete class. */
    struct RecordSet *content;
};

#ifdef __cplusplus
extern "C" {
#endif
extern struct ItemPageSet *data_0023ecf4;
extern int func_0015f6ec(const struct ItemPage *page);
extern struct ItemPage *func_0017a4e8(struct ItemPageSet *set, int index);
extern void func_001719f4(struct ItemPageSet *set, unsigned char kind, int format,
                        int category, int index, int enabled);
extern void func_0015f724(struct ItemPage *page, int index, int column, int value);
extern void func_0015f840(struct ItemPage *page, int index, unsigned char flags);
extern int func_0015f6d0(const struct ItemPage *page, int row, int column);
extern int func_0015f834(const struct ItemPage *page, int index);
extern void func_00172f50(struct ItemPageSet *list);
extern void func_001e5dac(struct ItemPageSet *set, int index);
/* [INFERENCE] Source-defined signed getter removed by R1; original identity
 * and historical call graph are not recovered. It earns no separate credit. */
extern signed char item_page_kind(const struct ItemPage *page);
extern int func_00173078(const struct ItemPageSet *set, int kind);
extern unsigned func_001730ec(struct ItemPageSet *set, int category);
extern int func_001743d8(const struct ItemPageSet *list);
extern const struct ItemPageVTable data_00223508;
extern void func_0015f5e4(struct ItemPage *page);
extern void func_0015f890(struct ItemPage *page);
/* [INFERENCE] Armlink-inlined empty base-destruction identity remains unknown. */
extern struct ItemPage *completeTextResourceDestruction(struct ItemPage *page);
/* [INFERENCE] Candidate-only 8-byte page/item accessors inlined and removed by armlink. */
extern int tier4_page_count(const struct ItemPage *page);
extern const unsigned short *tier4_item_hint_id(const struct MenuItem *item);
extern const unsigned short *tier4_item_hint_detail_text(const struct MenuItem *item);
extern int tier4_item_name_count(const struct MenuItem *item);
extern void tier4_pageset_set_content(struct ItemPageSet *set, struct RecordSet *content);
#ifdef __cplusplus
}
#endif

#endif

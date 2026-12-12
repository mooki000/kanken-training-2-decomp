#ifndef GAME_CHARACTER_PANEL_H
#define GAME_CHARACTER_PANEL_H

#include "game/screen.h"

/* 27-slot character/handwriting panel (+0x78 primary flag, +0x7c character_count). */
struct CharacterPanel {
    struct WidgetController controller;
    struct WidgetSlot *slots[27];           /* 0x0c..0x77 */
    unsigned char primary;                  /* 0x78 */
    unsigned char reserved79[3];
    int character_count;                    /* 0x7c */
    int minimum;                            /* 0x80 */
    struct InputSnapshot *inputs[2];        /* 0x84: allocated by the constructor */
    unsigned char input_enabled;            /* 0x8c: byte stores by the input-enable setters */
    unsigned char reserved8d[3];
    int selected;                           /* 0x90 */
    unsigned char flag94;                   /* 0x94: byte stores in func_001dfe88 */
    unsigned char reserved95[3];
    int answer_id;                          /* 0x98 */
#ifdef __cplusplus
    CharacterPanel();
    /* [INFERENCE] 0x001b63ec: registered for the function-local static of func_001b50bc. */
    ~CharacterPanel();
#endif
};

#ifdef __cplusplus
extern "C" {
#endif
extern void func_00179724(struct CharacterPanel *panel, int primary, int secondary);
extern void func_001b5cc0(struct CharacterPanel *panel, int slot, int row);
extern void func_0016e798(struct CharacterPanel *panel, int value);
/* [INFERENCE] Possible erased minimum setter; no historical helper identity is proved. */
void set_character_panel_minimum(struct CharacterPanel *panel, int minimum);
extern void func_001b5a34(struct CharacterPanel *panel, int mode);
extern void func_001794e8(struct CharacterPanel *panel, int index);
extern void func_0017939c(struct CharacterPanel *panel, int enabled);
extern void func_00168f40(struct CharacterPanel *panel, const unsigned short *text);
extern void func_001b5114(struct CharacterPanel *panel);
/* [INFERENCE] Candidate-only 8-byte CharacterPanel setter inlined and removed by armlink. */
extern void tier4_panel_set_answer_id(struct CharacterPanel *panel, int id);
extern void func_00179e5c(struct CharacterPanel *panel, int mode, int flag);
#ifdef __cplusplus
}
#endif

#endif

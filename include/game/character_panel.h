#ifndef GAME_CHARACTER_PANEL_H
#define GAME_CHARACTER_PANEL_H

#include "game/screen.h"

/* Generic slot operations consume the WidgetController prefix, not the
 * different extent of a menu Screen. The selection fields fix 28 slot positions. */
struct CharacterPanel {
    struct WidgetController controller;
    struct WidgetSlot *slots[28];
    int character_count;                    /* 0x7c */
    int minimum;                            /* 0x80 */
    unsigned char reserved84[0x0c];
    int selected;                           /* 0x90 */
    unsigned reserved94;
    int answer_id;                          /* 0x98 */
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
extern void func_00168f40(struct CharacterPanel *panel, int value);
/* [INFERENCE] Candidate-only 8-byte CharacterPanel setter inlined and removed by armlink. */
extern void tier4_panel_set_answer_id(struct CharacterPanel *panel, int id);
#ifdef __cplusplus
}
#endif

#endif

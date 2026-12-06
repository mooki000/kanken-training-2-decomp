#ifndef GAME_CATEGORY_PROGRESS_H
#define GAME_CATEGORY_PROGRESS_H

#include "game/selection.h"
#include "game/screen.h"
#include "game/animation.h"
#include "game/glyph_style.h"
#include "game/deferred_callback.h"
#include "game/screen_operations.h"
#include "game/scene_classes.h"

struct L044TrainingFrame {
    struct WidgetSlot *slots[17];
};


#ifdef __cplusplus
extern "C" {
#endif
extern void func_00166ae8(struct RecordScene *screen, int state, int transition);
extern void func_001667e8(struct L044TrainingFrame *frame, int active, int count);
extern int func_00166778(int category);
extern void func_001c144c(struct L044TrainingFrame *frame);
extern void func_001c1590(struct L044TrainingFrame *frame);
extern void func_0016bf90(struct L044TrainingFrame *frame, int index, int kind);
extern void func_00170298(struct Screen *panel);
extern void func_001aef6c(struct Screen *panel, int level);
extern void func_001af00c(struct Screen *panel, int level, int value, int capacity);
extern void func_001af154(struct Screen *panel, int value, int capacity);
extern void func_001ae2e4(struct W19SelectionPanel *panel);
extern void func_00174078(struct W19SelectionPanel *panel);
extern void func_001ec1b8(struct RecordScene *screen, int reset);
extern int func_00172994(int channel);
extern int func_0017abf8(int channel, int sound);
extern void func_001c1190(struct L044TrainingFrame *frame, int enabled, int category);
extern void func_001db9b0(unsigned int course, int *grade, int *stage, int *progress);
extern int func_001dbd60(unsigned int index);
extern int func_001dbd7c(void);
extern void func_001dbf40(unsigned *value, unsigned *minutes, unsigned *seconds, unsigned *milliseconds);
extern void func_001ed2cc(struct RecordScene *screen);
extern void func_001ed05c(struct RecordScene *screen);
void initialize_selector(struct W6Selector *selector);
void initialize_handle_panel(struct W6HandlePanel10 *panel);
void initialize_category_panel(void *panel);
#ifdef __cplusplus
}
#endif

#endif

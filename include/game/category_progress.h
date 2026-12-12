#ifndef GAME_CATEGORY_PROGRESS_H
#define GAME_CATEGORY_PROGRESS_H

#include <stdint.h>
#include "game/selection.h"
#include "game/screen.h"
#include "game/widget_slots.h"
#include "game/animation.h"
#include "game/glyph_style.h"
#include "game/deferred_callback.h"
#include "game/screen_operations.h"
#include "game/scene_classes.h"

struct L044TrainingFrame {
    /* Five graph controls, twelve bars, then ten history icons. */
    struct AssetSlot *slots[27];
#ifdef __cplusplus
    inline L044TrainingFrame();         /* [INFERENCE] inlined into the singleton getter func_001c10f4 */
    ~L044TrainingFrame();
#endif
};


#ifdef __cplusplus
extern "C" {
#endif
extern void func_00166ae8(struct RecordScene *screen, int state, int transition);
extern int func_00166778(int category);
extern struct L044TrainingFrame *func_001c10f4(void);
extern void func_001c1578(struct L044TrainingFrame *frame);
extern void func_001c144c(struct L044TrainingFrame *frame);
extern void func_001c1590(struct L044TrainingFrame *frame);
extern void func_0016bf90(struct L044TrainingFrame *frame, int index, int kind);
extern void func_00170298(struct ProgressPanel *panel);
extern void func_001702fc(struct ProgressPanel *panel, int index, int table_index);
extern void func_001aef6c(struct ProgressPanel *panel, int level);
extern void func_001af00c(struct ProgressPanel *panel, int level, int value, int capacity);
extern void func_001af154(struct ProgressPanel *panel, int value, int capacity);
extern void func_001665a4(struct ProgressPanel *panel, int mode);
extern int func_00166408(struct ProgressPanel *panel);
extern void func_001db9f4(void);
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
void initialize_category_panel(struct R41169OptionalPanel *panel);
extern int func_0017fe60(int slot, uintptr_t resource, int index, int format, int options);
extern int func_0017fe98(int slot, const void *data, int format, int options);
extern int func_001dd364(int category, int item);
extern int func_001dd388(int category);
extern int func_001dc4a4(int group);
extern void func_001c134c(struct L044TrainingFrame *frame, const int *values,
                          int count, float height);
extern int func_001ed464(struct RecordScene *screen);
#ifdef __cplusplus
}
#endif

#endif

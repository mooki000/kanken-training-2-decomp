#ifndef GAME_DRAWING_SCREEN_H
#define GAME_DRAWING_SCREEN_H

#include "game/animation.h"
#include "game/character_panel.h"
#include "game/deferred_callback.h"
#include "game/selection.h"
#include "game/screen_operations.h"
#include "game/scene_classes.h"

#ifdef __cplusplus
extern "C" {
#endif
void func_001bd68c(struct IdiomDictionaryScene *screen);
void func_001bbdd4(struct IdiomDictionaryScene *screen);
void func_001bc2a0(struct IdiomDictionaryScene *screen);
void func_001bbfc4(struct IdiomDictionaryScene *screen);
void func_0016dae8(struct IdiomDictionaryScene *screen, int mode, int reset);
void func_0016c60c(struct IdiomDictionaryScene *screen, int mode);
void func_001bbc50(struct IdiomDictionaryScene *screen);
/* [INFERENCE] One-character UTF-16 string (U+3000 IDEOGRAPHIC SPACE, then the
 * terminator) shown in unused idiom rows. */
extern const unsigned short data_001bc29c[];
void func_0016c9f0(struct IdiomDictionaryScene *screen);
void func_0016cb00(struct IdiomDictionaryScene *screen);
/* [INFERENCE] Candidate-only drawing-state accessor; historical identity unknown. */
int r41262_drawing_state(const struct W10DrawingInput *input);
#ifdef __cplusplus
}
#endif

#endif

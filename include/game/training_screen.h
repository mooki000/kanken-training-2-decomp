#ifndef GAME_TRAINING_SCREEN_H
#define GAME_TRAINING_SCREEN_H

#include "game/animation.h"
#include "game/input.h"
#include "game/selection.h"
#include "game/notification.h"
#include "game/deferred_callback.h"
#include "game/item_pages.h"
#include "game/messages.h"
#include "game/character_panel.h"
#include "game/screen_operations.h"
#include "game/transition_controller.h"
#include "game/scene_classes.h"
#include "game/drawing_screen.h"
#include "game/selection_collections.h"

struct L041PromptTable;
struct R41169OptionalPanel;

#ifdef __cplusplus
extern "C" {
#endif
void func_001b8908(struct KanjiDictionaryScene *screen);
void func_001b8424(struct KanjiDictionaryScene *screen);
void func_001b8238(struct KanjiDictionaryScene *screen);
void func_001b9f18(struct KanjiDictionaryScene *screen);
void func_0016d6dc(struct KanjiDictionaryScene *screen, int mode);
void func_001b7ff4(struct KanjiDictionaryScene *screen);
/* [INFERENCE] Uncredited page refresh shared by initial search and paging. */
void func_0016df0c(struct KanjiDictionaryScene *screen);
/* [INFERENCE] Empty-cell text, external to both search and grid code. */
extern const unsigned short data_001b8234[];
void func_0016d600(struct KanjiDictionaryScene *screen, int mode, int enabled);
int func_00172994(int channel);
int func_0017abf8(int channel, int sound);
void func_0017433c(int channel, int duration);
void func_0016fca0(int enabled);

extern void func_001dc170(int value);
extern void func_001dc230(int value);
extern struct TransformEntry *func_00174454(int group, int index);
extern void func_001dbc84(void);
extern void func_001e3050(struct QuestionHandwritingScene *screen);
extern int func_00173620(void);
extern void func_00176c6c(struct MessageLayout *layout);
extern void func_00176ae8(struct TopBgPanel *screen, int first, int second);
extern void func_0017673c(struct AnimationState *state);
extern void func_00175dcc(struct CharacterPanel *panel);
extern void func_001b4aa0(struct SoundResourceCache *panel);
extern int func_001b4920(struct SoundResourceCache *panel);
extern void func_00177c58(struct QuestionHandwritingScene *screen, int selection);
extern void func_00168a4c(struct QuestionHandwritingScene *state, int visible, int update);
extern void func_00168dbc(void);
extern void func_001686dc(struct QuestionHandwritingScene *scene, int reset);
extern int func_001689c8(struct QuestionHandwritingScene *state);
extern void func_00168dd0(struct QuestionHandwritingScene *screen, int enabled);
extern void func_00169018(struct QuestionHandwritingScene *screen, int enabled);
extern void func_001690a8(struct QuestionHandwritingScene *screen, int enabled);
extern void func_001692f8(struct QuestionHandwritingScene *screen, int enabled);
/* [INFERENCE] List refresh shared by func_001690a8 and func_001dfe88. */
extern void func_001696b8(struct QuestionHandwritingScene *scene);
extern int func_001b5214(const struct CharacterPanel *panel, const struct MenuItem *item);
extern int func_001b5c88(const struct CharacterPanel *panel);
extern void func_001dd6c8(struct QuestionHandwritingScene *screen);
extern void func_001dd884(struct QuestionHandwritingScene *screen);
extern void func_001ddde4(struct QuestionHandwritingScene *screen, int result);
extern void func_001ddfb4(struct QuestionHandwritingScene *scene, int show_answer);
extern void func_001de2c0(struct QuestionHandwritingScene *screen);
extern void func_001de4f8(struct QuestionHandwritingScene *screen);
extern void func_001de638(struct QuestionHandwritingScene *screen);
extern void func_001decc0(struct QuestionHandwritingScene *screen);
extern void func_001df028(struct QuestionHandwritingScene *state);
extern void func_001df9d0(struct QuestionHandwritingScene *screen);
extern void func_001dfcb0(struct QuestionHandwritingScene *screen);
extern void func_001dfe88(struct QuestionHandwritingScene *screen);
extern void func_001e30a0(struct QuestionHandwritingScene *screen);
extern void func_0016f174(struct AnimationState *state, int enabled);
extern float func_001775a4(struct AnimationState *state);
extern void func_001793e4(struct CharacterPanel *panel, int enabled);
/* [INFERENCE] Erased accessor/lifecycle identities are not recovered. */
int TU924_page_count(const struct ItemPageSet *set);
void TU924_reset_prompts(struct L041PromptTable *table);
void TU924_reset_optional(struct R41169OptionalPanel *panel);
void L034_set_input_enabled(struct CharacterPanel *panel, int enabled);
int L034_get_selected(struct CharacterPanel *panel);
/* [INFERENCE] Armlink-inlined byte setter; historical identity unknown. */
void QHS_set_flag94(struct CharacterPanel *panel, int enabled);
int scene_drawing_state(const struct W10DrawingInput *drawing);
#ifdef __cplusplus
}
#endif

#endif

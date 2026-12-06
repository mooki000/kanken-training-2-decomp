#ifndef GAME_SCENE_DISPATCH_H
#define GAME_SCENE_DISPATCH_H

#include "game/scene_classes.h"

#ifdef __cplusplus
/* [INFERENCE] All 21 contiguous static scene singletons constructed by
 * func_00203810 (SceneSingletons_StaticInit) and dispatched virtually via
 * CallbackTarget::onEnter() / CallbackTarget::onExit(). */
extern "C" {
extern TitleSplashScene         bss_0028d9a4; /* Scene 00 */
extern TitleScreenScene         bss_0028da50; /* Scene 01 */
extern UserSelectScene          bss_0028db2c; /* Scene 02 */
extern UserSetupScene           bss_0028dd7c; /* Scene 03 */
extern MainMenuScene            bss_0028dfa4; /* Scene 04 */
extern DevStub05Scene           bss_0028e1e0; /* Scene 05 */
extern CreditsScene             bss_0028e27c; /* Scene 06 */
extern ExamScene                bss_0028e318; /* Scene 07 */
extern MyKankenScene            bss_0028e404; /* Scene 08 */
extern TrainingScene            bss_0028e790; /* Scene 09 */
extern AbilityIntroScene        bss_0028e848; /* Scene 10 */
extern QuestionHandwritingScene bss_0028e900; /* Scene 11 */
extern QuestionChoiceScene      bss_0028ecf4; /* Scene 12 */
extern RecordScene              bss_0028f080; /* Scene 13 */
extern NameEditScene            bss_0028f200; /* Scene 14 */
extern KanjiDictionaryScene     bss_0028f3d8; /* Scene 15 */
extern IdiomDictionaryScene     bss_0028f850; /* Scene 16 */
extern AbilityDetourScene       bss_0028fd24; /* Scene 17 */
extern DevStub18Scene           bss_0028fdd4; /* Scene 18 */
extern DevStub19Scene           bss_0028fe70; /* Scene 19 */
extern DevStub20Scene           bss_0028ff10; /* Scene 20 */
}
#endif

#endif

#ifndef GAME_SCENE_ENTER_DECLS_H
#define GAME_SCENE_ENTER_DECLS_H

#include <stddef.h>
#include "game/command_state.h"
#include "game/deferred_callback.h"
#include "game/display_groups.h"
#include "game/playback_screen.h"
#include "game/scene_classes.h"
#include "game/scene_lifecycle.h"
#include "game/screen.h"
#include "game/selection.h"
#include "game/selection_collections.h"
#include "game/transition_controller.h"
#include "game/w11_control.h"

#ifdef __cplusplus
extern "C" {
#endif

extern void func_001721e4(struct R41169OptionalPanel *target, struct ParameterValue *const *values);
extern void func_00174f20(struct W11jVisualOwner *target, struct ParameterRecord *const *values);
extern void func_00171e44(struct SelectionSet2 *target);
extern void func_0017539c(struct AnimationState *state);

/* UserSelectScene & UserSetupScene setup/loader helpers */
extern struct UserSelectTopSlots *func_001c3124(void);
extern struct UserSelectBottomSlots *func_001c357c(void);
extern struct TransformTarget **func_001c3a0c(void);
extern void func_00174658(struct W11jItemController *panel, struct W11HandleB *const *values);
extern void func_00172034(struct PairCollection *ctrl, struct W11HandleA *const *values);
extern void func_001c38ac(struct AssetSlot **slots);
extern void func_001c4340(struct AssetSlot **slots);
/* [INFERENCE] UserSetupScene::onEnter loader pair for slots19 (+0x210) and slots18 (+0x214):
 * the getters return the owners that onEnter stores and whose handles it passes to the
 * two request helpers; each helper only requests a fixed name table (bss_002910b4 /
 * bss_0029101c) through func_0017a7e4 and leaves its table argument unused. */
extern struct UserSetupTopSlots *func_001c37b8(void);
extern struct UserSetupBottomSlots *func_001c424c(void);
extern void func_001c395c(struct AssetSlot **slots);
extern void func_001c43f0(struct AssetSlot **slots);
extern struct ResourceEvent *func_0017060c(
    const wchar_t *text, unsigned short *buffer,
    unsigned char r, unsigned char g, unsigned char b, unsigned char a,
    int align_h, int align_v, int layer, int flag1, int flag2,
    float font_w, float font_h, float box_w, float box_h,
    float x, float y, float z);
extern void func_00170088(struct DisplayObject *object, unsigned char red,
                          unsigned char green, unsigned char blue, unsigned char alpha);
extern void func_00170030(struct DisplayObject *object, unsigned char red,
                          unsigned char green, unsigned char blue, unsigned char alpha);
extern const struct MotionKey data_00218b64[4];

#ifdef __cplusplus
extern const MemberCallback data_00218650;
extern const MemberCallback data_002188a0;
extern const MemberCallback data_00218948;
extern const MemberCallback data_00218adc;
extern const MemberCallback data_00218ae4;
}
#endif

#endif

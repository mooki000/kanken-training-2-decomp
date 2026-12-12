#ifndef GAME_RESOURCE_RUNTIME_H
#define GAME_RESOURCE_RUNTIME_H
#include <stddef.h>

#include "game/deferred_callback.h"
#include "game/runtime.h"
#include "game/screen.h"
#include "game/selection.h"
#include "game/selection_collections.h"
#include "game/w11_control.h"
#include "game/transition_controller.h"
#include "game/packed_records.h"
#include "game/messages.h"

struct ResourceNode;
struct ResourceEventPool {
    unsigned reserved00[3];
    struct ResourceEvent *events;
    struct ResourceNode *first;
    struct ResourceNode *second;
    struct ResourceNode *third;
    int count;
    int active_count;
};
struct ResourceControlState {
    unsigned ready;
    unsigned state04;
    unsigned state08;
    unsigned char state0c;
    unsigned char reserved0d[3];
    int value;
};

struct TransformTarget;

/* [INFERENCE] onFinish indexes the first deferred vector with a 0x4c
 * stride. The flush consumes only fields selected by the dirty mask. */
struct DisplayResource4c {
    struct ResourceEvent *object;
    struct Vector3 position;                     /* +0x04 */
    struct Vector3 rotation;                     /* +0x10 */
    struct UpdateVec2 scale;                     /* +0x1c */
    unsigned char reserved24[4];
    int screen;                                  /* +0x28 */
    unsigned dirty;                              /* +0x2c */
    unsigned char reserved30[4];
    unsigned char color[4];                      /* +0x34 */
    float frame;                                 /* +0x38 */
    int animation;                               /* +0x3c */
    unsigned char reserved40[0x0c];
};
#ifdef __cplusplus
typedef char assert_display_resource4c_size[sizeof(struct DisplayResource4c) == 0x4c ? 1 : -1];
#endif
struct DisplayResource50 {
    struct ResourceEvent *object;
    unsigned char reserved04[0x2c];
    void *allocation;
    unsigned char reserved34[0x1c];
};
struct PendingDisplayUpdate;

struct RecordSet;
struct W11jItemController;
struct W11jVisualOwner;
struct W6ListController;
struct W8DisplaySet;
struct TopBgPanel;
struct Screen;
struct ProgressPanel;
struct W6Selector;
struct W6HandlePanel10;
struct ScalarCollection;
struct R41169OptionalPanel;
struct AnimationState;
struct SelectionSet2;
struct MessageLayout;
struct CharacterPanel;
struct SoundResourceCache;
struct ChoiceCollection;
struct W19SelectionPanel;
struct PairCollection;
struct L041PromptTable;

/* [INFERENCE] Common 0x90-byte abstract scene base class (vtable 0x002238cc,
 * ctor 0x00174484, dtor 0x00174480, cleanup 0x00176e24, onFinish 0x001eb7a4).
 * Inherited by all 21 static scene singletons (bss_0028d9a4..bss_0028ff10).
 * All 22 component slots (+0x38..+0x8c) and all 3 display vectors (+0x08..+0x10)
 * carry one unified type across construction, per-frame update, teardown, and
 * concrete scenes. Slot +0x70 (progress, 4 handles) is narrowed to struct ProgressPanel *;
 * slot +0x60 (navigation, 29 handles) retains the over-broad [INFERENCE] struct Screen * view. */
#ifdef __cplusplus
struct ScreenResourceManager : CallbackTarget {
    virtual void slot07();          /* uncompiled key fn -> zero _ZTV/_ZTI/_ZTS emitted */
    ScreenResourceManager(int first_count, int second_count, int third_count);
    virtual ~ScreenResourceManager(); /* slot[0] D1/D2 (0x00174480), slot[1] D0 (VFE-null) */
    virtual void onFinish();        /* slot[8] (0x001eb7a4) */
#else
struct ScreenResourceManager {
    const void *vtable;
#endif
    unsigned reserved04;                           /* +0x04 */
    struct DisplayResource4c *first;               /* +0x08 */
    struct DisplayResource50 *second;              /* +0x0c */
    struct PendingDisplayUpdate *third;            /* +0x10 */
    struct W10DrawingInput *controller;            /* +0x14 */
    int state18;                                   /* +0x18 */
    int state1c;                                   /* +0x1c */
    int first_count;                               /* +0x20 */
    int second_count;                              /* +0x24 */
    int third_count;                               /* +0x28 */
    unsigned state2c;                              /* +0x2c */
    unsigned char flag30;                          /* +0x30 */
    unsigned char reserved31[3];                   /* +0x31 */
    int index;                                     /* +0x34 */
    struct PackedRecordSet *secondary;             /* +0x38 (func_001dce40) */
    struct W11TextResource *primary;               /* +0x3c (func_001dca5c) */
    struct RecordSet *records;                     /* +0x40 (func_001e3380, component00) */
    struct W11jItemController *items;              /* +0x44 (func_001b3344, component01) */
    struct W11jVisualOwner *numbers;               /* +0x48 (func_001ea020, component02) */
    struct W6ListController *controls;             /* +0x4c (func_001e8a38, component03) */
    struct W8DisplaySet *display;                  /* +0x50 (func_001eade0, component04) */
    struct TopBgPanel *buttons;                    /* +0x54 (func_0015eae0, component05) */
    struct W6Selector *selector;                   /* +0x58 (func_001af370, component06) */
    struct W6HandlePanel10 *handle_panel;          /* +0x5c (func_001acf28, component07) */
    struct Screen *navigation;                     /* +0x60 (func_001671d4, component08) */
    struct ScalarCollection *scalar;               /* +0x64 (func_001b695c, component09) */
    struct R41169OptionalPanel *optional_panel;    /* +0x68 (func_001b44fc, component10) */
    struct AnimationState *animation;              /* +0x6c (func_00167284, component11) */
    struct ProgressPanel *progress;                       /* +0x70 (func_001aea80, component12) */
    struct SelectionSet2 *subpanel;                /* +0x74 (func_001acc88, component13) */
    struct MessageLayout *message;                 /* +0x78 (func_001ad2e0, component14) */
    struct CharacterPanel *characters;             /* +0x7c (func_001b50bc, component15) */
    struct SoundResourceCache *handwriting;        /* +0x80 (func_001b48c8, component16) */
    struct ChoiceCollection *indicators;           /* +0x84 (func_001b7360, component17) */
    struct W19SelectionPanel *statistics;          /* +0x88 (func_001ada1c, component18) */
    struct PairCollection *transition;             /* +0x8c (func_001b6400, component19) */
};

#ifdef __cplusplus
typedef char assert_screen_resource_manager_size[sizeof(struct ScreenResourceManager) == 0x90 ? 1 : -1];
#endif

#ifdef __cplusplus
extern "C" {
#endif
extern struct ResourceEventPool data_00242238;
extern struct ResourceControlState bss_00495c34, bss_00495c48, bss_00495c5c;
extern void func_0019d3b4(struct ResourceEvent *event);
extern void func_00183208(struct ResourceEvent *event);
extern void func_0018663c(struct ResourceEvent *event);
/* [INFERENCE] Candidate-only empty component/resource helpers inlined and removed by armlink. */
extern void release_deferred_list20(struct PackedRecordSet *list);
extern void release_deferred_list16(struct W11TextResource *list);
extern void initialize_user_geometry(struct TransformTarget **geometry);
extern void release_choice_transient(struct L041PromptTable *prompts);
extern void func_00176e24(struct ScreenResourceManager *manager);
extern void func_001dd638(struct ScreenResourceManager *screen);
extern void func_001eaed8(struct W8DisplaySet *screen);
extern void func_001e3548(struct RecordSet *component);
extern void func_00168454(struct TopBgPanel *component);
extern void func_001682e8(struct Screen *component);
extern void func_001c3c50(struct TransformTarget **slots);
extern void func_001c3218(struct AssetSlot **slots);
extern void func_001c3670(struct AssetSlot **slots);
extern void func_0016bda4(struct TransformTarget *const *geometry, int index, int level,
                          const wchar_t *name, float x, float y);
extern void func_001c0f5c(struct ExamResultIconSlots *icons);
extern void func_001c0fb8(struct ExamResultIconSlots *icons);
struct DisplayRegistration;
extern void func_001c1cfc(struct DisplayRegistration **slots);
extern void func_001c1d4c(struct DisplayRegistration **slots);
extern void func_001c1dc4(struct DisplayRegistration **slots);

/* Base component singleton getters called by ScreenResourceManager::ScreenResourceManager (0x00174484). */
extern struct RecordSet *func_001e3380(void);
extern struct W11jItemController *func_001b3344(void);
extern struct W11jVisualOwner *func_001ea020(void);
extern struct W6ListController *func_001e8a38(void);
extern struct TopBgPanel *func_0015eae0(void);
extern struct W6Selector *func_001af370(void);
extern struct W6HandlePanel10 *func_001acf28(void);
extern struct Screen *func_001671d4(void);
extern struct R41169OptionalPanel *func_001b44fc(void);
extern struct ProgressPanel *func_001aea80(void);
extern struct SelectionSet2 *func_001acc88(void);
extern struct MessageLayout *func_001ad2e0(void);
extern struct CharacterPanel *func_001b50bc(void);
extern struct SoundResourceCache *func_001b48c8(void);
extern struct ChoiceCollection *func_001b7360(void);
extern struct W19SelectionPanel *func_001ada1c(void);

/* Base component teardown helpers called by func_00176e24. */
extern void func_001b3434(struct W11jItemController *component);
extern void func_001ea87c(struct W11jVisualOwner *component);
extern void func_001e9cdc(struct W6ListController *component);
extern void func_001af424(struct W6Selector *component);
extern void func_001acff0(struct W6HandlePanel10 *component);
extern void func_001b6a0c(struct ScalarCollection *component);
extern void func_001b45ac(struct R41169OptionalPanel *component);
extern void func_001b41b8(struct AnimationState *component);
extern void func_001aeb30(struct ProgressPanel *component);
extern void func_001acd38(struct SelectionSet2 *component);
extern void func_001ad708(struct MessageLayout *component);
extern void func_001b5e44(struct CharacterPanel *component);
extern void func_001b494c(struct SoundResourceCache *component);
extern void func_001b7604(struct ChoiceCollection *component);
extern void func_001ae140(struct W19SelectionPanel *component);
extern void func_001b64b0(struct PairCollection *component);

/* Base component update helpers called by ScreenResourceManager::onFinish (0x001eb7a4). */
extern void func_001e358c(struct RecordSet *component);
extern void func_001b3564(struct W11jItemController *component);
extern int func_001eaaac(struct W11jVisualOwner *component);
extern void func_001e9e7c(struct W6ListController *component);
extern int func_001eaf70(struct W8DisplaySet *component);
extern int func_0015eb90(struct TopBgPanel *component);
extern int func_001ad134(struct W6HandlePanel10 *component);
extern int func_001acc1c(struct Screen *component);
extern int func_001b6b88(struct ScalarCollection *component);
extern int func_001b4718(struct R41169OptionalPanel *component);
extern void func_001b4310(struct AnimationState *component);
extern int func_001af244(struct ProgressPanel *component);
extern int func_001acebc(struct SelectionSet2 *component);
extern void func_001ad7a0(struct MessageLayout *component);
extern void func_001b6098(struct CharacterPanel *component);
extern int func_001b4d58(struct SoundResourceCache *component);
extern int func_001b7c88(struct ChoiceCollection *component);
extern void func_001adff8(struct W19SelectionPanel *component);
extern int func_001b6604(struct PairCollection *component);
extern void func_001ebb14(struct ScreenResourceManager *scene, struct DisplayResource4c *entry);
extern void func_001eb95c(struct ScreenResourceManager *scene, struct DisplayResource50 *entry);
extern void func_001ebca0(struct ScreenResourceManager *scene, struct PendingDisplayUpdate *entry);
#ifdef __cplusplus
}
#endif

#endif

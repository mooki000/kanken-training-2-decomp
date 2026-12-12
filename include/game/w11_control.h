#ifndef GAME_W11_CONTROL_H
#define GAME_W11_CONTROL_H
#include "game/animation.h"

struct W11ControlScreen {
    unsigned char reserved00[0x0c];
    struct WidgetSlot *slots[10];
    int layout, active, selection;
};
/* [INFERENCE] Numeric format roles follow the actual renderer dispatcher.
 * This is the physical prefix before the shared node vector, not proof of a
 * complete native owner or validation of arbitrary indices. */
struct W11jNumberFormat {
    unsigned kind;
    unsigned reserved04;
    unsigned flags;                         /* +0x08 (alignment bits 0x10/0x20) */
    unsigned reserved0c[4];
};
struct W11jVisualNode {
    unsigned reserved00;
    struct DisplayObject *objects[10];
    short count;
    signed char kinds[10];                  /* +0x2e (below 10: fixed 16-unit glyph cell) */
    unsigned char reserved38[0x48];
    float position[2];
    float offset[2];                        /* +0x88 (last item offset from position) */
    float scale[2];                         /* +0x90 (x, y; copied as a pair) */
    unsigned char color[4];
};
struct W11jVisualOwner {
    unsigned char reserved00[0x0c];
    struct W11jNumberFormat formats[72];
#ifndef __cplusplus
    struct W11jVisualNode *nodes[];
#endif
};
struct AssetSlot;
struct SelectionSet2;
struct PairCollection;
struct TouchMotion;
/* Slot of the scroll component: eight bytes (allocation size in the
 * constructor 0x001b43bc), the bound object and a float the constructor
 * clears. [INFERENCE] No accepted unit reads the float; its role is unknown. */
struct AnimationSlot {
    struct ResourceEvent *asset;
    float value;
#ifdef __cplusplus
    AnimationSlot() : asset(0), value(0.0f) {}
#endif
};
struct AnimationState {
    struct WidgetController controller; /* +0x00..+0x0b */
    struct AnimationSlot *slots[10];    /* +0x0c..+0x33 (slots[1]=primary, [2]=bar_primary, [3]=bar_secondary) */
    unsigned char disabled, has_secondary; /* +0x34..+0x35 */
    unsigned char reserved36[2];
    struct TouchMotion *drag_touch;     /* +0x38 */
    struct TouchMotion *next_touch;     /* +0x3c */
    struct TouchMotion *prev_touch;     /* +0x40 */
    float start, finish;                /* +0x44..+0x4b */
    float bar_length;                   /* +0x4c */
    float drag_anchor;                  /* +0x50 */
    int enabled;                        /* +0x54 */
    float lower, upper, current;        /* +0x58..+0x63 */
    float start_current;                /* +0x64 */
    float previous_current;             /* +0x68: copy of current taken by the per-frame update func_001b4310 */
    float step;                         /* +0x6c */
    float last_pos;                     /* +0x70 */
    float last_delta;                   /* +0x74 */
    struct MotionState motion;          /* +0x78..+0xab */
};
struct W11jListRecord {
    int state;
    unsigned flags;
    float duration;
    int elapsed;
    int current;
    unsigned char reserved14[0x0c];
    const struct NameTable *table;
    unsigned char reserved24[0x10];
    struct DisplayObject *object;
    unsigned char reserved38[0x1c];
};
struct W11jItemController {
    unsigned char reserved00[0x18];
    struct W11jListRecord records[23];
};



#ifdef __cplusplus
extern "C" {
#endif
extern int func_0017a210(const struct AnimationState *state);
extern struct AnimationState *func_00167284(void);
extern struct AnimationState bss_0024424c;
extern volatile unsigned data_0023ecc0;
extern struct AnimationState *func_001b43bc(struct AnimationState *state);
extern struct AnimationState *func_001b44e8(struct AnimationState *state);
/* [INFERENCE] The original initializer/teardown share the +0xc slot and
 * +0x38/+0x3c/+0x40 owned allocations inside this partial animation owner. */
extern void func_001b3c64(struct AnimationState *state);
extern void func_001b0600(struct W11ControlScreen *screen);
extern void func_001b02a4(struct W11ControlScreen *rows);
extern void func_0016dd10(struct W11ControlScreen *rows, int enabled);
extern void func_0016d394(struct W11ControlScreen *rows);
/* [INFERENCE] Candidate-only 8-byte W11ControlScreen getter inlined and removed by armlink. */
extern int tier4_menu_row_selected(const struct W11ControlScreen *rows);
extern void func_001b0188(struct W11ControlScreen *screen);
extern void func_0016d554(struct W11ControlScreen *screen, int state);
extern void func_001741f8(struct W11jVisualOwner *owner, int index, float x, float y);
extern void func_0016f9a8(struct W11jVisualOwner *owner, int index, float x, float y);
extern void func_00175d90(struct W11jVisualOwner *owner);
extern void func_001eaac0(struct W11jVisualOwner *owner, int index);
extern void func_001eaa7c(struct W11jVisualOwner *owner, int index,
                         unsigned char red, unsigned char green,
                         unsigned char blue, unsigned char alpha);
extern void func_00173fb4(struct W11jVisualOwner *owner);
extern void func_001b3c0c(struct AnimationState *state, int delta);
extern void func_001b3d48(struct AnimationState *state);
extern void func_001b3f04(struct AnimationState *state);
extern void func_001b405c(struct AnimationState *state);
extern void func_0016f288(struct AnimationState *state, float value);
extern void func_00166f1c(struct W11jVisualOwner *owner, int index, int enabled);
extern void func_00166f20(struct W11jVisualOwner *owner, int index, int enabled);
extern void func_001ea314(struct W11jVisualOwner *owner, int index,
                          const struct W11jNumberFormat *format, int value);
extern void func_001ea1cc(struct W11jVisualOwner *owner, int index,
                          const struct W11jNumberFormat *format, int value);
extern void func_001ea0cc(struct W11jVisualOwner *owner, int index,
                          const struct W11jNumberFormat *format, int value);
extern void func_0016ff68(struct W11ControlScreen *screen, int index, int enabled);
extern void func_0016ff08(struct W11ControlScreen *screen, int index, float x, float y);
extern void func_0016de28(struct AnimationState *state, int enabled);
extern void func_0016f208(struct AnimationState *state, int index, int enabled);
extern void func_001729bc(struct SelectionSet2 *group);
extern void func_001729e4(struct PairCollection *group);
extern void func_001758e4(struct W11jItemController *controller);
extern int func_00177564(const struct W11jItemController *views, int index);
extern void func_001779ec(struct W11jItemController *views, int index, int kind, int enabled);
extern void func_00177a84(struct W11jItemController *views, int index, int kind, int enabled);
extern void func_00177adc(struct W11jItemController *views, int index, int enabled);
extern int func_00177b3c(const struct W11jItemController *views, int index);
extern int func_00177b70(const struct W11jItemController *views, int index);
extern void func_001b3ac4(struct W11jItemController *views, int index);
#ifdef __cplusplus
}
#endif
#endif

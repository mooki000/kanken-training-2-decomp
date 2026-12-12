#ifndef GAME_SCREEN_H
#define GAME_SCREEN_H

#include <stdbool.h>

#include "game/matrix.h"
#ifdef __cplusplus
#include <preinclude.h>
#include <nw/lyt/lyt_TextBox.h>
#include <nw/lyt/lyt_Material.h>
#endif
/* SelectionCell (TopBgPanel slots), placement new and the allocation tag used
 * by the inline panel constructors below. */
#include "game/selection_collections.h"
struct PairStorage;
struct W10DrawingInput;
struct Material;
struct W19SelectionPanel;
struct ScreenResourceManager;
#ifdef __cplusplus
namespace nw { namespace lyt { class Layout; class AnimTransform; } }
#else
struct Layout;
struct AnimTransform;
#endif
struct RadarChart;
struct ProgressPanel;


/* Menu screen with widget slots (partial). Offsets are fixed by the original code. */

#ifdef __cplusplus
extern "C" void func_00167c34(nw::lyt::Pane *pane, unsigned char red,
                              unsigned char green, unsigned char blue, unsigned char alpha);
extern "C" {
#endif

struct DisplayObject {
    float position[3];
    float rotation[3];
    float scale[3];
    unsigned char reserved24[0x10];
    float count_param;                      /* +0x34 [INFERENCE] from ResourceOptions.count */
    int option_param;                       /* +0x38 [INFERENCE] from ResourceOptions.option_a */
    unsigned char reserved3c[0x0c];
    unsigned mode_param;                    /* +0x48 [INFERENCE] initialized to 0x5d for layouts */
    unsigned char reserved4c[0x46];
    unsigned char types[2];                 /* 0x92 */
};

struct EventResource;
struct ResourceEvent;

struct DisplayPaneLink;
struct LayoutContainer;
struct LayoutPane;
struct DisplayPart {
    unsigned char reserved00[0x10];
    unsigned char alpha, red, green, blue;
    unsigned char reserved14[8];
    struct LayoutContainer *container;
    unsigned char reserved20[8];
    struct DisplayPaneLink *surface;
    unsigned char reserved2c[8];
    struct LayoutPane *pane;
};

struct DisplayData {
    struct DisplayObject base;
#ifndef __cplusplus
    struct DisplayPart *parts[];
#endif
};

/* [INFERENCE] Target NW4C 3.7.5 material-bearing pane layout (+0x00..+0xd3
 * matches nw::lyt::Pane verbatim; material pointer sits at +0x13c rather than
 * NW4C 3.7.4 Picture +0x138, matching DisplayVertexPane::vertices at +0x150).
 * Distinct from nw::lyt::TextBox (used by DisplayPaneLink). */
struct DisplayPane
#ifdef __cplusplus
    : nw::lyt::Pane
#endif
{
#ifndef __cplusplus
    const void *vtable;
    unsigned char reserved04[0x24];
    float position[3];                      /* 0x28 */
    float rotation[3];                      /* 0x34 */
    float scale[2];                         /* 0x40 */
    float size[2];                          /* 0x48 */
    unsigned char reserved50[0x64];
    unsigned char alpha;                    /* 0xb4 */
    unsigned char reservedb5;               /* 0xb5 */
    unsigned char text_alignment;           /* 0xb6 */
    unsigned char flags;                    /* 0xb7 */
    unsigned char reservedb8[0x1c];         /* 0xb8..0xd3 */
#endif
    unsigned reservedd4;                    /* 0xd4..0xd7 (4-byte aligned: outside Pane tail pad) */
    unsigned char reservedd8[0x64];         /* 0xd8..0x13b */
#ifdef __cplusplus
    nw::lyt::Material *material;            /* 0x13c */
#else
    struct Material *material;              /* 0x13c */
#endif
};

#ifdef __cplusplus
struct DisplayPaneLink {
    unsigned char reserved00[8];
    nw::lyt::TextBox *pane;
};
#endif

/* [INFERENCE] A layout selects a transform from the indexed array and
 * retains the previous selection at +0x28. Other binding kinds use that
 * word for a chart, text link or texture mode. The resource index at
 * +0x2c selects a transform or a texture according to the binding kind. */
struct DisplayBinding {
    unsigned active;                        /* +0x00 cleared by the type-3 pool allocator */
    unsigned flags;
    float value;
    float speed;
    unsigned char alpha, red, green, blue;  /* +0x10..+0x13 */
    int mode;                               /* +0x14 */
    float duration;                         /* +0x18 */
#ifdef __cplusplus
    nw::lyt::Layout *layout;                /* +0x1c */
    nw::lyt::AnimTransform *target;          /* +0x20 */
    nw::lyt::AnimTransform **animations;    /* +0x24 */
#else
    struct Layout *layout;
    struct AnimTransform *target;
    struct AnimTransform **animations;
#endif
    union {
        struct DisplayPaneLink *link;
        struct RadarChart *chart;
        int texture_mode;
        int previous_animation;
    } payload;                              /* +0x28 */
    int resource_index;                     /* +0x2c */
    int animation_count;                    /* +0x30 */
    struct DisplayPane *pane;               /* +0x34 */
#ifdef __cplusplus
    nw::lyt::Material **material;           /* +0x38 */
#else
    struct Material **material;             /* +0x38 */
#endif
};

/* [INFERENCE] Type 3: func_0013566c obtains a layout binding from the
 * 0x58-stride pool allocated by func_00135c10. Only its first member
 * is shared with other bindings. Do not use pane/material at +0x34/+0x38
 * for this kind: the layout uses those words for an accessor and capacity.
 * func_00196784 tests +0x40 bits 0/1 for position/scale and intersects
 * +0x44 with the drawing visibility mask. */
struct NamedArchive;
struct LayoutDisplayBinding {
    struct DisplayBinding base;
    struct NamedArchive **archives;          /* +0x3c */
    unsigned transform_flags;               /* +0x40 */
    unsigned visibility_mask;               /* +0x44 */
    unsigned char reserved48[0x10];
};
#ifdef __cplusplus
typedef char assert_display_binding_size[sizeof(DisplayBinding) == 0x3c ? 1 : -1];
typedef char assert_layout_display_binding_size[sizeof(LayoutDisplayBinding) == 0x58 ? 1 : -1];
#endif

/* Evidenced by func_00135268 (0xcc pool stride), func_0018663c (init), and
 * func_0019d3b4 (calls DisplayQueue_Dequeue/Unlink directly on pool entries):
 * BoundDisplayObject (0xc4 B) is the exact embedded prefix of ResourceEvent (0xcc B),
 * with bindings[0..2] at +0x94..+0x9f and active at +0xa0 (no overlap). */
struct BoundDisplayObject {
    struct DisplayObject base;                /* +0x00..+0x93 */
    struct DisplayBinding *bindings[3];       /* +0x94..+0x9f */
    unsigned active;                          /* +0xa0 */
    float reserveda4;                         /* +0xa4 */
    int screen;                               /* +0xa8 */
    int index;                                /* +0xac */
    struct BoundDisplayObject *next;          /* +0xb0 */
    struct BoundDisplayObject *next_secondary;/* +0xb4 */
    unsigned char reservedb8[8];              /* +0xb8..+0xbf */
    unsigned char queued;                     /* +0xc0 */
    unsigned char reservedc1[3];              /* +0xc1..+0xc3 */
};

struct ResourceEvent {
    struct BoundDisplayObject bound;          /* +0x00..+0xc3 */
    int reservedc4;                           /* +0xc4 */
    int reservedc8;                           /* +0xc8 */
};

struct DisplayObjectList {
    unsigned char reserved00[0x2c];
    struct BoundDisplayObject *head;
};

/* A resource slot contains a leading resource pointer and the queue object
 * prefix at +4. The minimum queue prefix is 0xc4 bytes, not a guessed 0xd0.
 * The final 12 slot bytes stay reserved until their users are integrated. */
struct ResourceRegistrationSlot {
    void *resource;
    struct BoundDisplayObject display;
    unsigned char reservedc8[0x0c];
};
struct ResourceRegistrationGroup {
    unsigned reserved;
    struct ResourceRegistrationSlot entries[8];
};
struct ResourceRegistrationState {
    unsigned initialized;
    unsigned char reserved04[8];
    unsigned first, second, third;
    struct ResourceRegistrationGroup groups[2];
    unsigned char active, pending;
    unsigned short reservedd62;
    unsigned count;
};
/* [INFERENCE] Each icon slot is a separate four-byte allocation containing one
 * ResourceEvent pointer. Title singleton getters allocate six top slots and
 * four bottom slots; they are different-sized owners, not padded variants. */
struct AssetSlot { struct ResourceEvent *asset; };
struct MenuOptionGroup {
    struct AssetSlot *handles[6];
#ifdef __cplusplus
    ~MenuOptionGroup();
#endif
};
struct TitleBottomLogoGroup {
    struct AssetSlot *handles[4];
#ifdef __cplusplus
    ~TitleBottomLogoGroup();
#endif
};
/* [INFERENCE] User select (three top, five bottom) and user setup (nineteen
 * top, eighteen bottom) slot owners. Getters 0x001c3124, 0x001c357c, 0x001c37b8
 * and 0x001c424c allocate four bytes per entry and register these destructors
 * (0x001c3520, 0x001c375c, 0x001c39b0, 0x001c441c); the scenes keep the owner
 * and pass its handles array to the per-slot load, show and release helpers. */
struct UserSelectTopSlots {
    struct AssetSlot *handles[3];
#ifdef __cplusplus
    ~UserSelectTopSlots();
#endif
};
struct UserSelectBottomSlots {
    struct AssetSlot *handles[5];
#ifdef __cplusplus
    ~UserSelectBottomSlots();
#endif
};
struct UserSetupTopSlots {
    struct AssetSlot *handles[19];
#ifdef __cplusplus
    ~UserSetupTopSlots();
#endif
};
struct UserSetupBottomSlots {
    struct AssetSlot *handles[18];
#ifdef __cplusplus
    ~UserSetupBottomSlots();
#endif
};
struct Screen;
struct W8DisplaySet;
struct DisplayQueueFlags {
    unsigned char reserved00[2];
    unsigned char enabled;
    unsigned char available;
    signed char active;
    unsigned char reserved05[3];
    struct DisplayObject *object;
    int index;
    unsigned pending;
    void (*callback)(void);
    unsigned char reserved18[0x0c];
    void (*callbacks[21])(void);
};
struct DisplayQueueCounter {
    unsigned ready;
    unsigned count;
    unsigned enabled;
    int mode;
    unsigned char active;
    unsigned char reserved11[3];
    int counter;
    unsigned capacity;
};
struct DisplayTexCoords {
    float uv[4][2];
};

struct DisplayVertexArray {
    unsigned char capacity;
    unsigned char count;
    unsigned short reserved02;
    struct DisplayTexCoords *entries;
};

struct UpdateVec2 { float x, y; };
/* [INFERENCE] Partial deferred-update record (0x6c stride at
 * ScreenResourceManager::third); its context input remains supplied even
 * though func_001ebca0 does not inspect it. */
struct PendingDisplayUpdate {
    struct ResourceEvent *object;
    struct Vector3 position;
    struct Vector3 rotation;
    struct UpdateVec2 scale;
    unsigned char reserved24[4];
    int screen;
    unsigned dirty;
    unsigned char reserved30[4];
    struct UpdateVec2 size;
    struct DisplayTexCoords coordinates;
    unsigned char color[4];
    unsigned char reserved60[8];
    int texture_slot;
};

struct Material;
struct DisplayVertexPane {
    struct DisplayPane pane;

    unsigned char reserved140[0x10];
    struct DisplayVertexArray vertices;
};

struct DisplayHandle {
    struct ResourceEvent *object;
    unsigned char reserved04[0x14];
    float x;
    float y;
#ifdef __cplusplus
    void set_active(int active);
#endif
};

/* [INFERENCE] The native two-float constructor and the guarded 32-slot owner
 * establish the complete display-handle allocation, including its text tail. */
struct MotionPair {
    float x, y;
#ifdef __cplusplus
    MotionPair();
#endif
};

struct W8DisplayHandle {
    struct ResourceEvent *object;
    struct MotionPair position;
    struct MotionPair scale;
    unsigned char color[4];
    unsigned char text[0x80];
#ifdef __cplusplus
    W8DisplayHandle()
    {
        object = 0;
        position.x = 0.0f;
        position.y = 0.0f;
        scale.x = 1.0f;
        scale.y = 1.0f;
        color[0] = 255;
        color[1] = 255;
        color[2] = 255;
        color[3] = 255;
    }
#endif
};

/* Unified 32-handle display set (bss_00245364, func_001eade0, func_001eaed8). */
struct W8DisplaySet {
    unsigned char reserved00[0x1300];
    struct W8DisplayHandle *handles[32];
};

struct AnimationContext {
    const struct NameTable *first;
    const struct NameTable *table;
    const struct NameTable *terminator;
};


/* [INFERENCE] Value object passed in s0/s1 by the container's position setter. */
struct WidgetPosition {
    float x;
    float y;
};
/* Named entries selected by index; `kind` 1 means `names` is valid. */
#ifdef __cplusplus
/* [INFERENCE] Shared polymorphic descriptor hierarchy evidenced by ROM vtables
 * 0x002234f4 (ResourceDescriptor), 0x00223664 (NameTable), 0x00223678 (FloatPropertyDescriptor),
 * each with VFE-null slots 0..1 and slot[2] = 0x0015f5a4 (set_identity). */
struct ResourceDescriptor {
protected:
    struct RawInit {};
    ResourceDescriptor(RawInit) : kind(0) {}
public:
    int kind;                               /* 0x04 */
    int category;                           /* 0x08 */
    int identifier;                         /* 0x0c */
    const char *name;                       /* 0x10 */

    virtual ~ResourceDescriptor();          /* slots 0..1 (VFE_NULL, uncompiled key fn) */
    virtual void set_identity(int category, int identifier, const char *name); /* slot 2 = 0x0015f5a4 */

    ResourceDescriptor();                   /* 0x00164b7c */
    ResourceDescriptor(int category, int identifier, const char *name); /* 0x00164ba4 */
};

struct NameTable : ResourceDescriptor {
#else
struct ResourceDescriptor {
    const void *vtable;
    int kind;                               /* 0x04 */
    int category;                           /* 0x08 */
    int identifier;                         /* 0x0c */
    const char *name;                       /* 0x10 */
};
struct NameTableVTable;
struct NameTable {
    struct ResourceDescriptor base;         /* 0x00..0x13 (vtable, kind, category, identifier, name) */
#endif
    int count;                              /* 0x14 */
    const char **names;                     /* 0x18 */
#ifdef __cplusplus
    virtual ~NameTable();                   /* uncompiled key fn -> zero _ZTV emitted */
    NameTable();                            /* 0x0016e06c */
    NameTable(int category, int identifier, const char *name, int count, ...); /* 0x00164d5c */
#endif
};

struct WidgetSlotLabel {
    short label_index;
    unsigned char enabled;
};

union WidgetSlotState {
    unsigned int flags;
    struct WidgetSlotLabel label;
    unsigned char byte_flags[4];
};

struct WidgetSlot {
    struct ResourceEvent *object;
    union WidgetSlotState state;
    unsigned short text[2];
    unsigned short output[16];
    unsigned short *label;
    unsigned short *formatted;
#ifdef __cplusplus
    /* [INFERENCE] CharacterPanel's constructor allocates each 0x34-byte slot with only
     * the event pointer cleared. */
    WidgetSlot() : object(0) {}
    void set_active(int enabled);
#endif
};
/* Resource slots own the full event, while display operations consume its
 * genuine initial subobject. Preserve null when taking that base view. */
static __forceinline struct DisplayObject *widget_display(struct WidgetSlot *slot)
{
    return slot->object != 0 ? &slot->object->bound.base : 0;
}


/* Shared fixed prefix of widget controllers. Each concrete panel declares its
 * own typed slots array directly (TopBgPanel, CharacterPanel, Screen, etc.). */
struct WidgetController {
    int bits_per_word;
    int word_count;
    unsigned int masks[1];
};

struct CharacterPanel;

/* [INFERENCE] The constructor inlined into the singleton getter func_0015eae0
 * allocates 24 four-byte cells holding only the event pointer (SelectionCell,
 * game/selection_collections.h), not 0x34-byte WidgetSlots; every accepted
 * reader uses only that pointer. */
struct TopBgPanel {
    struct WidgetController controller;
    struct SelectionCell *slots[24];        /* 0x00c; indices 0..23 */
#ifdef __cplusplus
    /* [INFERENCE] Inlined into the singleton getter func_0015eae0.
     * OUTPUT-SHAPING (as SelectionSet2 in game/selection_collections.h): two
     * sibling inline steps (one flat body: 7 rows) and the word count reduced
     * from the width by `/ 32` (a literal count merges stores into one stm). */
    void reset_masks(int width)
    {
        controller.bits_per_word = width;
        controller.word_count = (width + 31) / 32;
        for (int i = 0; i < controller.word_count; ++i)
            controller.masks[i] = 0;
    }
    void allocate_slots()
    {
        for (int i = 0; i < 24; ++i)
            if (!slots[i])
                slots[i] = new (data_002232d5) SelectionCell;
    }
    TopBgPanel()
    {
        reset_masks(32);
        allocate_slots();
    }
    /* 0x0015eba4: registered for the function-local static of func_0015eae0. */
    ~TopBgPanel();
#endif
};

struct Screen {
    struct WidgetController controller;
    struct WidgetSlot *slots[0x36];         /* 0x00c; highest index used: 0x35 */
    unsigned char reservede4[4];
    int selected;                           /* 0x0e8 */
    int count;                              /* 0x0ec */
    int mode;                               /* 0x0f0 */
    unsigned char reservedf4[0xf0];
    const struct NameTable *const *labels;  /* 0x1e4 */
};

/* [INFERENCE] Dedicated 4-slot progress/mountain panel at ScreenResourceManager +0x70
 * (func_001aea80, func_001aeb30, func_00170298, func_001702fc, func_001af00c,
 * func_001af154, func_001af244, func_001af258). */
struct ProgressSlot {
    struct ResourceEvent *object;
    const struct NameTable *table;
    unsigned short flag;
    unsigned short reserved0a;
    int timer;
#ifdef __cplusplus
    /* [INFERENCE] The panel constructor clears only the event pointer of a new slot. */
    ProgressSlot() : object(0) {}
#endif
};
struct ProgressPanel {
    struct WidgetController controller;     /* +0x00..+0x0b */
    struct ProgressSlot *slots[4];          /* +0x0c..+0x1b */
#ifdef __cplusplus
    /* [INFERENCE] Inlined into the singleton getter func_001aea80.
     * OUTPUT-SHAPING (as SelectionSet2 in game/selection_collections.h): two
     * sibling inline steps (one flat body: 7 rows) and the word count reduced
     * from the width by `/ 32` (a literal count merges stores into one stm). */
    void reset_masks(int width)
    {
        controller.bits_per_word = width;
        controller.word_count = (width + 31) / 32;
        for (int i = 0; i < controller.word_count; ++i)
            controller.masks[i] = 0;
    }
    void allocate_slots()
    {
        for (int i = 0; i < 4; ++i)
            if (!slots[i])
                slots[i] = new (data_002232d5) ProgressSlot;
    }
    ProgressPanel()
    {
        reset_masks(32);
        allocate_slots();
    }
    /* 0x001af304: registered for the function-local static of func_001aea80. */
    ~ProgressPanel();
#endif
};

extern struct ResourceRegistrationState bss_0049cbd0;
extern struct DisplayQueueFlags data_0023ee9c;
extern struct DisplayQueueCounter bss_00495c70;
extern void func_0010a814(void);
extern void func_0017a9b4(struct TopBgPanel *screen, int value);
extern void func_0017a71c(struct TopBgPanel *screen, int index, int enabled);
extern void func_001b54ec(struct CharacterPanel *controller, int enabled);
extern void func_001b54e8(struct CharacterPanel *controller, int enabled);
extern void func_001b5a28(struct CharacterPanel *controller, int enabled);
extern void func_0015e3f4(struct DisplayPaneLink *surface, unsigned char red,
                        unsigned char green, unsigned char blue, unsigned char alpha);
extern int func_0019efd0(void);
extern void func_001b6c90(struct MenuOptionGroup *options);
extern void func_001b7e9c(struct TitleBottomLogoGroup *options);
extern void func_00176b24(struct TopBgPanel *selection);
extern void func_0017697c(struct Screen *selection);
/* [INFERENCE] Type-3 layout slot factory. With no supplied binding it
 * obtains one from the layout pool, allocating an event when event is null.
 * The last two arguments are forwarded as 1, 0 by func_00181588. */
extern struct ResourceEvent *func_0013566c(struct ResourceEvent *event, int index,
    int archive_capacity, int animation_count, int heap, struct LayoutDisplayBinding *binding);
extern void func_0015e8c4(struct BoundDisplayObject *object, int index, int selected);
extern void func_0015eac8(struct BoundDisplayObject *object, int index, float value);
extern void func_001701b4(struct ProgressPanel *controller, int index, int enabled);
extern void func_00175b8c(struct W8DisplaySet *screen);
extern void func_00179160(struct W8DisplaySet *set, int index, float x, float y);
extern void func_00166eb0(struct W8DisplaySet *set, int index, float x, float y);
extern unsigned data_0023ecdc;
extern struct W8DisplaySet bss_00245364;
extern struct W8DisplaySet *func_001eb0d0(struct W8DisplaySet *owner);
extern struct W8DisplaySet *func_001eade0(void);
/* [INFERENCE] Accepts ResourceDescriptor or derived NameTable (kind==0 reads 0x14 B). */
extern struct ResourceEvent *func_0017a818(const struct ResourceDescriptor *table,
    int screen, int active, float x, float y, float z);
/* Display handle colour: four unsigned-byte channels, stored as bytes in the
 * handle and forwarded unchanged to the byte-channel pane/text/material setters. */
extern void func_00175ab8(struct W8DisplaySet *screen, int index,
                         unsigned char red, unsigned char green,
                         unsigned char blue, unsigned char alpha);
extern void func_00166eac(struct W8DisplaySet *screen, int index, float x, float y);
extern void func_00175848(void);
extern void func_001adabc(struct W19SelectionPanel *state);
extern void func_00196230(int screen, int index);
extern void func_00196144(int screen, int index);
extern void func_00176d98(void);
extern void func_00177084(void);
extern void func_00176df4(void);
/* [INFERENCE] R1: object-wide screen selection with a zero binding index.
 * Neither the original helper identity nor the meaning of the unused
 * index survives. The following enqueue takes only the bound object. */
extern void bound_display_set_screen(struct BoundDisplayObject *object, int index, int screen);
extern void func_00181448(struct BoundDisplayObject *object);
extern void func_0019637c(struct BoundDisplayObject *object,
                          struct BoundDisplayObject **head, int primary);
extern void func_0018528c(struct BoundDisplayObject *object);
extern void func_001af258(struct ProgressPanel *panel, int enabled);
extern const struct NameTable *bss_00246f4c[];
extern void func_0016e7e0(struct CharacterPanel *controller, int index, int enabled);
extern void func_001b5b60(struct CharacterPanel *controller, int index, int value);
extern void func_0016e3e0(struct CharacterPanel *controller, int index, int value);
extern void func_0016e648(struct CharacterPanel *controller, int index, int character);
/* The widget color dispatcher forwards all four full-word color values.
 * Byte storage in concrete displays does not narrow this incoming contract. */
extern void func_0016e300(struct CharacterPanel *controller, int index,
                         int red, int green, int blue, int alpha);
extern void func_00168cec(struct CharacterPanel *controller, int alpha);
extern void func_0020f858(void);
extern struct AnimationContext bss_00246b48;
extern void func_0014d02c(struct DisplayVertexPane *pane, unsigned index,
                         const struct DisplayTexCoords *coordinates);
extern void func_0014e504(struct DisplayVertexPane *pane, unsigned count);
extern void func_0014e50c(struct DisplayVertexArray *vertices, unsigned count);
extern void func_0017f7f8(struct DisplayVertexArray *vertices, unsigned capacity);
extern void func_001ebca0(struct ScreenResourceManager *owner, struct PendingDisplayUpdate *update);
extern void func_001815a8(struct BoundDisplayObject *object, int screen, int index);
extern void func_001816c0(struct BoundDisplayObject *object, float x, float y, float z);
extern void func_00179964(struct CharacterPanel *screen);
extern void func_00179398(struct CharacterPanel *screen, int index, int enabled);
extern void func_00168f10(struct CharacterPanel *screen, int enabled);
extern void func_0014d000(struct BoundDisplayObject *object, const struct DisplayTexCoords *coordinates);
extern void func_00181620(struct BoundDisplayObject *object, unsigned char red,
                          unsigned char green, unsigned char blue, unsigned char alpha);
extern void func_0015e948(struct DisplayObject *object, int active);
extern void func_0015e954(struct DisplayPaneLink *link, int active);
extern void func_0015e4a8(struct DisplayPaneLink *surface, float character_spacing, float line_spacing);
extern void func_0015e634(struct DisplayPaneLink *surface, float width, float height);
extern void func_0015e5d4(struct DisplayPaneLink *surface, float x, float y, float z);
extern void func_0015e3f4(struct DisplayPaneLink *surface, unsigned char red,
                          unsigned char green, unsigned char blue, unsigned char alpha);
extern void func_0015e534(struct DisplayPaneLink *surface, unsigned char red,
                          unsigned char green, unsigned char blue, unsigned char alpha);
extern void func_0015e57c(struct DisplayPaneLink *surface, unsigned char red,
                          unsigned char green, unsigned char blue, unsigned char alpha);
extern void func_00180358(struct DisplayObject *object, int first, int second);
extern void func_00180388(struct DisplayObject *object, unsigned char alignment);
extern void func_001803d0(struct DisplayObject *object, unsigned char alignment);
extern void func_0015e684(struct BoundDisplayObject *object, int index, float x, float y, float z);
extern void func_0018271c(struct BoundDisplayObject *object, unsigned char alpha);
extern void func_00181700(struct BoundDisplayObject *object, float x, float y, float z);
extern void func_00181734(struct BoundDisplayObject *object, float width, float height);
extern void func_001826fc(struct DisplayObject *object, int active);
extern void func_00195a08(struct DisplayObject *object, int index, int active);
extern unsigned char func_0017a9a0(const struct DisplayObject *object, int index);
extern void func_0017a968(struct DisplayObject *object, const struct NameTable *table, int index, int mode);
extern void func_0016f4ec(const struct DisplayData *object, float *width, float *height);
extern struct ResourceEvent *func_00170a20(int texture_id, int screen, int active,
                                           int priority, float x, float y, float z);
extern void func_0017a9ac(struct TopBgPanel *screen);
extern void func_00170e50(struct Screen *screen, int index);
extern void func_0017a6f4(struct TopBgPanel *screen, int index);
extern void func_001795cc(struct Screen *screen, int first, int second);
extern void func_0017a0e0(struct W8DisplaySet *set, int index, int active);
extern void func_001816e0(struct BoundDisplayObject *object, float x, float y);
extern void func_0015e474(struct DisplayObject *object, int index, float x, float y, float z);
extern void func_0015e480(struct DisplayPaneLink *link, float x, float y);
extern void func_0015e5f0(struct BoundDisplayObject *widget, unsigned index,
                          float *width, float *height);
extern void func_0015e60c(struct DisplayPaneLink *link, float *width, float *height);
extern void func_0015e684(struct BoundDisplayObject *object, int index, float x, float y, float z);
extern void func_001963f8(struct BoundDisplayObject *object);
extern struct BoundDisplayObject *func_00145b5c(int screen, int index);
extern struct BoundDisplayObject *data_00242248;
extern struct BoundDisplayObject *data_0024224c;
extern struct BoundDisplayObject *data_00242250;
extern void func_0018695c(struct BoundDisplayObject *object,
                          struct BoundDisplayObject **head, int primary);
extern void func_001eafa0(struct W8DisplaySet *display, int index, const unsigned short *text);
extern void func_001eafa4(struct W8DisplaySet *display, int index, const unsigned short *text);
extern void func_00167e08(struct BoundDisplayObject *object, int corner,
                          unsigned char red, unsigned char green,
                          unsigned char blue, unsigned char alpha);
extern void func_00167cfc(struct ResourceEvent *object,
                          float x, float y, float z,
                          float scale_x, float scale_y,
                          float rot_x, float rot_y);
extern void func_001e5b30(struct ResourceEvent *object, int texture_id,
                          int screen, int active, int priority,
                          float x, float y, float z);
extern struct BoundDisplayObject *func_001e5718(struct BoundDisplayObject *object,
                                                float width, float height);
extern void func_0016fff8(struct BoundDisplayObject *object, unsigned char red,
                          unsigned char green, unsigned char blue, unsigned char alpha);
extern void func_00170014(struct BoundDisplayObject *object, unsigned char red,
                          unsigned char green, unsigned char blue, unsigned char alpha);
extern int func_00170c20(struct ResourceEvent *widget, int mode,
                         const unsigned short *text, unsigned short *output, int reset);

#ifdef __cplusplus
}
#endif


/* [INFERENCE] Input area and its cached far edges. The encoder normalizes
 * against the first four fields; capture tests against x/y and right/bottom. */
struct DrawingPadBounds {
    float x, y;
    float width, height;
    float right, bottom;
};

struct W10DrawingInput {
    unsigned char reserved00[4];
    int identifiers[2];
    struct ResourceEvent *displays[3];
    unsigned char notification_active, reserved19;
    unsigned short characters[0x440];
    short field89a;
    short count;
    unsigned short effect_mask;
    struct DrawingPadBounds pad;
    unsigned char active;
    unsigned char finished;
    unsigned char reserved8ba[2];
    float scale;
    float progress;
    int state;
    struct UpdateVec2 last_point;    /* +0x8c8, also passed on pen release */
    struct UpdateVec2 initial_point; /* +0x8d0, [INFERENCE] guarded origin */
    unsigned char reserved8d8[4];
    unsigned char buffer[0x800];
    unsigned int reserved10dc;
    int status;
};


#ifdef __cplusplus
extern "C" {
#endif
extern void func_0015e698(struct DisplayPaneLink *link, float x, float y, float z);
extern void func_0019cecc(void *destination, unsigned int size);
extern void func_00180344(void);
extern void func_0014a9d8(unsigned flags);
extern struct W10DrawingInput *func_0014992c(struct W10DrawingInput *controller);
extern void func_00166d5c(struct W10DrawingInput *input, int active, float x, float y);
extern struct NameTable *bss_00245344[8];
extern void func_00202ca8(void);
extern void func_0016dbc4(struct W10DrawingInput *input);
extern void func_0016dc94(struct W10DrawingInput *input, int index);
extern int func_00115138(void);
extern void func_00195900(struct DisplayObject *object, int index, const char *name, int mode);
#ifdef __cplusplus
}
#endif

#endif

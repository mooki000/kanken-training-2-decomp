#ifndef GAME_LAYOUT_DRAW_H
#define GAME_LAYOUT_DRAW_H

struct AudioChannelState;
struct ChannelFlagWord;
struct LayoutAuxEntry;
struct LayoutColorWord;
struct LayoutDrawState;
struct LayoutDrawStorage;
struct LayoutParameterBase;
struct LayoutRenderContext;
struct LayoutSubobject;
struct LayoutSurface;
struct LayoutSurfaceVTable;
struct Matrix34;
struct WidgetPosition;

#include <stddef.h>
#include "game/event_route.h"
#include "game/matrix.h"
#include "game/runtime.h"
#include "game/screen.h"

#ifdef __cplusplus
#include <preinclude.h>
#include <nw/lyt/lyt_Pane.h>
/* [INFERENCE] Target root prefix only, not a complete native Layout alias.
 * The original +0x10 member is passed unchanged to Pane::DrawCommands. */
struct LayoutCommandRoot {
    unsigned char reserved00[0x10];
    nw::lyt::Pane *root;
};
extern "C" void func_00196c04(LayoutRenderContext *renderer,
    LayoutCommandRoot *root, LayoutDrawInfo *info);
#endif

/* [INFERENCE] Descriptive names; widths and offsets follow matching clients. */
struct LayoutColorWord {
    unsigned int word;
#ifdef __cplusplus
    LayoutColorWord();
#endif
};

#ifdef __cplusplus
typedef nw::font::DispStringBuffer LayoutGeometryData;
#else
typedef struct LayoutGeometryData LayoutGeometryData;
#endif

struct LayoutSurfaceVTable {
    unsigned char reserved00[8];
    int (*width)(struct LayoutSurface *);
    int (*height)(struct LayoutSurface *);
};

struct LayoutSurface { const struct LayoutSurfaceVTable *vtable; };

struct LayoutParameterBase {
    unsigned int color0;
    unsigned int color1;
    struct LayoutColorWord current[4];
    struct LayoutColorWord colors[2];
    unsigned char mode;
    unsigned char reserved21[3];
    float scale_x;
    float scale_y;
    struct WidgetPosition position;
    float offset_z;
    float value38;
    struct LayoutSurface *surface;
    unsigned int value40;
    LayoutGeometryData *geometry;
    unsigned char enabled;
    unsigned char alpha;
    unsigned short reserved4a;
#ifdef __cplusplus
    LayoutParameterBase();
#endif
};

/* The complete writer retains its constructor-initialized common prefix.
 * Named composition exposes the same physical prefix to C and C++ consumers. */
struct LayoutDrawState {
    struct LayoutParameterBase base;
    float max_depth;
    float value50;
    float value54;
    unsigned int kind;
    unsigned int flags;
    const unsigned int *table;
#ifdef __cplusplus
    LayoutDrawState();
#endif
};

#ifdef __cplusplus
struct LayoutAuxEntry {
    unsigned int reserved00[5];
    LayoutAuxEntry();
};
#endif

#ifdef __cplusplus
struct LayoutSubobject {
    unsigned int reserved00[2];
    LayoutAuxEntry entries[4];
    unsigned char reserved58[0xe4 - 0x58];
    unsigned int valuee4;
    float valuee8;
    unsigned char flagec;
    unsigned char reserveded[3];
    LayoutSubobject();
};
#endif

#ifdef __cplusplus
struct LayoutDrawStorage {
    unsigned int first;
    unsigned int second;
    LayoutSubobject subobject;
    LayoutDrawState state;
    unsigned int value15c;
    unsigned int value160;
    unsigned char reserved164[0x2e0 - 0x164];
    unsigned char flag2e0;
    LayoutDrawStorage();
};
#endif

/* The byte-cursor traversal and the word-cursor helpers share one renderer.
 * [INFERENCE] DrawCommandState is its command storage at offset zero;
 * not an independent object or a pointer to a second renderer. */
struct LayoutRenderContext {
    struct DrawCommandState state;
#ifdef __cplusplus
    unsigned *FlushBuffer(unsigned *commands)
    {
        if (state.vertex_count)
            commands = func_0016b42c(&state, commands);
        return commands;
    }
#endif
};

struct ChannelFlagWord {
    unsigned short reserved : 2;
    unsigned short mode : 2;
    unsigned short remaining : 12;
};

#ifdef __cplusplus
extern "C" {
/* [INFERENCE] Retail command builders. The C++ layout inputs are borrowed
 * for the call; only the word cursor is threaded through their results. */
extern void func_001cf504(const nw::lyt::TextBox *pane, LayoutDrawState *state);
extern unsigned *func_001cde44(LayoutRenderContext *renderer, unsigned *commands,
    const nw::lyt::TextBox *pane, const nw::lyt::Material *material, LayoutDrawInfo *info);
#endif
extern const unsigned int data_002438dc[];
extern void func_001da0e0(struct LayoutDrawState *state);
extern float func_00216670(struct LayoutDrawState *state, const wchar_t *text, int length);
extern float func_002166cc(struct LayoutDrawState *state, const wchar_t *text, int length);
extern void func_001da51c(struct LayoutRenderContext *context, struct LayoutDrawState *state);
extern void *func_00125b50(void *object);
extern void func_0017a558(struct LayoutParameterBase *state);
extern void func_001c5978(struct AudioChannelState *state, unsigned int value);
extern void func_001da0fc(struct LayoutParameterBase *state, float width, float height);
extern unsigned int *func_001c5140(unsigned int *output, unsigned int **patch,
                                  const void *source, unsigned int bytes);
#ifdef __cplusplus
}
#endif

#endif

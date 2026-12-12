#ifndef GAME_DISPLAY_GROUPS_H
#define GAME_DISPLAY_GROUPS_H

struct W17SmallCollection;
struct W6DisplayCollection;
struct W17WideHandle;
struct W17WideCollection;
struct W18DisplayCollection;
struct W17DisplayGroup;
struct W17Panel16e8;

#include "game/screen.h"
#include "game/pane_descriptors.h"
#include "game/command_state.h"
#include "game/resource_runtime.h"

/* [INFERENCE] Descriptive types and callback roles follow the matching consumers. */
struct W6DisplayCollection {
    unsigned char reserved00[0x0c];
    int year;                               /* +0x0c */
    int month;                              /* +0x10 */
    int day;                                /* +0x14 */
    struct ResourceEvent **objects[1];      /* +0x18 */
};
struct W18DisplayCollection {
    struct AssetSlot *handles[10];
#ifdef __cplusplus
    W18DisplayCollection();             /* [INFERENCE] inlined into the singleton getter func_001c1f84 */
    ~W18DisplayCollection();
#endif
};

struct W17SmallCollection {
    struct SelectionCell *handles[9];
#ifdef __cplusplus
    W17SmallCollection();               /* [INFERENCE] inlined into the singleton getter func_001c1a20 */
    ~W17SmallCollection();
#endif
};

#ifdef __cplusplus
struct W17WideHandle {
    unsigned int reserved00;
    ResourceEvent *object;
    ResourceEvent *get_object() { return object; }
};
struct W17WideCollection {
    unsigned int reserved00;
    W17WideHandle *handles[11];
    W17WideHandle *at(int index) { return handles[index]; }
};

#endif

#ifdef __cplusplus
extern "C" {
#endif
extern void func_001c2280(struct W6DisplayCollection *view, int year, int month, int day);
extern void func_001c20d0(struct W18DisplayCollection *collection);
extern void func_001c2020(struct W18DisplayCollection *collection);
extern void func_00170fc4(struct W18DisplayCollection *objects, int index, int value);
/* [INFERENCE] W6DisplayCollection destructor (not yet matched), registered by
 * func_001c21c8 as the calendar view's static destructor: it releases the 63
 * cells of objects[0], frees and clears the table and returns this. */
extern struct W6DisplayCollection *func_001c2c44(struct W6DisplayCollection *collection);
/* [INFERENCE] Source-only typed no-op registration (removed by the linker
 * model): the original call to the return-only __aeabi_atexit (0x00164ebc)
 * was erased by armlink. It keeps func_001c2c44's concrete destructor type; no
 * callback is stored or invoked. */
extern void register_display_collection_cleanup(struct W6DisplayCollection *object,
    struct W6DisplayCollection *(*destroy)(struct W6DisplayCollection *),
    void (*image_base)(void));
#ifdef __cplusplus
}
#endif

#endif

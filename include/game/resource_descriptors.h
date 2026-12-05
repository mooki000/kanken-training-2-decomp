#ifndef GAME_RESOURCE_DESCRIPTORS_H
#define GAME_RESOURCE_DESCRIPTORS_H

struct LayoutDescriptor;
struct ResourceDescriptor;

#include "game/runtime.h"
#include "game/screen.h"

/* [INFERENCE] Descriptive names; widths and offsets follow matching clients. */

#ifdef __cplusplus
class LayoutDescriptor {
public:
    int reserved00;
    int category;
    int resource;
    int options[4];
    float coordinates[6];

    LayoutDescriptor(int category, int resource, int option0, int option1, int option2, int option3,
                     float x0, float x1, float x2, float x3, float x4, float x5);
};
#endif

/* [INFERENCE] Compact index-list constructor witnessed by 002095c0. */
struct PaneIndexList {
    int count;
    signed char indices[16];
#ifdef __cplusplus
    PaneIndexList(int count, ...);
#endif
};

#ifdef __cplusplus
extern "C" {
#endif
extern struct LayoutDescriptor *bss_00246748[18];
extern struct ResourceDescriptor *bss_00246790[31];
extern struct ResourceDescriptor *bss_0024680c[31];
extern struct ResourceDescriptor *bss_00247098[13];
extern struct ResourceDescriptor *bss_002471f8[14];
extern struct PaneIndexList *bss_002470cc[12];
extern void func_002095c0(void);
extern void func_002102b4(void);
extern void func_0020e460(void);
#ifdef __cplusplus
}
#endif

#endif

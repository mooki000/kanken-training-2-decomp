#ifndef GAME_PROPERTY_DESCRIPTOR_H
#define GAME_PROPERTY_DESCRIPTOR_H

#include <stdarg.h>
#include "game/screen.h"
#include "game/runtime.h"

#ifdef __cplusplus
struct FloatPropertyDescriptor : NameTable {
#else
struct FloatPropertyDescriptor {
    struct NameTable base;
#endif
    float x;
    float y;
    float z;
#ifdef __cplusplus
    virtual ~FloatPropertyDescriptor();     /* uncompiled key fn -> zero _ZTV emitted */
    /* ORIGINAL BUG: default constructor leaves z uninitialized (sentinel entries bss_0024410c[39], bss_002441ac[39]). */
    FloatPropertyDescriptor() : NameTable(), x(0.0f), y(0.0f) {}
    FloatPropertyDescriptor(int category, int identifier, const char *name,
                            float x, float y, float z, int count, ...); /* 0x00164ddc */
#endif
};

#ifdef __cplusplus
extern "C" {
#endif

extern struct NameTable *bss_002466f8[6];
extern struct NameTable *bss_00290d28[5];
extern struct NameTable *bss_00290e60[4];
/* [INFERENCE] Initializer002131b4's NameTable constructor results occupy
 * consecutive slots here. Keep the bound unspecified pending an accepted owner. */
extern struct NameTable *bss_00290e98[];
extern struct NameTable *bss_00290f60[6];
extern struct NameTable *bss_00290f8c[6];
extern struct NameTable *bss_00290fc4[4];
extern struct NameTable *data_0023ecc4[2];
extern struct NameTable *data_0023efdc[2];
extern struct NameTable *data_0023f004[2];
extern struct NameTable *data_0023f014[2];
extern struct NameTable *bss_00290e2c[10];
extern struct NameTable *bss_002910b4[20];
extern struct NameTable *bss_0029101c[19];

extern void func_001b7d50(struct NameTable *object, int count, va_list arguments);
extern void func_00207274(void);
extern void func_0020e3b0(void);
extern void func_002122f4(void);
extern void func_002126f0(void);
extern void func_00212874(void);
extern void func_002129e4(void);
extern void func_00213140(void);
extern void func_00214468(void);
extern void func_002145f4(void);
extern void func_0021521c(void);

#ifdef __cplusplus
}
#endif


#ifdef __cplusplus
/* [INFERENCE] Descriptive types and callback roles follow the matching consumers. */




extern "C" {
extern struct NameTable *bss_0024445c[25];
extern void func_00205380(void);
}
#endif


/* [INFERENCE] Dialog/button sound trigger descriptor (0x24 B); sole constructor at 0x00164e44. */
struct SoundTriggerDescriptor {
    int count;
    int mode;
    int identifier;
    int kinds[3];
    int sounds[3];
#ifdef __cplusplus
    SoundTriggerDescriptor(int mode, int identifier,
                           int kind0, int sound0,
                           int kind1, int sound1,
                           int kind2, int sound2); /* 0x00164e44 */
#endif
};

#ifdef __cplusplus
extern "C" {
#endif
extern struct SoundTriggerDescriptor *bss_002440b0[23];
extern struct FloatPropertyDescriptor *bss_0024410c[40];
extern struct FloatPropertyDescriptor *bss_002441ac[40];
extern void func_001f59b8(void);
#ifdef __cplusplus
}
#endif

#endif

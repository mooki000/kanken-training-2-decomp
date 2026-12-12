#ifndef GAME_GL_NAMES_H
#define GAME_GL_NAMES_H

/* DMP GL shader and program objects, found by name through two 512-bucket
 * hash tables (name & 511) owned by the state word at 0x002426dc + 8.
 * [INFERENCE] Role names. Only members that func_00199d54 reads or writes
 * are named; every object here is reached through a pointer, and the members
 * behind the last named one are not evidenced. */
struct GlShaderObject {
    unsigned reserved00[2];
    unsigned name;                          /* +0x08 */
    unsigned type;                          /* +0x0c GL shader type */
    unsigned attach_count;                  /* +0x10 */
    unsigned reserved14;
    struct GlShaderObject *next;            /* +0x18 bucket chain */
};

struct GlProgramObject {
    struct GlProgramObject *next;           /* +0x00 bucket chain */
    unsigned name;                          /* +0x04 */
    unsigned detached;                      /* +0x08 receives the "no shader" name */
    struct GlShaderObject *vertex_shader;   /* +0x0c */
    struct GlShaderObject *geometry_shader; /* +0x10 */
    unsigned char dirty;                    /* +0x14 */
};

struct GlObjectTables {
    unsigned reserved00[2];
    struct GlProgramObject *programs[512];  /* +0x008 */
    struct GlShaderObject *shaders[512];    /* +0x808 */
};

struct GlNameState {
    unsigned reserved00[2];
    struct GlObjectTables *tables;          /* +0x08 */
};

#ifdef __cplusplus
extern "C" {
#endif
extern struct GlNameState data_002426dc;
#ifdef __cplusplus
}
#endif

#endif

/* Project-written. DMP GL attach-shader entry (0x00199d54): marks the program
 * dirty and records the shader as its vertex or geometry stage; the name ~0
 * is stored in the program instead. [INFERENCE] role names. */
#include "game/shader.h"
#include "game/gl_names.h"

static void attach_shader(unsigned program, unsigned shader)
{
    /* Output-shaping: the state is reached through this local pointer. With
     * data_002426dc.tables written directly the table pointer is loaded
     * before the bucket index is formed (the image forms the index first).
     * The same entry idiom (a local pointer to the global GL state, then a
     * walk of its 512 hash buckets) is in the accepted DMP GL unit
     * src/sdk/gx/gx_gl_destroy_context.c (func_0011d12c). */
    struct GlNameState *state = &data_002426dc;
    struct GlObjectTables *tables = state->tables;
    struct GlProgramObject *object = tables->programs[program & 511];
    struct GlShaderObject *source;

    while (object != 0) {
        if (object->name == program)
            break;
        object = object->next;
    }
    /* ORIGINAL BUG: a program name that is not in its bucket chain leaves
     * object null, and this store writes to address 0x14. [INFERENCE] The
     * program's callers (func_00116f40, func_0010de68) pass only program
     * names they created. */
    object->dirty = 1;
    if (shader == ~0u) {
        object->detached = shader;
        return;
    }
    source = tables->shaders[shader & 511];
    while (source != 0) {
        if (source->name == shader)
            break;
        source = source->next;
    }
    /* ORIGINAL BUG: a shader name other than ~0 that is not in its bucket
     * chain leaves source null, and this read is from address 0xc.
     * [INFERENCE] The callers pass only shader names they created. */
    if (source->type == 0x8b31) {
        source->attach_count++;
        object->vertex_shader = source;
    } else if (source->type == 0x6001) {
        source->attach_count++;
        object->geometry_shader = source;
    }
}

/* Output-shaping: the body is the helper above; written directly in the
 * exported function the same index/table order is lost (7 rows). An entry
 * point that forwards to a file-local implementation is also the form of
 * the accepted src/sdk/snd/ndsp_aux_set_enable.cpp (func_0017e858). */
void func_00199d54(unsigned program, unsigned shader)
{
    attach_shader(program, shader);
}

#include <GLES2/gl2.h>
#include "game/render_state.h"

/* [INFERENCE] The texture and renderbuffer tags are internal attachment kinds,
 * distinct from the public GLenum values returned by this query. */
enum { ATTACHMENT_RENDERBUFFER = 0, ATTACHMENT_TEXTURE = 1 };

void func_00183ff8(unsigned target, unsigned attachment, unsigned parameter, int *value)
{
    unsigned index = 0;
    struct Framebuffer *fb = data_002426d8->bound_framebuffer;

    (void)target;
    switch (attachment) {
    case GL_COLOR_ATTACHMENT0:
        break;
    case GL_DEPTH_ATTACHMENT:
    case GL_DEPTH_STENCIL_ATTACHMENT:
        index = 1;
        break;
    default:
        return;
    }

    switch (parameter) {
    case GL_FRAMEBUFFER_ATTACHMENT_OBJECT_TYPE:
        if (!fb->attachments[index].object_name) {
            *value = GL_NONE;
            break;
        }
        switch (fb->attachments[index].kind) {
        case ATTACHMENT_RENDERBUFFER:
            *value = GL_RENDERBUFFER;
            break;
        case ATTACHMENT_TEXTURE:
            *value = GL_TEXTURE;
            break;
        }
        break;
    case GL_FRAMEBUFFER_ATTACHMENT_OBJECT_NAME:
        *value = (int)fb->attachments[index].object_name;
        break;
    case GL_FRAMEBUFFER_ATTACHMENT_TEXTURE_LEVEL:
        *value = 0;
        break;
    case GL_FRAMEBUFFER_ATTACHMENT_TEXTURE_CUBE_MAP_FACE:
        if (!fb->attachments[index].surface || fb->attachments[index].kind != ATTACHMENT_TEXTURE ||
            fb->attachments[index].target == GL_TEXTURE_2D)
            *value = 0;
        else
            *value = fb->attachments[index].target;
        break;
    }
}

#include "game/render_state.h"
#include "game/screen.h"

/* [INFERENCE] DMP GL driver texture object for a cube-map texture name, held
 * in the GL allocator's FCRAM area; not the nw::gfx ResCubeTexture resource.
 * Both driver allocators start with the sampler parameters; the single-texture
 * one (func_0018c93c) owns one binding, this one allocates 0x1cc bytes and
 * initializes six 0x44-byte face bindings. */
struct CubeTexture {
    struct TextureParameters parameters;
    struct TextureBinding faces[6];
};

struct CubeTexture *func_0018c874(unsigned identifier)
{
    struct CubeTexture *texture = data_002429f4.allocate
        ? data_002429f4.allocate(0x10000, 0x100, 0, sizeof(*texture)) : 0;
    if (texture) {
        int face;
        func_0019cecc(texture, sizeof(*texture));
        /* The post-clear defaults are explicit in the image. Keep the filter
         * and LOD assignment order and the chained three-component reset:
         * ARMCC schedules their stores against the face-loop setup. */
        texture->parameters.mag_filter = 0x2600;
        texture->parameters.min_filter = 0x2600;
        texture->parameters.wrap_s = 0x2901;
        texture->parameters.wrap_t = 0x2901;
        texture->parameters.maximum_lod = 0.0f;
        texture->parameters.minimum_lod = 0.0f;
        texture->parameters.mode = 0;
        texture->parameters.lod_bias = -1000;
        texture->parameters.reserved18 = texture->parameters.reserved1c =
            texture->parameters.reserved20 = 0.0f;
        for (face = 0; face < 6; ++face)
            texture->faces[face].identifier = identifier;
    }
    return texture;
}

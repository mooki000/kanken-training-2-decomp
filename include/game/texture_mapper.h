#ifndef GAME_TEXTURE_MAPPER_H
#define GAME_TEXTURE_MAPPER_H
#include <preinclude.h>
#include <nw/gfx/res/gfx_ResTextureMapper.h>
#include <nw/gfx/res/gfx_ResGraphicsFile.h>
#include "game/graphics_address.h"
extern "C" nw::gfx::Result func_001c7760(nw::os::IAllocator *allocator,
                                         nw::gfx::res::ResTexture texture,
                                         nw::gfx::res::ResGraphicsFile graphicsFile);
extern "C" void func_001c8244(nw::gfx::ResPixelBasedTextureMapper mapper,
                              nw::gfx::ResCubeTexture texture);
extern "C" void func_001c8424(nw::gfx::ResPixelBasedTextureMapper mapper,
                              nw::gfx::ResImageTexture texture);
extern "C" void func_001c857c(nw::gfx::ResPixelBasedTextureMapper mapper,
                              nw::gfx::ResShadowTexture texture);
#endif

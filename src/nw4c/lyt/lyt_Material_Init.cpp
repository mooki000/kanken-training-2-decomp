/* SPDX-License-Identifier: GPL-3.0-only
 * NintendoWare4Ctr contributors; upstream sources/libraries/lyt/lyt_Material.cpp
 * https://github.com/ctrdecomp/NintendoWare4Ctr/tree/15ddb5632db5a6f0d2f46e3827fc78df468684bd
 * Pinned commit: 15ddb5632db5a6f0d2f46e3827fc78df468684bd
 * Modified: isolate the initialization routines and apply their repeated-byte
 * color defaults through the native Color8 objects. See src/nw4c/LICENSE.txt
 * and THIRD_PARTY.md.
 */
#include <preinclude.h>
#include <nw/lyt/lyt_Material.h>

namespace nw { namespace lyt {
static inline void fill_color(ut::Color8& color, u8 channel)
{
    std::memset(&color, channel, sizeof(color));
}

static inline void initialize_colors(ut::Color8& black, ut::Color8& white, ut::Color8& tint)
{
    fill_color(black, 0);
    fill_color(white, 0xff);
    tint.Set(white);
}

void Material::Init()
{
    initialize_colors(m_Colors[INTERPOLATECOLOR_BLACK], m_Colors[INTERPOLATECOLOR_WHITE], m_Colors[2]);
    InitMatMemNums(&m_MemCap);
    InitMatMemNums(&m_MemNum);
    m_Flag = 0;
    m_pMem = 0;
}

inline void Material::InitMatMemNums(internal::MatMemNums* ptr)
{
    ptr->texMap = 0;
    ptr->texSRT = 0;
    ptr->texCoordGen = 0;
    ptr->tevStage = 0;
    ptr->alpComp = 0;
    ptr->blendMode = 0;
}
} }

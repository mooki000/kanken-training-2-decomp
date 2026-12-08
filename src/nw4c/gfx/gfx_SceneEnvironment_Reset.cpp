/* SPDX-License-Identifier: GPL-3.0-only
 * NintendoWare4Ctr contributors; upstream sources/libraries/gfx/gfx_SceneEnvironment.cpp
 * https://github.com/ctrdecomp/NintendoWare4Ctr/tree/15ddb5632db5a6f0d2f46e3827fc78df468684bd
 * Pinned commit: 15ddb5632db5a6f0d2f46e3827fc78df468684bd
 * Modified 2026-12-08: select SceneEnvironment::Reset and, as inline same-TU helpers, the six
 * Reset* members it calls (retail inlines all of them here); algorithms unchanged.
 * GNU GPL version 3; see src/nw4c/LICENSE.txt and THIRD_PARTY.md.
 */
#include <preinclude.h>
#include <nw/gfx/gfx_SceneEnvironment.h>

namespace nw {
namespace gfx {

inline void SceneEnvironment::ResetFragmentLights()
{
    for (int i = 0; i < m_ActiveFragmentLightCount; ++i)
    {
        m_FragmentLights[i] = NULL;
    }
    m_ActiveFragmentLightCount = 0;
    m_FragmentLightsDirty = true;
}

inline void SceneEnvironment::ResetVertexLights()
{
    for (int i = 0; i < m_ActiveVertexLightCount; ++i)
    {
        m_VertexLights[i] = NULL;
    }
    m_ActiveVertexLightCount = 0;;
    m_VertexLightsDirty = true;
}

inline void SceneEnvironment::ResetHemiSphereLight()
{
    m_HemiSphereLight = NULL;
    m_HemiSphereLightDirty = true;
}

inline void SceneEnvironment::ResetAmbientLight()
{
    m_AmbientLight = NULL;
    m_AmbientLightDirty = true;
}

inline void SceneEnvironment::ResetFog()
{
    m_Fog = NULL;
    m_FogDirty =true;
}

inline void SceneEnvironment::ResetLightSet()
{
    m_LightSetIndex = -1;
}

void SceneEnvironment::Reset()
{
    this->ResetLightSet();
    this->ResetAmbientLight();
    this->ResetHemiSphereLight();
    this->ResetFragmentLights();
    this->ResetVertexLights();
    this->ResetFog();

    m_Camera = NULL;
    m_CameraIndex = -1;
}

}
}

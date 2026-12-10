/* SPDX-License-Identifier: GPL-3.0-only
 * NintendoWare4Ctr contributors; upstream sources/libraries/gfx/gfx_CameraViewUpdater.cpp
 * https://github.com/ctrdecomp/NintendoWare4Ctr/tree/15ddb5632db5a6f0d2f46e3827fc78df468684bd
 * Pinned commit: 15ddb5632db5a6f0d2f46e3827fc78df468684bd
 * Modified 2026-12-10: the three default vectors are the native static members
 * of CameraViewUpdater; the root runtime type keeps its address name like the
 * rest of the RuntimeTypeInfo family in game/runtime_type_initializers.h.
 * VIEW_TWIST is constant-initialized upstream and is not defined here.
 * GNU GPL version 3; see src/nw4c/LICENSE.txt and THIRD_PARTY.md.
 */
#include <preinclude.h>
#include "game/runtime_type_initializers.h"
#include <nw/ut/ut_RuntimeTypeInfo.h>
#include <nn/math/math_Vector3.h>
#include <nw/gfx/gfx_CameraViewUpdater.h>

/* [INFERENCE] CameraViewUpdater::typeInfo (upstream
 * NW_UT_RUNTIME_TYPEINFO_ROOT_DEFINITION): a root record with no parent. */
const nw::ut::internal::RuntimeTypeInfo data_002437c4(0);

namespace nw { namespace gfx {

const math::VEC3 CameraViewUpdater::VIEW_TARGET_POSITION = math::VEC3(0.0f, 0.0f, -1.0f);
const math::VEC3 CameraViewUpdater::VIEW_UPWARD_VECTOR = math::VEC3(0.0f, 1.0f, 0.0f);
const math::VEC3 CameraViewUpdater::VIEW_VIEW_ROTATE = math::VEC3(0.0f, 0.0f, 0.0f);

} }

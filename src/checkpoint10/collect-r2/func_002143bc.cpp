#include <preinclude.h>
#include <nw/gfx/gfx_SkeletalModel.h>
#include "game/runtime_type_initializers.h"

/* nw::gfx::SkeletalModel's runtime type descriptor (declared by NW_UT_RUNTIME_TYPEINFO
 * in the pinned upstream include/nw/gfx/gfx_SkeletalModel.h). The identity follows
 * from ut::DynamicCast<SkeletalModel*> in MeshRenderer::RenderSeparateDataShape
 * (0x00123e70, upstream gfx_MeshRenderer.cpp:115), whose type walk compares against
 * this object. Its parent data_00242e20 is the descriptor of the base class
 * [INFERENCE: nw::gfx::Model::s_TypeInfo]. */
const nw::ut::internal::RuntimeTypeInfo nw::gfx::SkeletalModel::s_TypeInfo(&data_00242e20);

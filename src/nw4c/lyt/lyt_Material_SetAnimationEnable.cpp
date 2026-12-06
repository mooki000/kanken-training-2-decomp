#include <preinclude.h>
#include <nw/lyt/lyt_Material.h>

namespace nw {
namespace lyt {

void Material::SetAnimationEnable(AnimTransform* pAnimTrans, bool bEnable)
{
    if (AnimationLink* pAnimLink = FindAnimationLink(pAnimTrans))
    {
        pAnimLink->SetEnable(bEnable);
    }
}

}
}

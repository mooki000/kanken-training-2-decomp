#include <preinclude.h>
#include <nw/lyt/lyt_Material.h>

namespace nw {
namespace lyt {

AlphaCompare *Material::GetAlphaComparePtr()
{
    u32 offset = m_MemCap.texMap * sizeof(TexMap)
               + m_MemCap.texSRT * sizeof(TexSRT)
               + m_MemCap.texCoordGen * sizeof(TexCoordGen);
    return reinterpret_cast<AlphaCompare *>(static_cast<u8 *>(m_pMem) + offset);
}

} // namespace lyt
} // namespace nw

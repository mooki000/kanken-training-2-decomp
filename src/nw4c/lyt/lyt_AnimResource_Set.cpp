/* SPDX-License-Identifier: GPL-3.0-only
 * Adapted from ctrdecomp/NintendoWare4Ctr sources/libraries/lyt/lyt_Animation.cpp
 * https://github.com/ctrdecomp/NintendoWare4Ctr/tree/15ddb5632db5a6f0d2f46e3827fc78df468684bd
 * Pinned commit: 15ddb5632db5a6f0d2f46e3827fc78df468684bd
 * Modified 2026-12-06: isolated AnimResource::Set definition with field resets inlined directly
 * instead of defining inline AnimResource::Init in the TU.
 * GNU GPL version 3; see src/nw4c/LICENSE.txt and THIRD_PARTY.md.
 */
#include <preinclude.h>
#include <nw/lyt/lyt_Common.h>
#include <nw/lyt/lyt_Animation.h>
#include <nw/lyt/lyt_Resources.h>
#include <nw/ut/ut_BinaryFileFormat.h>

namespace nw {
namespace lyt {

void AnimResource::Set(const void* anmResBuf)
{
    m_pFileHeader = NULL;
    m_pResBlock = NULL;
    m_pTagBlock = NULL;
    m_pShareBlock = NULL;
    const ut::BinaryFileHeader* const pFileHeader = static_cast<const ut::BinaryFileHeader*>(anmResBuf);
    if (!ut::IsValidBinaryFile(pFileHeader, res::FILESIGNATURE_CLAN, res::BinaryFileFormatVersion))
    {
        return;
    }
    m_pFileHeader = pFileHeader;
    const ut::BinaryBlockHeader* pDataBlockHead = internal::ConvertOffsToPtr<ut::BinaryBlockHeader>(
        pFileHeader, pFileHeader->headerSize);
    for (int i = 0; i < pFileHeader->dataBlocks; ++i)
    {
        SigWord kind = pDataBlockHead->kind;
        switch (kind)
        {
        case res::DATABLOCKKIND_PANEANIMTAG:
            m_pTagBlock = static_cast<const res::AnimationTagBlock*>(static_cast<const void*>(pDataBlockHead));
            break;
        case res::DATABLOCKKIND_PANEANIMSHARE:
            m_pShareBlock = static_cast<const res::AnimationShareBlock*>(static_cast<const void*>(pDataBlockHead));
            break;
        case res::DATABLOCKKIND_PANEANIMINFO:
            m_pResBlock = static_cast<const res::AnimationBlock*>(static_cast<const void*>(pDataBlockHead));
            break;
        }
        pDataBlockHead = internal::ConvertOffsToPtr<ut::BinaryBlockHeader>(
            pDataBlockHead, pDataBlockHead->size);
    }
}

}
}

/* SPDX-License-Identifier: GPL-3.0-only
 * Adapted from NintendoWare4Ctr sources/libraries/lyt/lyt_Window.cpp at pinned commit
 * 15ddb5632db5a6f0d2f46e3827fc78df468684bd.
 * Modified 2026-12-07: isolate frame cleanup in file-local templates.
 * GNU GPL version 3; see src/nw4c/LICENSE.txt.
 */
#define NW_RELEASE
#include <preinclude.h>
#include <nw/lyt/lyt_Window.h>
#include <nw/lyt/lyt_Layout.h>
#include <nw/lyt/lyt_Material.h>

namespace nw {
namespace lyt {
namespace {

/* [INFERENCE] Inlined equivalent of Window::Frame::~Frame() and
 * Layout::DeleteArray<Window::Frame> so ARMCC 5.04 inlines the frame cleanup
 * identically without emitting an unreferenced external Frame::~Frame() section. */
template<typename Frame>
void DestroyFrame(Frame* frame)
{
    if (frame->pMaterial && !frame->pMaterial->IsUserAllocated())
    {
        Layout::DeleteObj(frame->pMaterial);
    }
    frame->pMaterial = NULL;
}

template<typename T>
void DeleteFrames(T objAry[], u32 num)
{
    if (objAry)
    {
        for (u32 i = 0; i < num; ++i)
        {
            DestroyFrame(&objAry[i]);
        }
        Layout::FreeMemory(objAry);
    }
}

} // namespace

Window::~Window()
{
    DeleteFrames(m_Frames, m_FrameNum);
    if (m_pMaterial && !m_pMaterial->IsUserAllocated())
    {
        Layout::DeleteObj(m_pMaterial);
        m_pMaterial = NULL;
    }
    m_Content.texCoordAry.Free();
}

} // namespace lyt
} // namespace nw

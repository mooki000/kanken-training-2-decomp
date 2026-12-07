/* SPDX-License-Identifier: GPL-3.0-only
 * NintendoWare4Ctr contributors; upstream include/nw/lyt/lyt_Pane.h
 * https://github.com/ctrdecomp/NintendoWare4Ctr/tree/15ddb5632db5a6f0d2f46e3827fc78df468684bd
 * Pinned commit: 15ddb5632db5a6f0d2f46e3827fc78df468684bd
 * Modified 2026-10-20: normalize standalone includes and recover the target's
 * byte-cursor MakeUniformDataSelf slot and cast-free command traversal declaration.
 * Modified 2026-12-07: reconcile all four BasePosition accessors
 * (GetBasePositionH/V, SetBasePositionH/V) to mask the low nibble (0x0f) and
 * preserve the high nibble (0xf0) when prior low nibble is in 0..8 and input
 * value is in 0..2 ([INFERENCE] target NW4C 3.7.5 layout evidenced by
 * func_0015e830 and func_001803d0; out-of-range inputs are not re-masked to
 * preserve matching codegen), and add SetVisibleRaw(int) compatibility helper
 * for C int-typed active wrappers.
 * GNU GPL version 3; see LICENSE.txt.
 */
#pragma once

#include <cstddef>

#include "../ut/ut_LinkList.h"
#include "../ut/ut_Rect.h"
#include "../ut/ut_RuntimeTypeInfo.h"
#include "lyt_Common.h"
#include "lyt_Resources.h"
#include "lyt_Types.h"

struct LayoutDrawInfo;
struct LayoutRenderContext;

namespace nw {
namespace lyt {
namespace internal {

class PaneBase
{
public:
    PaneBase();
    virtual ~PaneBase();
public:
    ut::LinkListNode m_Link;
};

} // namespace internal

class AnimTransform;
class AnimationLin;
class AnimResource;
class Material;
class DrawInfo;
class Pane;

typedef ut::LinkList<Pane, offsetof(internal::PaneBase, m_Link)> PaneList;

class Pane : public internal::PaneBase
{
public:
    NW_UT_RUNTIME_TYPEINFO;

    Pane();
    Pane(const res::Pane* pBlock);
    virtual ~Pane();

    const char* GetName()     const { return m_Name; }
    const char* GetUserData() const { return m_UserData; }

    void SetName(const char* name);
    void SetUserData(const char* userData);

    bool IsInfluencedAlpha() const { return internal::TestBit(m_Flag, PANEFLAG_INFLUENCEDALPHA); }
    void SetInfluencedAlpha(bool bAlpha) { internal::SetBit(&m_Flag, PANEFLAG_INFLUENCEDALPHA, bAlpha); }

    bool IsLocationAdjust() const { return internal::TestBit(m_Flag, PANEFLAG_LOCATIONADJUST); }
    void SetLocationAdjust(bool bAdjust)
    {
        internal::SetBit(&m_Flag, PANEFLAG_LOCATIONADJUST, bAdjust);
        this->SetMtxDirty();
    }

    const math::VEC3& GetTranslate() const { return m_Translate; }
    void SetTranslate(const math::VEC3& value)
    {
        m_Translate = value;
        this->SetMtxDirty();
    }
    void SetTranslate(const math::VEC2& value)
    {
        SetTranslate(math::VEC3(value.x, value.y, 0.f));
    }

    const math::VEC3& GetRotate() const { return m_Rotate; }
    void SetRotate(const math::VEC3& value)
    {
        m_Rotate = value;
        this->SetMtxDirty();
    }

    const math::VEC2& GetScale() const { return m_Scale; }
    void SetScale(const math::VEC2& value)
    {
        m_Scale = value;
        this->SetMtxDirty();
    }

    const Size& GetSize() const { return m_Size; }
    void SetSize(const Size& value) { m_Size = value; }

    /* Target NW4C 3.7.5: low nibble (0x0f) holds the 3x3 horizontal/vertical base
     * position (0..8) while high nibble (0xf0) holds parent origin flags. Setters
     * preserve the high nibble for valid 0..2 inputs when the prior low nibble is
     * in 0..8 (out-of-range inputs are not re-masked so matched original
     * instructions in func_0015e830 are preserved). */
    u8 GetBasePositionH() const { return internal::GetHorizontalPosition(m_BasePosition & 0x0f); }
    void SetBasePositionH(u32 val)
    {
        u8 text = m_BasePosition;
        u8 low = text & 0x0f;
        u32 high = text & 0xf0;
        m_BasePosition = static_cast<u8>(high | ((low / HORIZONTALPOSITION_MAX) * HORIZONTALPOSITION_MAX + val));
    }

    u8 GetBasePositionV() const { return internal::GetVerticalPosition(m_BasePosition & 0x0f); }
    static inline u32 replace_v(const u8 &position, u32 value)
    {
        return position % 3 + value * 3;
    }
    void SetBasePositionV(u32 val)
    {
        u8 text = m_BasePosition;
        u8 low = text & 0x0f;
        u32 high = text & 0xf0;
        m_BasePosition = static_cast<u8>(high | replace_v(low, val));
    }

    const math::MTX34& GetMtx() const { return m_Mtx; }
    void SetMtx(const math::MTX34& mtx)
    {
        m_Mtx = mtx;
        m_Flag = internal::SetBit(m_Flag, PANEFLAG_USERMTX, true);
    }
    bool IsUserMtx() { return internal::TestBit(m_Flag, PANEFLAG_USERMTX); }
    void ResetMtx() { m_Flag = internal::SetBit(m_Flag, PANEFLAG_USERMTX, false); }

    const math::MTX34& GetGlobalMtx() const { return m_GlbMtx; }
    void SetGlobalMtx(const math::MTX34& mtx)
    {
        m_GlbMtx = mtx;
        m_Flag = internal::SetBit(m_Flag, PANEFLAG_USERGLOBALMTX, true);
    }
    bool IsUserGlobalMtx() { return internal::TestBit(m_Flag, PANEFLAG_USERGLOBALMTX); }
    void ResetGlobalMtx() { m_Flag = internal::SetBit(m_Flag, PANEFLAG_USERGLOBALMTX, false); }

    const ut::Rect GetPaneRect() const;

    virtual const ut::Color8 GetVtxColor(u32 idx) const;
    virtual void SetVtxColor(u32 idx, ut::Color8 value);

    u8 GetAlpha()      const { return m_Alpha; }
    void SetAlpha(u8 alpha) { m_Alpha = alpha; }
    u8 GetGlobalAlpha() const { return m_GlbAlpha; }
    void SetGlobalAlpha(u8 alpha) { m_GlbAlpha = alpha; }

    f32 GetSRTElement(u32 idx) const
    {
        const f32* srtAry = &m_Translate.x;
        return srtAry[idx];
    }
    void SetSRTElement(u32 idx, f32 value)
    {
        f32* srtAry = &m_Translate.x;
        srtAry[idx] = value;
        if (idx < ANIMTARGET_PANE_SIZEW)
        {
            this->SetMtxDirty();
        }
    }

    virtual u8   GetColorElement(u32 idx) const;
    virtual void SetColorElement(u32 idx, u8 value);

    virtual u8   GetVtxColorElement(u32 idx) const;
    virtual void SetVtxColorElement(u32 idx, u8 value);

    Material* GetMaterial() const;
    virtual u8        GetMaterialNum() const;
    virtual Material* GetMaterial(u32 idx) const;

    u16 GetExtUserDataNum() const;
    const ExtUserData* GetExtUserDataArray() const;
    const ExtUserData* FindExtUserDataByName(const char* name);

    Pane* GetParent() const { return m_pParent; }

    Pane* GetFirstChild() const
    {
        const PaneList& list = this->GetChildList();
        if (!list.IsEmpty())
        {
            return const_cast<Pane*>(&list.front());
        }
        return NULL;
    }

    Pane* GetNextChild(const Pane* pChild) const
    {
        const PaneList& list = this->GetChildList();
        return const_cast<Pane*>(list.GetNext(pChild));
    }

    const PaneList& GetChildList() const { return m_ChildList; }
    PaneList& GetChildList() { return m_ChildList; }

    void AppendChild(Pane* pChild);
    void PrependChild(Pane* pChild);
    void InsertChild(Pane* pNext, Pane* pChild);
    void InsertChild(PaneList::iterator next, Pane* pChild);
    void RemoveChild(Pane* pChild);

    virtual Pane* FindPaneByName(const char* findName, bool bRecursive = true);
    virtual Material* FindMaterialByName(const char* findName, bool bRecursive = true);
    virtual void Animate(u32 option);
    virtual void AnimateSelf(u32 option);

    const AnimationList& GetAnimationList() const { return m_AnimList; }
    AnimationList& GetAnimationList() { return m_AnimList; }

    virtual void BindAnimation(AnimTransform* pAnimTrans, bool bRecursive = true, bool bDisable = false);
    virtual void UnbindAnimation(AnimTransform* pAnimTrans, bool bRecursive = true);
    virtual void UnbindAllAnimation(bool bRecursive = true);
    virtual void UnbindAnimationSelf(AnimTransform* pAnimTrans);
    void AddAnimationLink(AnimationLink* pAnimationLink);
    virtual AnimationLink* FindAnimationLinkSelf(AnimTransform* pAnimTrans);
    virtual AnimationLink* FindAnimationLinkSelf(const AnimResource& animRes);
    virtual void SetAnimationEnable(AnimTransform* pAnimTrans, bool bEnable, bool bRecursive = true);
    virtual void SetAnimationEnable(const AnimResource& animRes, bool bEnable, bool bRecursive = true);

    bool IsVisible() const { return internal::TestBit(m_Flag, PANEFLAG_VISIBLE); }
    void SetVisible(bool bVisible) { internal::SetBit(&m_Flag, PANEFLAG_VISIBLE, bVisible); }
    /* [INFERENCE] Compatibility setter for existing C int-typed active wrappers
     * (func_0015e948/func_0015e954). ORIGINAL BUG: under the preserved int active
     * signature, values outside {0, 1} are ORed into m_Flag without masking to bit 0. */
    void SetVisibleRaw(int active) { m_Flag = static_cast<u8>((m_Flag & 0xfe) | active); }

    virtual void CalculateMtx(const DrawInfo& drawInfo);

    bool IsUserAllocated() const { return internal::TestBit(m_Flag, PANEFLAG_USERALLOCATED); }
    void SetUserAllocated() { internal::SetBit(&m_Flag, PANEFLAG_USERALLOCATED, true); }
    void SetExtUserDataList(const res::ExtUserDataList* pBlock) { m_pExtUserDataList = pBlock; }

    virtual void Draw(const DrawInfo& drawInfo);
    virtual void DrawSelf(const DrawInfo& drawInfo);
    unsigned char* DrawCommands(unsigned char* cursor, ::LayoutDrawInfo* info,
                                ::LayoutRenderContext* renderer);

    void MakeUniformData(DrawInfo* pDrawInfo, Drawer* pDrawer) const;
    /* Original native Pane vtable anchors put this target-version endpoint at
     * +0x68. Public Draw/DrawSelf remain distinct, unmodified void APIs. */
    virtual unsigned char* MakeUniformDataSelf(unsigned char* cursor,
        ::LayoutDrawInfo* info, ::LayoutRenderContext* renderer) const;

    void SetMtxDirty() { this->SetMtxCondition(MTXCONDITION_DIRTY); }

protected:
    virtual void LoadMtx(const DrawInfo& drawInfo);
    const math::VEC2 GetVtxPos() const;

    MtxCondition GetMtxCondition() const
    {
        return static_cast<MtxCondition>(internal::GetBits(m_Flag, PANEFLAG_MTXCONDITION, PANEFLAG_MTXCONDITION_LENGTH));
    }
    void SetMtxCondition(MtxCondition mtxCondition)
    {
        m_Flag = internal::SetBits(m_Flag, PANEFLAG_MTXCONDITION, PANEFLAG_MTXCONDITION_LENGTH, static_cast<u8>(mtxCondition));
    }

    void Init();

protected:
    Pane* m_pParent;
    PaneList m_ChildList;
    AnimationList m_AnimList;
    math::VEC3 m_Translate;
    math::VEC3 m_Rotate;
    math::VEC2 m_Scale;
    Size m_Size;
    math::MTX34 m_Mtx;
    math::MTX34 m_GlbMtx;
    const res::ExtUserDataList* m_pExtUserDataList;
    u8 m_Alpha;
    u8 m_GlbAlpha;
    u8 m_BasePosition;
    u8 m_Flag;
    char m_Name[ResourceNameStrMax + 1];
    char m_UserData[UserDataStrMax + 1];

private:
    Pane(const Pane& other);
    Pane& operator=(const Pane& other);
};

} // namespace lyt
} // namespace nw


/* SPDX-License-Identifier: GPL-3.0-only
 * NintendoWare4Ctr contributors; upstream sources/libraries/font/font_TextWriterBase.cpp
 * https://github.com/ctrdecomp/NintendoWare4Ctr/tree/15ddb5632db5a6f0d2f46e3827fc78df468684bd
 * Pinned commit: 15ddb5632db5a6f0d2f46e3827fc78df468684bd
 * Modified 2026-12-07: select the wchar_t rectangle routine; spell out min/max with the
 * observed equality and unordered behavior.
 * GNU GPL version 3; see src/nw4c/LICENSE.txt and THIRD_PARTY.md.
 */
#include <preinclude.h>
#include <nw/font/font_WideTextWriter.h>
#include <nw/ut/ut_Rect.h>
namespace nw { namespace font {
static inline float min_bound(float a, float b) { return a <= b ? a : b; }
static inline float max_bound(float a, float b) { return a >= b ? a : b; }

/* The original executes one iteration even when length is zero. */
template<>
void TextWriterBase<wchar_t>::CalcStringRectImpl(ut::Rect* pRect,StreamType str,int length)
{
    const StreamType end = str + length;
    int remain = length;
    StreamType pos = str;

    pRect->left     = 0;
    pRect->right    = 0;
    pRect->top      = 0;
    pRect->bottom   = 0;

    SetCursor(0, 0);

    do {
        ut::Rect rect;
        this->CalcLineRectImpl(&rect, &pos, remain);
        remain   = (end - pos);

        pRect->left     = min_bound(pRect->left,      rect.left);
        pRect->top      = min_bound(pRect->top,       rect.top);
        pRect->right    = max_bound(pRect->right,     rect.right);
        pRect->bottom   = max_bound(pRect->bottom,    rect.bottom);
    } while (remain > 0);
}
}}

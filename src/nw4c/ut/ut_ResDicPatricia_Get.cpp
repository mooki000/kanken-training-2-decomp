/* SPDX-License-Identifier: GPL-3.0-only
 * Adapted from ctrdecomp/NintendoWare4Ctr (pinned commit 15ddb5632db5a6f0d2f46e3827fc78df468684bd).
 * See src/nw4c/LICENSE.txt and THIRD_PARTY.md.
 */
#define NW_RELEASE
#include <preinclude.h>
#include <cstring>
#include <nw/ut/ut_ResDictionary.h>

namespace nw { namespace ut {

ResDicPatriciaData::ResDicNodeData *ResDicPatricia::Get(const char *s, size_t len) const
{
    const ResDicPatriciaData *dic = ptr();
    const ResDicPatriciaData::ResDicNodeData *p = &dic->data[0];
    const ResDicPatriciaData::ResDicNodeData *x = &dic->data[p->idxLeft];

    while (p->ref > x->ref) {
        p = x;
        u32 idx = x->ref >> 3;
        u32 bit = x->ref & 7;
        u32 c = (idx < len) ? ((s[idx] >> bit) & 1) : 0;
        if (c != 0) {
            x = &dic->data[x->idxRight];
        } else {
            x = &dic->data[x->idxLeft];
        }
    }

    if (x->ofsString == 0) {
        return NULL;
    }
    if (std::strcmp(s, x->ofsString.to_ptr<char>()) == 0) {
        return const_cast<ResDicPatriciaData::ResDicNodeData *>(x);
    }
    return NULL;
}

} }

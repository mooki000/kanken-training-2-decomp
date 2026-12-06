/* SPDX-License-Identifier: GPL-3.0-only
 * Adapted from ctrdecomp/NintendoWare4Ctr (pinned commit 15ddb5632db5a6f0d2f46e3827fc78df468684bd).
 * See src/nw4c/LICENSE.txt and THIRD_PARTY.md.
 */
#define NW_RELEASE
#include <preinclude.h>
#include <nw/snd/snd_BankFile.h>
using namespace nw::snd::internal;
extern "C" const BankFile::Instrument *func_001f44bc(const BankFile::InfoBlockBody *self, u32 programNo)
{
    const Util::ReferenceTable *refTable = static_cast<const Util::ReferenceTable *>(
        nw::ut::AddOffsetToPtr(self, self->toInstrumentReferenceTable.offset));
    const Util::Reference &ref = refTable->item[programNo];
    switch (ref.typeId) {
    case 0x5900:
        return static_cast<const BankFile::Instrument *>(refTable->GetReferedItem(programNo));
    case 0x5903:
        return NULL;
    default:
        return NULL;
    }
}

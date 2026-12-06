/* SPDX-License-Identifier: GPL-3.0-only
 * Adapted from ctrdecomp/NintendoWare4Ctr (pinned commit 15ddb5632db5a6f0d2f46e3827fc78df468684bd).
 * See src/nw4c/LICENSE.txt and THIRD_PARTY.md.
 */
#define NW_RELEASE
#include <preinclude.h>
#include <nw/snd/snd_BankFile.h>

namespace nw { namespace snd { namespace internal {

const BankFile::Instrument *BankFile::InfoBlockBody::GetInstrument(int programNo) const
{
    const Util::ReferenceTable *refTable = static_cast<const Util::ReferenceTable *>(
        nw::ut::AddOffsetToPtr(this, this->toInstrumentReferenceTable.offset));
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

} } }

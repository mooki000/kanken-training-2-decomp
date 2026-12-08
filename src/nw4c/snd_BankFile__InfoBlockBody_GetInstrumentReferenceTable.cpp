/* SPDX-License-Identifier: GPL-3.0-only
 * Defines a member declared in NintendoWare4Ctr upstream include/nw/snd/snd_BankFile.h (struct BankFile::InfoBlockBody)
 * https://github.com/ctrdecomp/NintendoWare4Ctr/tree/15ddb5632db5a6f0d2f46e3827fc78df468684bd
 * Pinned commit: 15ddb5632db5a6f0d2f46e3827fc78df468684bd
 * The pinned commit has no definition of this member. Written for this project 2026-12-07 from the
 * original's behaviour at 0x001f4500, in the form of the upstream WaveSoundFile::InfoBlockBody
 * reference-table getters; replaces the accepted C provider. GNU GPL v3; see LICENSE.txt.
 */
#include <preinclude.h>
#include <nw/snd/snd_BankFile.h>

namespace nw {
namespace snd {
namespace internal {

const Util::ReferenceTable& BankFile::InfoBlockBody::GetInstrumentReferenceTable() const
{
    return *reinterpret_cast<const Util::ReferenceTable*>(ut::AddOffsetToPtr(this, toInstrumentReferenceTable.offset));
}

} // namespace internal
} // namespace snd
} // namespace nw

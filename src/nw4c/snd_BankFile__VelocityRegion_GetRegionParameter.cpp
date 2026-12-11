/* SPDX-License-Identifier: GPL-3.0-only
 * Defines a member declared in NintendoWare4Ctr upstream include/nw/snd/snd_BankFile.h (struct BankFile::VelocityRegion)
 * https://github.com/ctrdecomp/NintendoWare4Ctr/tree/15ddb5632db5a6f0d2f46e3827fc78df468684bd
 * Pinned commit: 15ddb5632db5a6f0d2f46e3827fc78df468684bd
 * The pinned commit has no definition of this member. Written for this project 2026-12-07 from the
 * original's behaviour at 0x001f45c8: the option word 0x21f (bits 0-4 and 9) marks the fixed
 * RegionParameter record that follows it; replaces the accepted C provider. GNU GPL v3; see
 * LICENSE.txt.
 */
#include <preinclude.h>
#include <nw/snd/snd_BankFile.h>

namespace nw {
namespace snd {
namespace internal {

const BankFile::RegionParameter* BankFile::VelocityRegion::GetRegionParameter() const
{
    if (optionParameter.bitFlag != 0x21f)
    {
        return NULL;
    }
    return reinterpret_cast<const RegionParameter*>(ut::AddOffsetToPtr(&optionParameter, sizeof(Util::BitFlag)));
}

} // namespace internal
} // namespace snd
} // namespace nw

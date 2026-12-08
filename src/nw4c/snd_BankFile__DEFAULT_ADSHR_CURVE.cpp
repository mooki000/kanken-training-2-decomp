/* SPDX-License-Identifier: GPL-3.0-only
 * Defines a member declared in the project's include/nw/snd/snd_BankFile.h (NintendoWare4Ctr
 * upstream header at https://github.com/ctrdecomp/NintendoWare4Ctr/tree/15ddb5632db5a6f0d2f46e3827fc78df468684bd,
 * pinned commit 15ddb5632db5a6f0d2f46e3827fc78df468684bd, extended 2026-12-07 with this member).
 * The pinned commit has no BankFile default envelope. Written for this project 2026-12-07 from
 * the original's behaviour: the shared envelope (127, 127, 127, 127, 127) returned by
 * BankFile::VelocityRegion::GetAdshrCurve is retail object 0x002437f8, constructed by the
 * credited initializer 0x00210900. [INFERENCE] spelling. GNU GPL v3; see LICENSE.txt.
 */
#include <preinclude.h>
#include <nw/snd/snd_BankFile.h>

namespace nw {
namespace snd {
namespace internal {

const AdshrCurve BankFile::DEFAULT_ADSHR_CURVE(127, 127, 127, 127, 127);

} // namespace internal
} // namespace snd
} // namespace nw

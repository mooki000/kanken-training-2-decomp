/* SPDX-License-Identifier: GPL-3.0-only
 * NintendoWare4Ctr contributors; upstream include/nw/snd/snd_Bank.h
 * https://github.com/ctrdecomp/NintendoWare4Ctr/tree/15ddb5632db5a6f0d2f46e3827fc78df468684bd
 * Pinned commit: 15ddb5632db5a6f0d2f46e3827fc78df468684bd
 * Modified 2026-12-12: Bank lifetime functions only. GNU GPL version 3;
 * see src/nw4c/LICENSE.txt and THIRD_PARTY.md.
 */
#include <preinclude.h>
#include <nw/snd/snd_Bank.h>

namespace nw {
namespace snd {
namespace internal {
namespace driver {

// [INFERENCE] Tool-driven placement: the pin defines both empty bodies in the
// class. Keep them out of line for the two folded calls surrounding Bank::NoteOn
// in the archive player's callback. Neither body has a separate retail entry.
Bank::Bank() {}
Bank::~Bank() {}

} // namespace driver
} // namespace internal
} // namespace snd
} // namespace nw

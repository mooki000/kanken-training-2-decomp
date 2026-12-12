# Known issues — `c061-calendar-bank`

## Scope and selection

Two new functions, 532 bytes. No changes to accepted sources, headers, compiler profiles,
linker rules or the data ledger. The base is sequence 44 (`c050-snd-sequence-model-r3`).
Select `armlink5-inline-branchnop-v20` and `anonymous-string-records-v1` as on that base.
Neither addition supplies a removed helper, layout override or new address binding.
`config/names.json` updates the two existing identities from `unmatched_function` to
`function` with source evidence. The calendar name remains descriptive, not a new C symbol.

| Function | Bytes | Profile | Source | Review |
|---|---:|---|---|---|
| `func_001699b8` | 416 | game | `src/game/user/user_save_find_calendar_day.c` | QUALIFIED: date packing, index lifetime, retained flags |
| `func_001f4634` | 116 | middleware | `src/nw4c/snd_BankFile__VelocityRegion_GetPitch.cpp` | QUALIFIED: native const member, packed slot, unchecked extent |

## Study calendar

The existing C declaration is `int func_001699b8(void)` in `game/notification.h`.
The working payload has 180 entries; each has its own flags byte and signed day key.
A nonpositive `history_enabled` returns index 0 without getting the time or writing a key.
`func_001dc0a4` caches the returned index. The exam, training, My Kanken, ability and practice
markers (`001dc180`, `001dc1ac`, `001dc1d8`, `001dc204`, `001dc8e0`) OR 2, 4, 8, 1 and 16
respectively into that slot. A marker called while disabled would still mark slot 0. This
is conditional, not evidence that a disabled profile can trigger the path in normal use.

[INFERENCE] The clock is sampled once. The file-local packed-date helper, YYYYMMDD
intermediate and division back into year/month/day describe the calculation, not an original
helper identity or an epoch. The stored key is the result of `func_00183070`, not YYYYMMDD.
A match wins before any zero-key claim. On a full miss the first strict minimum below
999999999 wins; ties keep the earlier entry. Index 0 is the fallback if no key is smaller.

**ORIGINAL BUG:** claiming an empty entry or replacing the least key writes only the day.
`func_001dc100` can therefore return old flags under a new day. With a full table and only
the evicted entry's exam bit set, marking training after replacement yields 6, not 4,
if the payload survives between calls. No claim about persistence after loading another save.

## Sound bank pitch

The existing reader `func_001f1b64` calls the declared native
`nw::snd::internal::BankFile::VelocityRegion::GetPitch() const` at `0x001f1ca4` when
there is no fixed region record. Its `f32` result goes to `VelocityRegionInfo::pitch`.
The upstream declaration, pinned NintendoWare revision, license and modification notice are
in the new unit. C++ contracts require manual review, not just the C interface audit.

[INFERENCE] Option 3 is pitch. As in `Util::BitFlag::GetValueF32`, `GetTrueCount` returns
zero for an unset bit; when present, its one-based rank locates an `ut::ResF32` after the
flag word. A missing option yields 1.0f. The reference, non-const bit number, byte offset
and value locals are output-shaping; using the convenience getter directly did not reproduce
the function. These locals participate in the lookup. No new model of the flag record.

**ORIGINAL BUG:** if bit 3 is present in a truncated bank, the slot can extend beyond the
file. The getter performs no bounds check. The reader and its compiler helper earn no new
credit. This proof does not cover the independent range/index layout of `001f4408` or
`001f46d0`; neither held function is part of this checkpoint.

## Review and test coverage

The calendar came from Gemini 4 Neon with GPT-6.3 Astra work on its lifetime contract.
The pitch implementation came from Astra. Two independent blind Astra reviewers
(OpenAI) passed both with qualifications. Their reviews are single-family for the Astra
work under the [reviewer-family ruling](rulings/2026-10-17-reviewer-model-family.md)
and [December 12 amendment](rulings/2026-12-07-claude-opus-subagents.md).

The protected suite reports 1,396 tests, two skips and no failed modules. Its summary
does not identify the skipped tests or their reasons. The calendar evidence does not
establish persistence across a reload or the historical boundary of the date helper.

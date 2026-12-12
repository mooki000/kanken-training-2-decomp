# Archive, input and user-interface contracts — c063-archive-input-r2

Ten additional functions (6,192 bytes). Four moves retain their original addresses and
credit. The other already-counted rows in review are revised implementations, unchanged
co-owners and callers of removed helpers. They are not additional matches. No static
storage, table, inferred helper or externally implemented routine inherits credit.

## Resource ownership

- `001900ac` and `00186598` share the worker's `WorkQueue`, including the two-word
  signal at +0x1018, pause word at +0x1020 and signed read/write fields. The tail
  symbol denotes an interior address, not another object. Each command has a
  pointer-width result followed by five arguments. The C flexible array and C++
  prefix do not assert the complete BSS allocation. [INFERENCE] Logical ring size,
  pause semantics, handle tags, read/poll signatures and mode domain. **ORIGINAL BUG:**
  the switches do not establish a result for modes outside 0..2. Commit still clears
  pause even if the queue is disabled, empty or already active. This is not a
  verification of thread safety.
- **ORIGINAL BUG:** [INFERENCE] If the TOC is full or submission returns a
  null job, operation 2 publishes no new result. The poll still reads the slot
  without checking the submitted flag. Retirement clears only the operation;
  `001865ec` supplies new inputs but leaves the result at +8 alone. When the
  ring wraps, a failed request for B can therefore poll A's old entry even in
  mode 2. A zero result looks up id 0, and a previous operation of another
  kind may have left a different payload. No claim that normal use exhausts
  the table, that a stale pointer remains live, or that a crash was observed.
- `0016ba0c`: native wide ARC lookup. Directory operations `0016b76c`, `0016b80c`,
  `0016b860` and the start-address getter `001ccff8` move to the native ARC types;
  the getter retains its SDK profile. The directory has separate start, cursor and end
  fields. The returned entry places its wide name before the Boolean. Do not infer the
  order from a different library version. The archive, file and directory types are not
  interchangeable. Keep the notices for the supplied NW4C sources.
- **ORIGINAL BUG:** a terminal dot child can cause a retry at the parent end before the
  next bounds check. Narrow `tolower` on wide units is not Unicode case folding; an
  unsigned-byte input domain, proper FST alignment and in-range input are not proved.
  [INFERENCE] Comparison cursors, inline byte conversion, separate filters, subtree
  check and offset-first getter reflect code generation. No binding for a numeric
  overload or a different comparison routine. The recursive user `0016b6a4` remains
  held; neither it nor `001cd070`/`001cdb10` is credited by this change.

## Input, display and user state

- `001dfe88`: handwriting layer 2, states 9..17. Initial and requested practice,
  dialog and result entry, and handled vs unhandled actions have distinct write orders.
  The scene discards the normalized setter result. [INFERENCE] Eight instruction
  substitutions witness short panel operations (minimum, selection, input enable and
  flag +0x94), twice each, not historical calls. Only the last needs a new model.
  Refresh `001690a8` shares the panel contract. **ORIGINAL BUG:** unchecked practice
  lookup, indices and text, including the terminator past `text[128]` after a full
  0x100-byte copy. Reachability of invalid inputs is not established.
- `001ae75c`, `001ae9e4`: the selection receiver has 25 cell allocations and 12
  snapshots, not the menu's 54 widget slots. The radar writer and exam pending state
  agree on the previous-hover field. Hide all cells even for category -1, retaining
  the other state on that path. **ORIGINAL BUG:** no further category bounds guard.
  Release reloads the cell for clearing but frees the saved pointer. [INFERENCE] The
  two erased cleanups do not establish a nontrivial pointer-state destructor. Keep
  bottom-tested loops, the redundant cell check and the distinct bulk operations.
- `0014992c` returns the drawing receiver to its guarded getter. The six-float pad,
  two points, sample buffer and status do not enlarge the receiver. [INFERENCE] Point
  roles, preset relationship and surface parameters. A removed registration expression
  does not establish a stored callback. The extern preset block at `002181c0` is an
  address view. Its +0x40 float triplet coincides with `001eb1cc`'s compiler-emitted
  scale constants. The reserved prefix includes `00181994`'s three constants at +0x34.
  The mask fields begin at +0x4c. Do not assign the block a second storage definition
  or count the constants twice. No claim for a sample encoder or a display body.
- `001050d8` keeps both lookups, borrowed source, decoded or raw extent and owned event
  buffer distinct. The type-3 slot has a common prefix, not pane/material pointers in
  its tail. Recheck wrap before teardown, pool decrement and release. [INFERENCE]
  Factory arguments, pool classification, flags and operation results. **ORIGINAL BUG:**
  header/span, allocation and slot availability unchecked; failed setup advances.
- `001c3a0c`, `001c3c50`, `001c3ac0`: five pointers to separately allocated targets,
  not embedded objects. The scene borrows geometry at +0x23c. Preserve the unchecked
  writer index and conditional text copy. Event release reloads the slot, tolerates
  replacement or null, and resets only position and event pointers, not value/text or
  ownership. [INFERENCE] Registration refers to a complete destructor at `001c41a0`;
  its other path and removed site are unresolved. No body, alternate destructor,
  guard, heap object or table credit.
- `0017418c`: [INFERENCE] twelve-bit mask from the working save's target grade, using
  the same short access as `00174470`. Passing the bit through two helpers matters to
  output. This corrects the declaration note, not the save format.

C++ argument compatibility, erased calls and historical signatures require manual
review beyond the automated C interface comparison. Exact spans cannot establish
runtime reachability, historical source boundaries, or standalone relinkability.

## Review qualifications

Both independent reviews covered 92 functions, including 69 callers with removed
operations. The 133 substitutions account for local effects, not historical helper
names or boundaries. The nine diagnostics from these callers concern four existing
targets: floating-point argument placement or erased and adjacent registration
setup. They do not establish additional parameters. In particular, `00181588`
forwards a fourth word whose initialization the three setup windows do not establish.
Keep the inherited typed ItemPage dispatch and compiler scheduling barrier qualifications.
Empty calls and unchanged receiver addresses do not prove locking, registration at
exit, or a particular destructor sequence. `001c3c50` is a reset, not the uncredited
complete destructor. `001ae9e4` releases the snapshot owner, not an interior rectangle.

## Authorship

The candidate manifest records the original proposal and its integration where known.
Gemini Neon supplied the record panel pair. Astra continued Neon’s queue, resident load
and drawing-input work and assembled the shared contracts. The native ARC methods keep
their source attribution. See the [reviewer-family ruling](rulings/2026-10-17-reviewer-model-family.md)
and [December 12 amendment](rulings/2026-12-07-claude-opus-subagents.md).

# Text, display and command contracts — c064-text-display-commands

Fourteen additional functions (4,916 bytes). The validator and font query,
particle callback and five animation/display operations move without changing
credit. Rechecked callers, shared headers, earlier definitions in the same units,
inline providers, external callees and all static storage add no further bytes.

## Primitive streams and texture storage

- `001387f4` takes each index stream from the offset table, not a contiguous
  array. A temporary command cursor borrows that stream's cache. The setup bit is
  set after traversal even for an empty primitive. [INFERENCE] The table, storage,
  alignment and nonnegative byte count are caller obligations. The boolean is passed
  through. The signed return of the external `00140298` comes from its declaration;
  this caller ignores it. No additional global command cursor is introduced.
- `001431f0` borrows the base, last matching image and trailer on success. Failure
  clears all three. The one-case switch affects output; an `if` comparison differed
  at +0x92. ORIGINAL BUG: the rounded offset can put the binary header at the end
  of the buffer or leave it truncated. ORIGINAL BUG: a malformed chain may yield
  a null block that the caller dereferences. Neither case establishes reachability
  from a shipped resource. No extra validation or recovery was added.
- `001813a0` joins `00146678` in the middleware binary-format unit. [INFERENCE]
  The native declaration, not the small observed arguments, establishes the boolean
  result and 16-bit minimum count. The signature, endianness, revision and minimum
  size/count tests presume a readable header. They do not check the micro version
  or prove that a whole block chain fits. The mutable iterator can return null.
- `001db354` is a static query, not a method on the supplied buffer. Resolved fonts
  bypass the raw signature check; the raw path requires two blocks. The first TGLP
  payload supplies the sheet count for the texture-object array. [INFERENCE] Alignment,
  lifetime and block sizes are trusted. The query does not acquire or install memory;
  neither the separate installer at `001db318` nor the ownership of the caller changes.

## Text commands and initialization

- [INFERENCE] `001f153c` implements the existing `TextBox` virtual at slot 26 of
  the address point `00224370`. Follow `00196c04` and `00117ea8`: the cursor passes
  through visible children. An empty string, missing font or missing material returns
  the incoming cursor. Otherwise a pending vertex batch is flushed first. Bit 0
  suppresses regeneration, not submission. A dirty string overrides an already
  generated command. The later renderer test cannot make an earlier member call safe.
  Byte/word cursor conversion presumes aligned, writable, live storage with capacity;
  it proves neither exclusivity nor the lifetime of a borrowed renderer or buffer.
- `001cf6dc` lends the native writer the display buffer. Dirty text triggers reset,
  print and cleanup before clearing the dirty byte. The generation decision uses a
  fresh buffer read. Bit 3 and an available alternate select the command buffer.
  `001da0e0` clears the character count, generated state and command size, not the
  draw count. `00216670` copies the writer and propagates its final position.
  [INFERENCE] The wide-character ABI, C prefix and C++ writer correspondence,
  temporary lifetime and width return still need human review. The ordinary
  inline nops at setup +0x54 and writer +0x48 retain the inferred `00125b54`
  target. They do not prove which helper was erased.
- [INFERENCE] `0016637c` uses the native const Pane receiver. Geometry at +0x44
  is opaque in C, the native display buffer in C++. The 0x28-byte font header and
  44-byte character stride agree with the sizing calculation at `001da368`. This
  does not extend the separate 0x20-byte SDK reset copy. No claim of a recovered
  body for `001cf504`, `001da51c`, `002166cc` or `001cde44` follows from a call.
- `001cf7b0` now uses the same TextBox owner and virtual allocator as the renderer,
  not a second table with a word-format argument. [INFERENCE] The length is `u16`
  and flags `u8` under this interface. The held constructors do not establish the
  high argument bits or the initial position byte. For a defined incoming byte,
  255 yields 3 and every other value yields 4. The intermediate conversions matter;
  the code does not assume the byte is initialized or replace the updates with a
  constant. Neither colors nor material are reset. The allocation entry within
  `0019198c` and the nearby free entry acquire no new function credit.

## Handwriting grading and dictionary search

- `001df9d0` handles layer 3. The preceding controller enters state 18 with
  phase zero. A match without suppression selects success; the recorder receives
  the inverse failure flag. Suppression does not necessarily prevent counting an
  attempt. State 19 waits for feedback, then takes the layer 4 or layer 5 path.
  State 20 is a separate case, not a demonstrated successor to 19. Its position
  update still runs after the control-2 transition. Do not infer a body for layer 7.
- [INFERENCE] `+0x1bd` is signed; suppression at `+0x1bc` keeps the existing
  unsigned storage and is converted for the signed query. Observed zero/one writes
  do not establish behavior for arbitrary byte values. Verdict factoring, inverse
  failure and transition store order affect output, not historical method boundaries.
  ORIGINAL BUG: no check on the state index, set, page or selected item. An empty
  or absent table can return a null page; the set itself must be valid. The held
  comparison at `001b5214` is not a new body. Do not conflate the eight-unit
  grading buffer with the practice-copy bounds issue.
- `0016d6dc` and `001b7ff4` use one dictionary selection collection with ten
  handles, separate from the 32 display handles. The signed selection at +0x3c
  is read by both dictionary scenes. The options path disables the character
  panel at +0x134 through the existing removed setter, a byte store at +0x8c;
  [INFERENCE] the provider identity does not imply a historical standalone call.
  Keep the neighboring scalar-panel operation and the drawing-state query distinct.
- [INFERENCE] The secondary dictionary uses the loaded packed records, not a
  private table. The kanji scene has 450 halfword results and eight query units;
  seven inputs are read at most. The full path relies on an undisturbed zero in
  the eighth unit of the static scene, not an explicit eighth store. Input strings,
  record offsets, alignment, mode and panel state are trusted. Do not infer table
  or string ownership from this use, including the four-byte gap at `001b8234`.
- The first two query units are reused across the 5 by 3 grid, so stable results
  require immediate consumption or a copy. The `001eafa0` wrapper does not prove
  this for `001eafa4`. The helper tests against count **plus** offset and reads
  slot plus offset. Both uses start on page zero; no correctness claim for a
  nonzero offset or a resetting callback. For zero results `-1 / 15` truncates to
  zero. The first-slot argument and argument order are output-sensitive. The
  separate page refresh, `0016df0c`, is still external.

## Commands and graphics ownership

- `00174d9c` has two constructor entry spellings but one body. [INFERENCE]
  The two inline helper boundaries and nesting affect scheduling. Resource and
  kind convert from unsigned to signed halfwords, flags are cleared, +0x0a is
  not initialized. The position and option travel together in the group builder.
- `00117f2c` shares the allocator's two framebuffer slots and the declaration used
  by `001103e4`. Compare the opaque surface and renderbuffer by pointer identity
  only. Clear the surface before the contiguous metadata prefix; the separate
  nullable release checks and the prefix reset affect output. [INFERENCE]
  `002429f8` is inside the allocation system. Neither the producer nor the
  external removal routine has acquired credit.
- `00115f5c` and `001240c8` use the by-value mesh. Separate data and particles
  take different paths and indices. The material helper is output-sensitive.
  Keep the C dirty-state clear at `00130f04`; the vertex path uses the existing
  word cursor, not a new producer. A command-list length counts bytes; the
  cursor advances by that length shifted right two. The shared address at
  `00242fc8` still has inherited byte and word views, not a portable type proof.
  Require live aligned storage, capacity and valid nonnegative cache lengths.
- `001303a8` uses signed bone indices and native matrices. With a positive
  count *n*, Begin, Continuous and End consume `48*n + 16` bytes; End is
  unconditional. No inference of a guard for nonpositive counts. The direct
  dictionary spelling affects output. Indices, subtype and storage are assumed.
- [INFERENCE] `001401fc` uses two external cleanup slots taking the shape by
  value. The separate-data callback and the moved particle callback `001c7f1c`
  have distinct slots; the latter retains its prior credit. Unknown tags do
  not clear the setup flag. No table, new destructor or alternate C provider
  is credited. The supplied NintendoWare notices and licensing still apply.

## Deferred display and animation bindings

- `001e5738` constructs the radar widget used by the statistics panel. The
  bound display is reached through its event, not a substitute prefix. Keep
  the nullable return. [INFERENCE] The two unused callback positions are not
  independently typed, despite the active initializer and release overrides.
  The whole-alpha copy and getter affect scheduling. ORIGINAL BUG: the first
  alpha update tests the chart but the sixteen-element color loop assumes it
  exists. No claim that a failed lookup can reach this loop on valid resources.
- `001ebb14` flushes the first vector of `001eb7a4`, with a 0x4c stride,
  preserving the unused manager receiver. Only the dirty fields are consumed.
  ORIGINAL BUG: dirty operations assume an attached event; teardown's null
  checks are not present here. The other vectors have separate contracts.
- [INFERENCE] A shared inlined setter is modeled at `001e5738` +0x70 and
  `001ebb14` +0x30, with index zero. Enqueue follows at +0x78 and +0x38.
  The depth-only call at +0x80 does not set the screen. The two inherited
  missing-core-parameter diagnostics at `00181448` are retained: both callers
  supply the bound owner, the callee uses it and reads the stored screen, but
  the historical absence of unused inputs is unproved. Attachment is a different
  operation. No extra enqueue parameter or separately credited setter.
- [INFERENCE] The layout, active transform and transform array occupy +0x1c,
  +0x20 and +0x24 of the binding. The previous-index word is kind-dependent;
  it can instead represent a texture mode, chart or link. `00181100` indexes
  a texture. Never infer that +0x34 and +0x38 mean pane and material for kind
  3; only the observed fields are shared. The earlier factory forwarding
  qualification still applies.
- `0015e8c4` invokes the layout's animation-enable slot, not a second choice
  controller. A new selection is range checked, but disabling the old selection
  assumes any nonnegative prior index is valid. `0015eaa8` clears binding mode
  and duration; expiry retains its pointer check. `0015e9dc` and `0015ea0c`
  apply colors to the layout root. Red -1 selects white. Recursive coloring at
  `0017aa90` remains external; the distinct C material interfaces are unchanged.
- `00135908` advances one frame span with a single wrap. `001409c0` is the
  const native halfword size query, not another free unsigned-word function.
  ORIGINAL BUG: advance checks the target only after dereferencing the binding;
  `0015eac8` sets the frame without even the target check. `001af154` passes
  the actual bound object. Keep the existing nullable-event and unchecked
  slot/table qualifications. The five transfers retain their original profiles
  and physical function identities.

## Qualifications carried through review

- **ItemPage dispatch (`0015f890`).** Under the
  [explicit-dispatch ruling](rulings/2026-10-25-explicit-dispatch-tables.md),
  the installer stores one typed table at `00223508` in the object's first
  word. The first cell is null; `00172f50` uses the second cell at `0022350c`.
  A native deleting entry that separately calls a complete destructor does
  not reproduce this fused 44-byte deletion path. The exception remains
  limited to this representation. No second table or additional credit.
- **ARMCC extensions.** Under the
  [compiler ruling](rulings/2026-10-17-armcc-extensions.md), `00214d18` retains
  `__schedule_barrier` to constrain instruction scheduling during signal
  initialization. It is neither a hardware barrier nor a kernel call.
  Separate inline directives affect code generation: `__inline` in `0016ff68`
  and `0016dd10`, both `__inline` and `__forceinline` in `001dcfc0`, and
  `__forceinline` in `001b8424`, `001b8908`, `001bdc7c`, `001e52a8` and
  `001c09e8`. These and the enabled native-header inlining are inherited
  qualifications, not permission for new intrinsics.
- Both reviews cover 111 functions. [INFERENCE] The 72 callers that use
  removed providers establish their local effects, not the historical
  identity of an inlined function. Empty hooks do not prove synchronization
  or registration. The literal mapping, deleting-entry and unwind evidence
  concerns the selected comparisons only, not an independent all-source link.
- Eleven argument diagnostics touch twelve outbound target/site pairs. Five
  concern possible scratch or pre-inline inputs; seven restore an obsolete
  single-pointer target. The current typed callers and relocation owners take
  precedence. No wider signature follows from those reports. C++ receivers,
  floating arguments, callbacks and forwarders still require manual checks.
  `001da0fc` retains the partial `LayoutSurfaceVTable` view; the reviewed
  callers neither install it nor dispatch through it.
- Library adaptations retain the original authorship and license notices.
  See [third-party provenance](../THIRD_PARTY.md) for NintendoWare4Ctr
  revision `15ddb5632db5a6f0d2f46e3827fc78df468684bd` and
  [the license](../src/nw4c/LICENSE.txt). The comparison does not identify
  every original library version.

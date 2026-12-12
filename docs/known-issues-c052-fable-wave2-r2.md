# Known issues — `c052-fable-wave2-r2`

## Scope

Fable wave 2 includes fable-lane3's round 2 and firm round 3 matches, originally packaged by PackC052,
plus the two seq 42 post-review corrections for the next functions checkpoint (**Carried post-review fixes**).

**Base:** finalized seq 44 `c050-snd-sequence-model-r3` (`e8e87a4fa`), with the same sources
as `fbe0c2b83` and the identical predecessor ledger from protected preparation `74954ad50`.
`config/candidates/c052-fable-wave2-r2.json` adds 20 net units to seq 44 (3,122 → 3,142).
The rejected `c052-fable-wave2` did not change the ledger. This is a new checkpoint.
Models for this proposal: **`armlink5-inline-branchnop-v22` + `anonymous-string-records-v1`**
(gates v1.24 selection under v1.25; v23 is not selected), frozen profiles only.

Proposes **19 new functions / 3,148 B** and **1 move** (48 B, no new credit). Projected candidate totals, not LIVE
progress: the composed base (seq 43 + c050-r3) is 3,272 / 4,545 functions (71.99%) and 452,684 / 1,120,082 B
(40.42%); with c052 **3,291 / 4,545 (72.41%)** and **455,832 / 1,120,082 B (40.70%)**. Sizes are catalogue extents
(`config/catalogue.json`, literal pools included). By profile: game 16 / 2,756 B, sdk 2 / 204 B, middleware 1 /
188 B; by round: round 2 16 / 2,808 B (the MANIFEST's 15 v20 matches, 2,732 B, plus `func_0017a49c`), round 3
3 / 340 B.

**Review footprint: 125 functions / 41,512 B in 119 credited units.** This is review coverage, not new credit.

| Disjoint scope | Credited units | Functions | Bytes |
|---|---:|---:|---:|
| New | 19 | 19 | 3,148 |
| Moved | 1 | 1 | 48 |
| Revised in place | 8 | 8 | 3,292 |
| Unchanged R1 callers | 65 | 68 | 29,512 |
| Unchanged L1 owner | 1 | 1 | 2,540 |
| Unchanged U1 owners | 25 | 28 | 2,972 |

The manifest has 21 units: 20 credited and one helper with `functions: []`. The three new R1 callers
already count among the 19. All 68 inherited R1 callers reopen on the header changes as well as the model
transition. The other 29 model rows reopen only because the linker selection changes.

**Linker model selection.** `func_0017a49c` needs the removed-callee data-flow rule introduced in v21.
The comparison below uses the c050-r3 v20 receipt and the c052 v22 candidate receipt;
the literal model does not change.

## New functions (`19`, `3,148 B`)

| Function | Bytes | Profile | Source | Notes and qualifications |
|---|---:|---|---|---|
| `func_001b4310` | 172 | sdk | `src/game/common/animation_state_update.c` | [INFERENCE] Scroll component (`AnimationState`) per-frame update, called by `ScreenResourceManager::onFinish`. `game/w11_control.h`: `reserved68` becomes `float previous_current`. Output-shaping: static `update_state`, the slot write in `set_slot_alpha` returning whether the slot exists, and the empty ten-slot traversal retained under ARMCC 4.1. Its purpose is unknown. One `ORIGINAL BUG:` label. |
| `func_001b43bc` | 300 | game | `src/game/common/animation_state_ctor.cpp` | [INFERENCE] Scroll component constructor; existing C name and prototype (`game/w11_control.h`), caller `func_00167284`. Inline mask/slot initialization uses the stored width to compute the word count and clears only word 0, as in `touch_panel_constructors.cpp`. Header changes below. R1: `InputRectangle` at +0x90, +0xcc, +0x108. |
| `func_001cf448` | 188 | game | `src/nw4c/lyt/lyt_TextBox_SetStringImpl.cpp` | `nw::lyt::TextBox::SetStringImpl(const wchar_t*, u16, u32)` (new binding), pinned `lyt_TextBox.cpp:280` with dated notice and two retail checks: destination index past current text length; nonzero length with null or empty source. `GetStringBufferLength` is an in-unit inline copy, not a new binding. [INFERENCE] The analogous credited function at `0x001f15e0` is the `FormattedText` view in `src/wave14/func_001f15e0.cpp`. |
| `func_001ad848` | 324 | game | `src/engine/layout/message_layout_create_entry.c` | [INFERENCE] Creates a text object for one `MessageLayout` entry, a sibling of `message_layout_select_index.c`. Uses `func_0017060c` from `game/scene_enter_decls.h` without a cast. Output-shaping: static `create_entry` and local box height assigned before the text call. One `ORIGINAL BUG:` label. Prototype moved to `game/messages.h`. |
| `func_00199d54` | 188 | middleware | `src/engine/graphics/gl_attach_shader.c` | [INFERENCE] DMP GL attach-shader entry over the new `game/gl_names.h`. Output-shaping: local state pointer to `data_002426dc` and static helper `attach_shader`. Two `ORIGINAL BUG:` labels. Prototype unchanged (`game/shader.h:56`). |
| `func_001b6bf4` | 156 | game | `src/game/common/menu_option_group_instance.cpp` | [INFERENCE] `MenuOptionGroup` singleton getter (6 `AssetSlot`, static `bss_00290d3c`). All ten getters use a guarded function-local static and an inlined default constructor with local entries pointer and `ensure_slot`. The same two registration and guard rewrites occur in all ten (below). |
| `func_001b7e00` | 156 | game | `src/game/common/title_bottom_logo_group_instance.cpp` | `TitleBottomLogoGroup` (4 `AssetSlot`, `bss_00290d18`); as `func_001b6bf4`. |
| `func_001c0ec0` | 156 | game | `src/game/common/exam_result_icon_slots_instance.cpp` | `ExamResultIconSlots` (3 `PairHandle`, `bss_00290e54`); as `func_001b6bf4`. No header declares the getter; C linkage. |
| `func_001c10f4` | 156 | game | `src/game/common/training_frame_instance.cpp` | `L044TrainingFrame` (27 `AssetSlot`, `bss_00290ef4`); as `func_001b6bf4`. |
| `func_001c1a20` | 156 | game | `src/game/common/w17_small_collection_instance.cpp` | `W17SmallCollection` (9 `SelectionCell`, `bss_00290e08`); as `func_001b6bf4`. No header declares the getter; C linkage. |
| `func_001c1f84` | 156 | game | `src/game/common/w18_display_collection_instance.cpp` | `W18DisplayCollection` (10 `AssetSlot`, `bss_00290e70`); as `func_001b6bf4`. |
| `func_001c3124` | 156 | game | `src/game/common/user_select_top_slots_instance.cpp` | `UserSelectTopSlots` (3 `AssetSlot`, `bss_00290fb8`); as `func_001b6bf4`. |
| `func_001c357c` | 156 | game | `src/game/common/user_select_bottom_slots_instance.cpp` | `UserSelectBottomSlots` (5 `AssetSlot`, `bss_00290f78`); as `func_001b6bf4`. |
| `func_001c37b8` | 156 | game | `src/game/common/user_setup_top_slots_instance.cpp` | `UserSetupTopSlots` (19 `AssetSlot`, `bss_00291068`); as `func_001b6bf4`. |
| `func_001c424c` | 156 | game | `src/game/common/user_setup_bottom_slots_instance.cpp` | `UserSetupBottomSlots` (18 `AssetSlot`, `bss_00290fd4`); as `func_001b6bf4`. |
| `func_0017a49c` | 76 | game | `src/game/question/item_page_select_item.c` | [INFERENCE] Returns an item and refreshes its page's cached kind (44 direct call sites, `game/item_text.h:53`). Both reads of the signed kind use the candidate-only `menu_item_kind` in `src/models/func_0017a49c/item_kind.c` (`functions: []`, `game/text.h`). The R1 `inline_insn` rewrites at +0x1c and +0x30 establish the reads, not the helper's original identity. The second result is narrowed to `signed char`. One `ORIGINAL BUG:` label. |
| `func_00164b14` | 32 | sdk | `src/game/common/layout_descriptor_ctor.cpp` | `LayoutDescriptor::LayoutDescriptor(int x6, float x6)` (class, constructor and name already in `game/resource_descriptors.h` / `config/names.json`). The first word is not written. The sdk profile is also used for the neighbouring `WindowMotion` constructor (`0x00164bcc`). |
| `func_0016b58c` | 112 | game | `src/nw4c/lyt_Pane__UnbindAnimationSelf.cpp` | `nw::lyt::Pane::UnbindAnimationSelf(AnimTransform*)`, pinned upstream `lyt_Pane.cpp:268` body unchanged, dated notice. Calls the native material method and falls through to `internal::UnbindAnimationLink` at `0x0016b5fc` (`branchnop` +0x6c). Retires the uncredited `src/checkpoint10/func_0016b58c.cpp` with its unit-local owner views. |
| `func_001b4f58` | 196 | game | `src/game/question/sound_resource_cache_ctor.cpp` | [INFERENCE] `SoundResourceCache` constructor under its C name (the accepted getter `src/checkpoint10/func_001b48c8.c` calls it as a C function returning the object). Output-shaping (commented): the whole construction is one inline helper and the exported function only returns the object (flat, as a real constructor, or with the accepted `prepare_slots` helper and a separate input loop: 7 rows); word count from the stored width, only mask word 0 cleared, as the accepted panel constructors. Ten 8-byte `SoundCacheSlot` and seven `TouchSample` allocations (headers below). R1: `InputRectangle(float x4)` (`inline_insn` +0x94). |
| **Total (19)** | **3,148** | | | game 16 / 2,756 B; sdk 2 / 204 B; middleware 1 / 188 B. |

## Moved function (`1`, `48 B`; re-MATCHes at its new path)

| Function | Bytes | From (retired) | To | Native identity |
|---|---:|---|---|---|
| `func_001cf418` | 48 | `src/checkpoint10/func_001cf418.c` | `src/nw4c/lyt/lyt_TextBox_SetString.cpp` | `nw::lyt::TextBox::SetString(const wchar_t*, u16)` (bound since c010), pinned upstream `lyt_TextBox.cpp:270` body unchanged, dated notice. One `ORIGINAL BUG:` label. |

The retired C view called `0x001cf448` through a private C prototype over a unit-local `struct WideTextBuffer`; with
`SetStringImpl` native that would be a second model of one function, so `SetString` is made native (the
integrator's instruction: "make `SetString` native if it still matches"). It does, with one link-shaping
qualification: `SetString` is its **own translation unit**. In the unit of `SetStringImpl` ARMCC inlines
`SetStringImpl` into it (0xc8 bytes; fable-lane3 `work/textbox/b.cpp`, `c.cpp`): upstream's second caller, the
three-argument `SetString(const wchar_t*, u16, u16)`, is absent from the image (TextBox vtable slot 31 is zero:
eliminated by armlink), while v22's T3 covers only absent virtual destructors. `std::wcslen` resolves through the new
`wcslen` binding (`0x0019d5b0`, library code, no credit). `SetString` falls through into `SetStringImpl`
(`branchnop` +0x2c, as the C view did). Profile unchanged (`game`).

## Revised existing units (in place, re-MATCH)

| Source | Function | Profile | Change |
|---|---|---|---|
| `src/engine/scene/scene_component_001b41b8_release.c` | `func_001b41b8` | game | Local `struct AssetSlot *slot` → `struct AnimationSlot *` (the retyped `AnimationState::slots`); nothing else. |
| `src/game/question/question_carousel_tick.c` | `func_001b4d58` | game | `struct InputSnapshot` → `struct TouchSample` (`poll_touch_button` parameter, loop local) and `struct WidgetSlot` → `struct SoundCacheSlot` (`tick_slot` parameter, slot local), following the retyped `SoundResourceCache` members; keeps its accepted `static __forceinline poll_touch_button` (inherited qualification). |
| `src/retries/func_001d995c.cpp` | `func_001d995c` | sdk | Calls `context->heap->Alloc(...)` (native `nw::ut::FrameHeap::Alloc`) instead of the C declaration `func_001383e8(context->heap, ...)` (seq 42 a-F02, below). |
| `src/wave8/func_001cfd94.cpp` | `func_001cfd94` | game | The new pane caller dispatches to `nw::lyt::Material::UnbindAnimation` (slot 3). Its provider is now that native member, not a C function over `LayoutMaterial`. Pinned `lyt_Material.cpp:918` body unchanged, with a dated notice. Uses the existing method binding and the new `internal::UnbindAnimationLink` binding. |
| `src/nw4c/lyt_Pane__UnbindAnimation.cpp` | `func_001cd8a0` | middleware | The never-emitted `inline` copy of `Pane::UnbindAnimationSelf` (the upstream file's other definitions are kept `inline` so the unit emits only its credited function) is removed, because this checkpoint defines that member out of line in its own unit (an `inline` and a non-`inline` definition of one function would be ill-formed). `Pane::UnbindAnimation` calls it virtually; same bytes. |
| `src/game/question/question_choice_load_prompt.c` | `func_0015fae4` | game | Its local `extern` of `func_0017a49c` (now credited) is replaced by `#include "game/item_text.h"`, the existing declaration (`tools/interfaces.py` policy `inline-declaration`). |
| `src/engine/graphics/gfx_shader_program_build.c` | `func_00116f40` | game | Its local `extern` of `func_00199d54` is dropped; the unit already includes `game/shader.h`, which declares it (same policy). |
| `src/engine/archive/archive_load_ecd_font_image.c` | `func_00176c6c` | game | Its local `extern` of `func_001ad848` is dropped; the prototype moves to `game/messages.h`, which the unit includes (same policy). |

Removed: `src/checkpoint10/func_001cf418.c` (the move) and the uncredited `src/checkpoint10/func_0016b58c.cpp`.

## Shared layouts and headers (`12` modified, `1` new)

| Header | Change |
|---|---|
| `game/w11_control.h` | New `struct AnimationSlot { ResourceEvent *asset; float value; }` with a constructor clearing both (the constructor `0x001b43bc` allocates 8 bytes per slot and clears the pointer and the float at +4; [INFERENCE] the float's role is not evidenced, no accepted unit reads it). `AnimationState::slots` becomes `AnimationSlot *[10]` (was `AssetSlot *`, 4 bytes). `reserved68` becomes `float previous_current` (written from `current` by `func_001b4310`). Offsets unchanged. |
| `game/input.h` | New `struct TouchSample` (`PointerState pointer; InputRectangle rectangle; unsigned state;`, constructor building only the rectangle) as the type of `TouchMotion::sample` (was `InputSnapshot`). Same layout as `InputSnapshot`; see **One model per object**. |
| `game/sound_cache_registration.h` | New 8-byte `struct SoundCacheSlot { ResourceEvent *object; unsigned reserved04; }` with a constructor clearing `object` (the constructor `0x001b4f58` allocates 8 bytes per slot and clears the first word; the second is not witnessed). `SoundResourceCache::slots` becomes `SoundCacheSlot *[10]` (was `WidgetSlot *`, 0x34 B, of which its readers use only `object`), `inputs` becomes `TouchSample *[7]` (was `InputSnapshot *`). Offsets unchanged. |
| `game/screen.h` | `AssetSlot` gets `AssetSlot() : asset(0) {}` (C++ only): eight getters clear each 4-byte slot's pointer under the allocation's null test, as `SelectionCell`'s constructor; value-initialisation or an explicit store give 8-11 rows (lane). No accepted unit aggregate-initialises an `AssetSlot`. Six owner classes declare their default constructors. `func_00182718` is declared (it forwards to `func_0018271c`; the definition `display_set_pane_alpha_wrapper.c` includes this header; `func_001b4310` declared it locally before: interfaces policy). |
| `game/category_progress.h`, `game/display_groups.h`, `game/selection_collections.h` | Declared default constructors of `L044TrainingFrame`, `W18DisplayCollection`, `W17SmallCollection`, `ExamResultIconSlots` (defined `inline` in the getters' units). |
| `game/text.h` | Prototype of the candidate-only accessor `menu_item_kind` beside the accepted `r41279_item_*` accessor prototypes. |
| `game/messages.h` | Prototype of `func_001ad848` (moved from the local `extern` in `archive_load_ecd_font_image.c`). |
| `game/gl_names.h` (**new**) | DMP GL shader/program objects (`GlShaderObject`, `GlProgramObject`) and the two 512-bucket name tables (`GlObjectTables`) behind `data_002426dc` + 8 (`GlNameState`); `extern struct GlNameState data_002426dc`. [INFERENCE] role names; only members `func_00199d54` reads or writes are named; the objects are reached by pointer, so trailing members are absent (not padded). No other source or header declares `data_002426dc`; its neighbours `data_002426d0` (`GraphicsHeap`, 4 B) and `data_002426d8` (pointer) end at `0x002426dc`. |
| `game/layout.h` | Retires the C declarations of `func_0016b5fc` and `func_001cfd94`. The unbind path uses native `AnimationList` and `Material`. The inherited `LayoutMaterial` and `LayoutPane` prefixes remain in the separate legacy lookup units (`func_001cfdac`, `func_001cff50`, `func_001f01a0`); this proposal does not convert those providers. |
| `game/cleanup_registry.h` | seq 42 a-F02: includes `nw/ut/ut_FrameHeap.h` in C++, `CleanupContext::heap` is `nw::ut::FrameHeap *` in C++ and the opaque `struct FrameHeap *` in C (the `game/region_heap.h` `HeapStorage` pattern); the C declaration `func_001383e8(struct FrameHeap *, unsigned, int)` is removed. |
| `nw/lyt/lyt_TextBox.h` | `GetStringBufferLength` declared inline consistently with its sole user and definition in `SetStringImpl`. The separate C capacity entry is not this member. |
| `nw/ut/ut_Inlines.h` | seq 42 a-F01: the 2026-12-10 notice's last sentence is corrected (accepted units that expand the changed overloads, e.g. `func_00183d3c`, `func_0014077c`, `func_00146678`, match with and without the keyword). Comment only. |

**One model per object.**

- *`TouchSample` and `InputSnapshot`.* Two constructions reach 0x38-byte objects of this layout: the heavy one
  (accepted panel constructors `0x001ae908`, `0x001b6310`: `PointerState()`, the four-float rectangle constructor,
  `state = 0`, the rectangle setter, all under the allocation's null test) and the light one (`0x001b43bc`,
  `0x001b4f58`: `PointerState()` and the four-float rectangle constructor only). The carousel tick polls the light
  objects with an inlined copy of `func_001b5ff0`, the update the heavy ones go through. [INFERENCE] They are one
  family; whether one class with two constructors or a base and a derived class cannot be told from the image (no
  vtable, no size difference) and changes no byte. Each object is typed by the construction it receives; no unit
  passes a light-built object to a function declared with `InputSnapshot *` or the reverse, so no cast is needed.
- *`AnimationSlot`, `SoundCacheSlot`, `AssetSlot`, `WidgetSlot`.* Four allocation sizes/constructors: 8 bytes
  clearing pointer and float, 8 bytes clearing the pointer only, 4 bytes, 0x34 bytes. Each component's slots now
  have the type of what its constructor allocates (the c049 `TopBgPanel` / `SelectionCell` rule).
- *`AnimationState` and `W22WeightedGroup`.* `config/names.json` bound `0x001b43bc` as
  `W22WeightedGroup::W22WeightedGroup()` (C1/C2, c010 labels from a scratch match); no source defines that class,
  and the credited unit is `AnimationState`'s constructor under its C name. The two labels are removed.

**Upstream and library identities (rule 13).** New native names: `TextBox::SetStringImpl` (exact upstream mangled
name, `lyt_TextBox.cpp:280`), `internal::UnbindAnimationLink` (exact upstream mangled name, declared at pinned
`include/nw/lyt/lyt_Animation.h:162`; the pinned upstream has no definition, and this checkpoint defines none) and
`wcslen` (the C library name, as the accepted `strlen`/`strcmp` bindings). No project name is put on a library
internal.

## `config/names.json`

**+3 / −2** keys (2,588 → 2,589), one existing entry updated. The c050-r3 entries retain their full evidence.

- Added `_ZN2nw3lyt7TextBox13SetStringImplEPKwtj` (`0x001cf448`, kind `function`): upstream `lyt_TextBox.cpp:280`;
  reached by fall-through from the bound `SetString` (`0x001cf418`) with the text, index and measured length;
  matched body.
- Added `_ZN2nw3lyt8internal19UnbindAnimationLinkEPNS_2ut8LinkListINS0_13AnimationLinkELl0EEEPNS0_13AnimTransformE`
  (`0x0016b5fc`, kind `unmatched_function`: body uncredited, a recorded near miss): upstream declares it
  (`lyt_Animation.h:162`) and its three upstream callers call it with `(&m_AnimList, pAnimTrans)`; each retail body
  of those callers, all bound, calls `0x0016b5fc` there: `Pane::UnbindAnimationSelf` (`lyt_Pane.cpp:280`, `0x0016b58c`,
  NOP'd tail branch), `Material::UnbindAnimation` (`lyt_Material.cpp:920`, `0x001cfd94`, tail call at `0x001cfd98`)
  and `Pane::~Pane`'s `UnbindAnimationSelf(NULL)` (`lyt_Pane.cpp:91`, `0x0016a998`, call at `0x0016aa64`).
- Added `wcslen` (`0x0019d5b0`): call destination of the bound `SetString`, whose upstream body calls
  `std::wcslen(str)`; the catalogue classifies `0x0019d5b0` as Thumb library code with identity `wcslen`
  (`research/catalogue_v14_non_c_proof.json`). Binding only; no credit.
- Removed `_ZN16W22WeightedGroupC1Ev` / `C2Ev` (`0x001b43bc`): see **One model per object**.
- Updated the existing `Pane::UnbindAnimationSelf` entry (`0x0016b58c`) to `function`, preserving its slot
  evidence and adding its native source path.

No key added here binds a native name onto an address whose credited provider is a C view (`0x001cf448` and
`0x001cf418` are native units here; `0x0016b5fc` and `0x0019d5b0` are uncredited). `readability_report.py --check`:
PASS.

## `ORIGINAL BUG:` comments (c048 rule)

Applied as stated in `docs/known-issues-c048-snd-native-views.md` (an unchecked use the original code performs for
input the function accepts, trigger stated exactly; callers not expected to supply the trigger noted as
`[INFERENCE]`):

- `func_001b4310` (`set_slot_alpha`): an enabled component with a slot but no asset forwards null to
  `func_0018271c`, which dereferences it. Release clears the asset **and** disables updates, so that alone
  does not trigger this path. The first-member conversion preserves null as in `scroll_widget_next_update.c`.
- `func_001ad848`: the entry index is not checked against the three entries. `[INFERENCE]` its only caller,
  `func_00176c6c`, passes 0 and 1.
- `func_00199d54`: two labels: a program name not in its bucket chain leaves the object null and the dirty-flag
  store writes to address 0x14; a shader name other than ~0 not in its chain leaves the source null and the type
  read is from address 0xc. `[INFERENCE]` callers pass only names they created. (The lane's "caller error, not a
  bug" wording is replaced by the rule.)
- `func_0017a49c`: the index is not checked against `page->count` and the item is not null-tested before its kind
  is read.
- `TextBox::SetString` (moved): a null `str` faults in `wcslen` before the retail null test in `SetStringImpl`.
- `TextBox::SetStringImpl`: a zero count bypasses the source test. Passing null to `memcpy` then violates its
  source contract even for a zero-byte copy. This is not evidence of a runtime fault; `SetString` measures
  its input before forwarding it.
- The ten getters and the two component constructors store allocation results without using a failed allocation
  as an object. A failed input allocation can still reach the unchecked use in `func_001b4d58` when enabled.
  `LayoutDescriptor` initializes fields of its receiver; `Pane::UnbindAnimationSelf` checks each material.
- Four labels remain in the revised units: `func_001b41b8` uses a temporary allocation unchecked;
  `func_001b4d58` assumes all seven input allocations succeeded; `func_00176c6c` uses an unchecked
  archive lookup result; `func_0015fae4` assumes successful page, item and text lookups.

The 20 credited candidate units have seven labels. The unchanged model rows retain 33 labels in 22 units
(counts are by unit, not attributed to every function in a multi-function unit):

| Labels per unit | Unchanged unit identified by its credited function(s) |
|---:|---|
| 3 | `func_001383e8` + `func_0013f110` (same unit), `func_0015f8f0`, `func_001686dc`, `func_001b8424` |
| 2 | `func_001ddde4`, `func_001de2c0`, `func_001dfcb0` |
| 1 | `func_001616f8`, `func_00169018`, `func_001690a8`, `func_00179ad8`, `func_001a2814` + `func_001a3ee0` (same unit), `func_001a8224`, `func_001ab680`, `func_001ba338`, `func_001c09e8`, `func_001ddfb4`, `func_001d1c10`, `func_001e0afc`, `func_001e30a0`, `func_001e52a8`, `func_001e567c` |

## Output-shaping spellings and why each is plausible as original source

The following source choices affect code generation. Similar accepted code is precedent, not proof of the
historical spelling. The two empty traversals are explicit qualifications.

| Spelling | Units | Precedent (accepted) |
|---|---|---|
| Exported function forwarding to a file-local implementation (`static` helper holding the body) | `func_001b4310`, `func_001ad848`, `func_00199d54` | `src/sdk/snd/ndsp_aux_set_enable.cpp` (`func_0017e858` → `set_aux_enable`); the image itself is full of one-call forwarders (e.g. `func_00182718` → `func_0018271c`). |
| Local pointer to a global state object at entry (`state = &data_002426dc`) | `func_00199d54` | The same DMP GL library: `src/sdk/gx/gx_gl_destroy_context.c` (`func_0011d12c`: `owner = &data_00242a14`, then a 512-bucket walk); also `dsp_load_component.c`, `display_queue_counter_set_mode.c` and 18 other accepted units. |
| Local pointer to the member array (`Slot **entries = handles`) + per-slot inline helper | the ten getters | Member functions of the same owners: `src/game/title/title_bottom_logo_prepare.c` (`func_001b7e9c`: `handles = options->handles`), `src/game/exam/exam_result_icons_release.c` (`func_001c0f5c`: `slots = icons->slots`), `user_select_create_slot_assets.cpp`. |
| Inline construction helper; word count from the stored width; mask word 0 only | `func_001b43bc`, `func_001b4f58` | `src/game/common/touch_panel_constructors.cpp` (`prepare_slots`), the c049 getters. |
| Named local for a constant dimension (`box_height = 215.0f`) | `func_001ad848` | Ordinary source; the value is held across the text call in the image. |
| Slot helper returning whether the slot exists; empty ten-slot traversal | `func_001b4310` | [INFERENCE] The original purpose of the empty traversal is unknown. |
| Empty `tick_slot` helper and its ten-slot loop | `func_001b4d58` | Inherited output-shaping; slot type now agrees with its allocator. No claim that the original had a separate helper. |
| `SetString` in its own unit; `GetStringBufferLength` in-unit `inline` | `func_001cf418`, `func_001cf448` | Link-shaping (above). |

## Reopened removed-helper (R1) callers

Every `include/` change reopens all removed-helper callers: the **68** functions in **65** units of the composed
base (seq 43 + c050-r3) plus the **3 new** candidate callers (`func_0017a49c` with `menu_item_kind`;
`func_001b43bc` and `func_001b4f58` with the accepted `InputRectangle` constructor unit):
**71 functions in 68 units, 131 rows, 30,084 B** (base: 68 / 65 / 125 / 29,512 B); none of the 65 base units is
edited here. Each row is **QUALIFIED [INFERENCE]**: the selected `armlink5-inline-branchnop-v22` R1 rewrites
establish the surviving instructions only, not the historical existence, identity or outlining of the removed
candidate-only helpers. The c050-r3 v20 receipt `pk-c050-snd-sequence-model-r3-try1` has
493 rewrite rows in 343 functions. Every inherited row agrees with the v22 receipt after excluding object
paths and section indices and comparing moved `SetString` by function. The 27 additional rows in 14 new
functions are the six R1 rows above, two runtime registrations per getter and the `UnbindAnimationSelf`
branch rewrite. Of the 131 R1 rows, 76 use `inline_insn` and 55 use `inline_nop`.

| Receipt | Functions with rows | `branchnop` | `inline_nop` | `inline_insn` | Total rows |
|---|---:|---:|---:|---:|---:|
| c050-r3 v20 | 343 | 217 | 193 | 83 | 493 |
| plus c052 v22 | 357 | 218 | 213 | 89 | 520 |

Columns: caller, catalogue size, source, removed helper(s) with byte offsets in the caller.
The unchanged `func_0015f890` explicitly installs the `ItemPage` dispatch table at `00223508` (`func_00172f50`
consumes the destructor slot): qualified project-side table reconstruction, not proof of the historical C++ type or
a new native vtable alias. Inherited output-shaping qualifications of these rows (seq 37 list: `func_001a40bc`,
`func_001a0250`, `func_001b8c14`, `func_001de2c0`, `func_001616f8`, `func_001bc5ac`, `func_00179ad8`,
`func_001ddfb4`) are unchanged.

| Caller | Size | Source | Removed helper and call offsets |
|---|---:|---|---|
| `func_0010be58` | 60 B | `src/models/func_0010be58/func_0010be58.c` | `result_failure_bits` (inline_insn: +0x24) |
| `func_00112628` | 36 B | `src/models/linear_buffer/func_00112628.c` | `InitializeLinearBufferAllocator` (inline_insn: +0xc) |
| `func_00112b5c` | 36 B | `src/models/linear_buffer/func_00112b5c.c` | `InitializeLinearBufferAllocator` (inline_insn: +0xc) |
| `func_001131d4` | 36 B | `src/models/linear_buffer/func_001131d4.c` | `InitializeLinearBufferAllocator` (inline_insn: +0xc) |
| `func_00134190` | 124 B | `src/wave20/func_00134190.cpp` | `destroy_text_writer_copy` (inline_nop: +0x60) |
| `func_001383e8` | 184 B | `src/nw4c/ut/ut_FrameHeap_Alloc_RecordState.cpp` | `frame_heap_release_lock` (inline_nop: +0x20); `frame_heap_release_unlock` (inline_nop: +0xac) |
| `func_0013f06c` | 164 B | `src/models/func_0013f06c/func_0013f06c_unbound.cpp` | `frame_heap_release_lock` (inline_nop: +0xc); `frame_heap_release_unlock` (inline_nop: +0x90) |
| `func_0013f110` | 140 B | `src/nw4c/ut/ut_FrameHeap_Alloc_RecordState.cpp` | `frame_heap_release_lock` (inline_nop: +0xc); `frame_heap_release_unlock` (inline_nop: +0x78) |
| `func_0015f890` | 44 B | `src/models/func_0015f890/func_0015f890.cpp` | `completeTextResourceDestruction` (inline_nop: +0x1c) |
| `func_0015f8f0` | 500 B | `src/game/scenes/scene_12_question_setup.cpp` | `r41279_item_identifier` (inline_insn: +0x12c, +0x148); `tier4_page_count` (inline_insn: +0x34); `tier4_panel_set_answer_id` (inline_insn: +0x13c) |
| `func_00161650` | 168 B | `src/game/scenes/scene_12_exit_impl.cpp` | `release_choice_transient` (inline_nop: +0x48) |
| `func_001616f8` | 984 B | `src/game/scenes/scene_12_init.cpp` | `TU924_page_count` (inline_insn: +0x4c); `TU924_reset_prompts` (inline_nop: +0x74) |
| `func_00167284` | 88 B | `src/wave19/func_00167284.c` | `register_animation_state_cleanup` (inline_nop: +0x34) |
| `func_001686dc` | 748 B | `src/game/scenes/scene_11_question_setup.cpp` | `r41279_item_identifier` (inline_insn: +0x250, +0x26c); `tier4_item_hint_id` (inline_insn: +0x1c4); `tier4_page_count` (inline_insn: +0x74); `tier4_panel_set_answer_id` (inline_insn: +0x260) |
| `func_00168d14` | 168 B | `src/models/func_00168d14/func_00168d14.c` | `set_character_panel_minimum` (inline_insn: +0x8c) |
| `func_00169018` | 144 B | `src/models2/training_visibility/func_00169018.c` | `r41279_item_category` (inline_insn: +0x44) |
| `func_001690a8` | 592 B | `src/game/question/question_handwriting_refresh_item.c` | `tier4_item_hint_detail_text` (inline_insn: +0x44, +0x54); `tier4_item_hint_id` (inline_insn: +0x34, +0x60); `tier4_item_name_count` (inline_insn: +0xf8, +0x114, +0x150) |
| `func_0016e270` | 144 B | `src/wave12/func_0016e270.cpp` | `register_prompt_manager_cleanup` (inline_nop: +0x64) |
| `func_00171208` | 96 B | `src/game/menu/my_kanken_fade_out_start.cpp` | `set_scene_index` (inline_insn: +0x4) |
| `func_00171994` | 96 B | `src/game/training/training_fade_out_start.cpp` | `set_scene_index` (inline_insn: +0x4) |
| `func_00172e00` | 96 B | `src/models/func_00172e00/transition-qualified-removed.cpp` | `set_completion` (inline_insn: +0x4) |
| `func_00173078` | 116 B | `src/checkpoint12/intake-r29/final_func_00173078/func_00173078.cpp` | `item_page_kind` (inline_insn: +0x40) |
| `func_001730ec` | 116 B | `src/models/func_001730ec/func_001730ec_removed.c` | `w19_item_category` (inline_insn: +0x40); `w19_item_value` (inline_insn: +0x54) |
| `func_00176e24` | 608 B | `src/engine/scene/scene_release_components.c` | `release_deferred_list16` (inline_nop: +0x1c); `release_deferred_list20` (inline_nop: +0x10) |
| `func_00179ad8` | 624 B | `src/game/question/question_choice_text_controller.c` | `tier4_item_hint_detail_text` (inline_insn: +0x50, +0x60); `tier4_item_hint_id` (inline_insn: +0x40, +0x6c); `tier4_item_name_count` (inline_insn: +0x1a4, +0x1f4); `tier4_page_count` (inline_insn: +0x108) |
| `func_0017a49c` | 76 B | `src/game/question/item_page_select_item.c` | **new:** `menu_item_kind` (inline_insn: +0x1c, +0x30) |
| `func_001819f4` | 88 B | `src/wave18/func_001819f4.c` | `register_drawing_input_cleanup` (inline_nop: +0x34) |
| `func_00185bfc` | 92 B | `src/wave7/func_00185bfc.c` | `register_stream_manager_cleanup` (inline_nop: +0x34) |
| `func_00185d1c` | 88 B | `src/wave4/func_00185d1c.c` | `register_object_manager_cleanup` (inline_nop: +0x34) |
| `func_001916e8` | 88 B | `src/wave7/func_001916e8.c` | `register_stream_manager_cleanup` (inline_nop: +0x34) |
| `func_001a00f8` | 264 B | `src/models/func_001a00f8/func_001a00f8.c` | `r4040_transition_active` (inline_insn: +0x28) |
| `func_001a0250` | 768 B | `src/game/scenes/scene_07_init.cpp` | `initialize_category_panel` (inline_nop: +0xf8); `initialize_handle_panel` (inline_nop: +0xc4); `initialize_selector` (inline_nop: +0xb8) |
| `func_001a2814` | 480 B | `src/models/func_001a2814/func_001a2814_tu.cpp` | `tu441_update_secondary` (inline_nop: +0x38) |
| `func_001a3ee0` | 412 B | `src/models/func_001a2814/func_001a2814_tu.cpp` | `tu441_transition_active` (inline_insn: +0x28) |
| `func_001a40bc` | 764 B | `src/game/scenes/scene_09_init.cpp` | `initialize_category_panel` (inline_nop: +0xc4); `initialize_handle_panel` (inline_nop: +0x90); `initialize_selector` (inline_nop: +0x84) |
| `func_001a8048` | 412 B | `src/models/transition_setters/func_001a8048_value_setter.c` | `transition_active` (inline_insn: +0x28) |
| `func_001a8224` | 700 B | `src/game/scenes/scene_08_init.cpp` | `initialize_category_panel` (inline_nop: +0xb4); `initialize_handle_panel` (inline_nop: +0x80); `initialize_selector` (inline_nop: +0x74) |
| `func_001ab680` | 2,212 B | `src/game/scenes/scene_10_flow.cpp` | `tier4_pageset_set_content` (inline_insn: +0x5a8, +0x6bc) |
| `func_001ac040` | 448 B | `src/game/scenes/scene_10_init.cpp` | `initialize_category_panel` (inline_nop: +0x94); `initialize_handle_panel` (inline_nop: +0x70); `initialize_selector` (inline_nop: +0x64) |
| `func_001ae908` | 220 B | `src/game/common/touch_panel_constructors.cpp` | `_ZN14InputRectangleC1Effff, _ZN14InputRectangleC2Effff` (inline_insn: +0x94) |
| `func_001b0978` | 956 B | `src/game/scenes/scene_04_init.cpp` | `initialize_category_panel` (inline_nop: +0x180); `initialize_handle_panel` (inline_nop: +0x15c) |
| `func_001b43bc` | 300 B | `src/game/common/animation_state_ctor.cpp` | **new:** `_ZN14InputRectangleC1Effff, _ZN14InputRectangleC2Effff` (inline_insn: +0x90, +0xcc, +0x108) |
| `func_001b48c8` | 88 B | `src/checkpoint10/func_001b48c8.c` | `register_sound_resource_cache_cleanup` (inline_nop: +0x34) |
| `func_001b4f58` | 196 B | `src/game/question/sound_resource_cache_ctor.cpp` | **new:** `_ZN14InputRectangleC1Effff, _ZN14InputRectangleC2Effff` (inline_insn: +0x94) |
| `func_001b6310` | 220 B | `src/game/common/touch_panel_constructors.cpp` | `_ZN14InputRectangleC1Effff, _ZN14InputRectangleC2Effff` (inline_insn: +0x94) |
| `func_001b8424` | 1,252 B | `src/game/dictionary/kanji_dict_detail_step.c` | `tier4_menu_row_selected` (inline_insn: +0x334, +0x348) |
| `func_001b8908` | 664 B | `src/models/func_001b8908/func_001b8908_removed.cpp` | `L034_get_selected` (inline_insn: +0x1d0, +0x1e4); `L034_set_input_enabled` (inline_insn: +0x40, +0x1c8) |
| `func_001b8c14` | 908 B | `src/game/scenes/scene_15_init.cpp` | `initialize_category_panel` (inline_nop: +0x130); `initialize_handle_panel` (inline_nop: +0xc8); `initialize_selector` (inline_nop: +0xb0) |
| `func_001b9f18` | 700 B | `src/models/func_001b9f18/func_001b9f18.cpp` | `scene_drawing_state` (inline_insn: +0x204) |
| `func_001ba338` | 640 B | `src/game/scenes/scene_02_init.cpp` | `initialize_user_geometry` (inline_nop: +0xc0) |
| `func_001bbfc4` | 604 B | `src/game/scenes/scene_16_detail_update.cpp` | `tier4_menu_row_selected` (inline_insn: +0x1c8, +0x1dc) |
| `func_001bc5ac` | 924 B | `src/game/scenes/scene_16_init.cpp` | `initialize_category_panel` (inline_nop: +0x13c); `initialize_handle_panel` (inline_nop: +0xd4); `initialize_selector` (inline_nop: +0xbc); `set_message_layout_ready` (inline_insn: +0x70) |
| `func_001bd68c` | 696 B | `src/models/func_001bd68c/func_001bd68c.cpp` | `r41262_drawing_state` (inline_insn: +0x204) |
| `func_001bdc7c` | 252 B | `src/game/scenes/scene_17_init.cpp` | `initialize_handle_panel` (inline_nop: +0x7c); `initialize_selector` (inline_nop: +0x64) |
| `func_001c09e8` | 840 B | `src/game/user/user_setup_name_input_update.c` | `scene_drawing_state` (inline_insn: +0x218) |
| `func_001c21c8` | 184 B | `src/game/menu/menu_calendar_view_get_instance.cpp` | `register_display_collection_cleanup` (inline_nop: +0x8c) |
| `func_001d1c10` | 132 B | `src/nw4c/snd/snd_SoundArchivePlayer_SequenceNoteOnCallback_NoteOn.cpp` | `_ZN2nw3snd8internal6driver4BankC1Ev, _ZN2nw3snd8internal6driver4BankC2Ev` (inline_nop: +0x3c); `_ZN2nw3snd8internal6driver4BankD1Ev, _ZN2nw3snd8internal6driver4BankD2Ev` (inline_nop: +0x70) |
| `func_001ddde4` | 464 B | `src/models/func_001ddde4/func_001ddde4.c` | `r41279_item_category` (inline_insn: +0x128, +0x164); `r41279_item_identifier` (inline_insn: +0x68) |
| `func_001ddfb4` | 780 B | `src/game/question/question_handwriting_toggle_answer_view.c` | `r41279_item_category` (inline_insn: +0xb4); `r41279_item_identifier` (inline_insn: +0x218, +0x234); `tier4_panel_set_answer_id` (inline_insn: +0x228) |
| `func_001de2c0` | 568 B | `src/game/question/question_prompt_header_init.c` | `r41279_item_category` (inline_insn: +0x1e4); `tier4_page_count` (inline_insn: +0x38) |
| `func_001dfcb0` | 472 B | `src/game/training/training_item_category_step.c` | `r41279_item_category` (inline_insn: +0xa4) |
| `func_001e0afc` | 1,740 B | `src/models/func_001e0afc/training_initialize_grouped_reset.cpp` | `TU924_page_count` (inline_insn: +0xb0); `TU924_reset_optional` (inline_nop: +0x228); `TU924_reset_prompts` (inline_nop: +0x170) |
| `func_001e30a0` | 464 B | `src/game/training/question_handwriting_input_step.c` | `scene_drawing_state` (inline_insn: +0x13c) |
| `func_001e52a8` | 944 B | `src/game/extra/name_edit_input_update.c` | `r41262_drawing_state` (inline_insn: +0x288) |
| `func_001e5d38` | 116 B | `src/models2/counted_resources/func_001e5d38.cpp` | `w19_item_category` (inline_insn: +0x40) |
| `func_001e6df8` | 328 B | `src/game/common/item_page_set_populate.c` | `set_item_page_limit` (inline_insn: +0xdc) |
| `func_001eade0` | 248 B | `src/wave18/func_001eade0.cpp` | `register_style_owner_cleanup` (inline_nop: +0xc0) |
| `func_001ed874` | 828 B | `src/models/func_001ed874/func_001ed874.cpp` | `initialize_category_panel` (inline_nop: +0x164); `initialize_handle_panel` (inline_nop: +0x124); `initialize_selector` (inline_nop: +0x118) |
| `func_001f580c` | 96 B | `src/checkpoint10/func_001f580c_default.c` | `register_resource_service_lock_cleanup` (inline_nop: +0x14) |
| `func_00214d18` | 132 B | `src/sdk/apt/apt_static_init.c` | `register_waitable_handle_cleanup` (inline_nop: +0x44) |
| `func_00216518` | 124 B | `src/wave20/func_00216518.cpp` | `destroy_text_writer_copy` (inline_nop: +0x60) |

## Extensions, dispatch tables, model uses

- **ARMCC extensions.** No new, moved or helper-only candidate source uses one. The header edits introduce
  none. `game/screen.h` still defines `widget_display` with `__forceinline`; no reviewed unit calls it.
  Direct extension users in the review scope require **QUALIFIED** rows:
  - Revised `func_001b4d58`: `__forceinline` on `poll_touch_button`.
  - Unchanged R1 `func_001b8908`, `func_001bdc7c`, `func_001c09e8`, `func_001e52a8` and `func_001b8424`:
    `__forceinline`; `func_00214d18`: `__schedule_barrier`.
  - Unchanged U1 scene destructors `func_001bb8e4`, `func_001c0d54`, `func_001e3294`, `func_001ba1f8`,
    `func_001bd968`: `__forceinline`.
  - Outside the review scope, 154 unchanged credited units in the compiler include closure contain
    the following direct extensions (distinct sources per token, excluding comments): 90 `__forceinline`,
    39 `__inline`, 30 `__current_pc`, nine `__schedule_barrier`, three `__declspec(noinline)`,
    one `__declspec(noreturn)`, three `__nop`, one `__return_address` and one `__vfp_status`.
    Counts overlap. Three reach only the `ut_Inlines.h` comment edit.
- **Carried extension inventory (c046 b-F02).** `func_0013e2b8` (`ac_ipc_00240042_add_deny_ap_type.c`) and
  `func_001f5944` (`ndsp_publication_event_init.cpp`) are among the outside-scope includers above; unchanged.
- **Dispatch tables.** No new, moved or revised unit introduces explicit dispatch. The unchanged R1
  installer `func_0015f890` requires a **QUALIFIED** row under the 2026-10-25 ruling. The two cells at
  `0x00223508` are a null entry and `ItemPageVTable::destroy` (`func_0015f890`), used by `func_00172f50`.
  `game/item_pages.h` documents the native destructor size mismatch. `func_0017a49c` accesses page fields,
  not the table. The `Pane` and `Material` calls use native virtual declarations.
- **v22 and literal v1.** The 28 direct functions have 28 rewrite rows. The six R1 `inline_insn` rows
  are listed above. All ten getters have two `inline_nop` records: `__aeabi_atexit` registration at +0x70
  (`0x00164ebc`) and guard release at +0x7c (`0x00215ec4`). In the ten matched objects each singleton
  occupies exactly four bytes per slot and has a separate four-byte guard. Their ten singleton storage
  ranges are disjoint. Two `branchnop` records remain: `Pane::UnbindAnimationSelf` at +0x6c and moved
  `SetString` at +0x2c. The latter is inherited, not a new row.
- **Model records.** The v20 → v22 transition reopens all model users, not just R1. There are 46 units
  with 54 removed-callee records in the c050-r3 receipt. The additional R1 helper is `item_kind.c`; the
  two additional `InputRectangle` callers share an existing helper.
- **L1:** `func_00203a68` (2,540 B) in `descriptors_question_prompts.cpp` has one literal rebinding.
- **U1:** 28 functions in 25 units (2,972 B). All 21 scene destructors, `scene_base_dtor.cpp`,
  `lyt_Window_dtor.cpp`, `gfx_LookAtTargetViewUpdater_dtor.cpp` and the four functions of
  `tag_processors.cpp` (two destructor pairs) re-MATCH. The 26 L1/U1 units are C++ and require manual
  contract review.
- The fresh receipt has 55 removed-callee records in 47 units. The inherited 54 agree, including
  `InputRectangle`. U1 has 26 authorisations, 26 matching witnesses, 26 removed special members and
  26 section rewrites. The U1 records and literal rebinding agree with the base after excluding object paths
  and section indices. There are no T3 authorisations, witnesses or actions.

## Caller-contract audit (`tools/argcheck.py`)

The serialized audit exits **2**, not a clean whole-tree result. Compared by function, kind, registers and
issue sites against the c050-r3 provisional audit, it adds **no issue** and removes none. No required
function is flagged. Both runs report the same two C parse failures in `category_variadic.c` and
`question_bank_set_category_pattern_members.c`. C++ bodies are not parsed. A C declaration can still
provide prototype evidence for a C++ unit; 63 of the 125 required functions have no audited prototype.

| Ledger | Functions | Issues | Flagged | Notes | Unchecked functions |
|---|---:|---:|---:|---:|---:|
| seq 43 + c050-r3 | 3,272 | 101 | 59 | 578 | 986 |
| plus c052 | 3,291 | 101 | 59 | 582 | 994 |

The four additional `declared_inputs_not_observed` notes concern the first parameter in two functions,
each counted at the shared declaration and the definition. No note disappeared.

- `func_0017a49c` (`game/item_text.h:53`): 44 direct sites in 30 callers. `func_0015fae4` forwards the page
  returned by `func_0017a4e8`; the audit looks for a separate write in the call-site window. The index is
  observed at all 44 sites, the optional change pointer at 42. The windows at `0x00161de0` and `0x001e1634`
  do not establish the third argument. The shared signature and the callee's conditional output store
  support keeping it; no claim that the local audit proves every caller.
- `func_001b4310` (`game/resource_runtime.h:207`): the sole site at `0x001eb850` in
  `ScreenResourceManager::onFinish` forwards the component that it has just checked for null.
- `func_001ad848`: both calls are from `func_00176c6c`, with indices 0 and 1. `func_00199d54`: 12 direct
  sites across `0x00104458`, `0x0010de68` and `0x00116f40`. The source names two examples; validity of
  all program and shader names is an inference.

None of the 28 new, moved or revised functions originates a flagged site. **Eleven** distinct sites
are in inherited R1 rows. In this single-receipt comparison nine sites are attributed to guard release
`func_00215ec4`. The object, destructor and module arguments belong to the preceding registration;
the guard takes a pointer. The two `func_001c09e8` display tails still call `func_0015e684` and
`func_00181700` with the same typed parameters. In neither case is an extra formal warranted.

## Carried post-review fixes

From **Post-review corrections (seq 42 finalize)** in `docs/known-issues-c049-wave7.md`. The cleanup users
were matched independently. The composed build covers the broader header closure.

| Item | Source | Change |
|---|---|---|
| a-F02 | `include/game/cleanup_registry.h`, `src/retries/func_001d995c.cpp` | `CleanupContext::heap` is `nw::ut::FrameHeap *` in C++ (opaque `struct FrameHeap *` in C, as `region_heap.h`); the C declaration of `func_001383e8` is removed and `func_001d995c` calls `context->heap->Alloc(...)`. The reviewer's probe form; the three affected units (`func_001d995c`, `func_001d9ce4`, `func_001d9ca0` (C)) re-MATCH. |
| a-F01 | `include/nw/ut/ut_Inlines.h` | Notice sentence corrected (comment only). |

Not addressed (no byte effect; recorded notes only): a-F03/b-F01 and b-F02 concern c049's own document; the
c049 notes on `func_001c218c`, the FrameHeap substitution wording, `TopBgPanel`, `CommandCapture` and
`ResetStateData`.

## Targets not packaged

| Item | Reason |
|---|---|
| `nw::lyt::GroupContainer::~GroupContainer` `0x001cc1e4` (round 3) | Excluded: depends on a separate change to `nw/ut/ut_LinkList.h`. |
| fable-lane3 `round3_remaining`, `round2_remaining`, leads | Near misses and blocked targets, not matches. |

Of the 19 new functions, the 15 other round-2 matches and all three firm round-3 matches also match
under v20. `func_0017a49c` needs the later rule.

## Inline consistency and repeat validation

`c052-fable-wave2` was not accepted. The two independent reviewers both reproduced all
125 rows. `astra-c052-b` F01/F02 found that ten constructors and the native textbox capacity
accessor were defined inline but declared without `inline` in other translation units. Matching
bytes do not excuse this cross-unit C++ defect. The four game headers and `lyt_TextBox.h`
now declare the eleven members inline. Each constructor is defined before construction of its
sole local static in that owner's getter; only `SetStringImpl` uses the native capacity accessor.
The compiled destructors and the two-argument string setter must see the inline declarations
too. A new use outside those units would need the definition made visible there. No constructor
or capacity getter earns additional credit. `astra-c052-a` F01: `00116f40` is `game`; only the
new callee `00199d54` uses `middleware`.

The diagnostic comparisons below are from the original proposal, not substitutes for R2
receipts. The R2 preparation and its independent reviews must cover the corrected tree.

## Prior comparison (seq 43 + c050-r3 + c052)

- Independent `tools/match.py` under v22, literal v1: **125/125 mandatory rows** in 119
  credited units (28 directly affected and 97 inherited model users). Supplied 47 uncredited
  helper units and the required shared caller of `TU924_reset_optional` when matching
  `scene_12_init.cpp` in isolation. The additional five controls `func_001d9ca0`, `func_001d9ce4`,
  `func_001cfdac`, `func_001cff50`, `func_001f01a0` also match. Total 124 units, 130 distinct
  functions. All 156 nonempty executable sections agree with their corresponding full-build
  objects. This is not a claim of full object-file identity.
- Under v20, 27 of the 28 directly affected functions match. `func_0017a49c` is refused
  on elimination of `menu_item_kind`; the selected v22 run covers this case.
- `tools/interfaces.py check --allow-unchecked-cpp`: 3,142 units, 1,987 checked, 1,155 C++
  unchecked except for class-definition agreement. No disagreements or policy findings. The 119
  reviewed owners are 38 C and 81 C++ units. The paired caller audit is qualified above.
- `tools/readability_report.py --check`: PASS.
- Fresh build `pk-c052-fable-wave2-on-r3-try1`: **PASS**, 3,142 units, **3,291 / 4,545
  functions; 455,832 / 1,120,082 B**. All three checks pass: `credited_functions_exact`,
  `code_bin_identical` and `exefs_code_identical`. No cached units. Receipt SHA-256
  `49c5504a6025b23ec2c530a4241b9438327687a8a9c2f1fd50c168196ab1b67e`.
  Composed ledger SHA-256 `87090ae8e86b0b9094e159f44acfba43e7b8687377da8ae8dc912d94606a1149`.
  Compared the source, object and header hashes (842 header paths, 601 resolved files),
  names, ledger, catalogue, profiles and models.
- Resolver-only references: **250 → 279 edges**. `FrameHeap::Alloc` removes one address call
  from `func_001d995c` to `func_001383e8`. The ten singleton getters each add three runtime
  aliases: `__aeabi_atexit` → `src/wave2/func_00164ebc.c`, `__cxa_guard_release` →
  `src/wave4/func_00215ec4.c` and `__dso_handle` → `src/sdk/crt/crt_entry.c`. No new binding is
  used for those references. `SetStringImpl` has a native definition. `wcslen` and
  `UnbindAnimationLink` have no credited provider here.

## Header-dependent units (R2)

The R2 edit adds `lyt_TextBox.h`: its 382 consumers were already in the set, including 12
that previously saw only a comment change. Compiler dependencies, not a textual scan: **2,271 units / 2,395 functions**. Counts overlap
between headers. Of these units, 21 are candidates including the helper, seven are revised
(`gfx_shader_program_build.c` reaches none), and 83 are inherited model users. The other 2,125
credited units have 2,279 functions; 35 additional units are helpers. For 157 units the only
change reached is the `ut_Inlines.h` comment. Rechecking the fresh objects with their actual
companions covers all these units, plus the other eight model users and one direct revision.

| Header | Compiled dependents |
|---|---:|
| `include/game/input.h` | 2,073 |
| `include/game/selection_collections.h` | 895 |
| `include/game/screen.h` | 887 |
| `include/nw/ut/ut_Inlines.h` | 803 |
| `include/game/w11_control.h` | 496 |
| `include/game/messages.h` | 421 |
| `include/nw/lyt/lyt_TextBox.h` | 382 |
| `include/game/text.h` | 175 |
| `include/game/category_progress.h` | 48 |
| `include/game/display_groups.h` | 41 |
| `include/game/layout.h` | 13 |
| `include/game/sound_cache_registration.h` | 5 |
| `include/game/cleanup_registry.h` | 3 |
| `include/game/gl_names.h` | 1 |

## Coordination

The `game/category_progress.h` and `game/selection_collections.h` declarations from seq 43 are
retained. This proposal does not include `GroupContainer` destruction or changes to
`nw/ut/ut_LinkList.h`. It assumes the corrected sound stage and its two Bank lifetime sites.

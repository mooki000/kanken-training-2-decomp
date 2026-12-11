# Known issues — `c046-wave6`

## Scope

Functions checkpoint for the staged-but-unpackaged author matches of the mid-nm1..5, big-nm1, big-nm2 and
close-nm1..3 lanes that are neither credited nor already in `c045-astra-wave-r2`, plus a review of opus-lane1's two
staged matches (both dropped, see **Targets not packaged**). It also folds in the c045-r2 post-review fixes
(**c045-r2 post-review fixes**, below). **Base:** finalized seq 38 (`c045-astra-wave-r2`, finalize `98b917059`) on
seq 37 (`c042-snd-native-family-r3`, `eae251c62`) on seq 36 (`c040-names-rehome-r4`). Every gate and the candidate
build compose `config/matches.json` (seq 38) **plus** this checkpoint's candidate file: 3,156 units, 3,241
functions. That ledger is unit-for-unit identical to the earlier compositions of seq 37, c045-r2 and c046, and of
seq 36, c042-r3, c045-r2 and c046. `config/names.json` is seq 38's file plus this checkpoint's seven renames; no
added line uses either `SoundPreparationParameters` key that c042-r3 dropped.

**Seq 36–38 check.** No new unit or deleted header of this checkpoint is a source or destination of c040-r4's 125
moves (or its 10 undone moves), c042-r3's 117 moves or c045-r2's 12 moves. Two revised units are move
destinations, and both are edited at that destination, which is their seq 38 path:
`user_setup_scene_apply_action_list.cpp` (`func_0016c0f8`, moved there by c040-r4) and `ui_transform_cache.c`
(`func_00174454`, moved there by c045-r2). Every other revised unit is also edited at its seq 38 path. No added
line, name evidence or note uses any of the 26 names c040-r4 dropped. The 65 R1 rows (below) keep their caller
paths in this composition.

Proposes **9 new functions / 1,824 bytes**. This is a candidate, not finalized credit. Frozen profiles only:
6 game, 3 middleware; these are successful selections, not uniqueness or historical compiler claims. Linker
`armlink5-inline-branchnop-v20`, literals `anonymous-string-records-v1`. Over seq 38
(3,232 / 441,980 B) the candidate is **3,241 / 4,545 functions (71.31%), 443,804 / 1,120,082 B (39.62%)**.
By intake: mid-nm3 2 / 316 B, mid-nm5 3 / 536 B, big-nm1 4 / 972 B. Sizes are catalogue extents
(`config/catalogue.json`). No NintendoWare or CTR-SDK internal is named, renamed or moved: every new library
function keeps its address name, and no unit moves.

## New functions

| Function | Bytes | Profile | Source | Notes and qualifications |
|---|---:|---|---|---|
| `func_0014b358` | 224 | middleware | `src/sdk/apt/apt_capture_tile_24bit.c` | [INFERENCE] APT framebuffer capture: reorders one 8x8 tile of packed 24-bit pixels. The transfer dispatcher `0x00180a4c` builds the word offsets and selects this callback or the accepted 16-bit sibling `func_0014b2e8` (same four-argument interface; no direct call site). Output-shaping: explicit 16-bit masks on both halves of output word five (commented). |
| `func_001c1970` | 112 | game | `src/game/extra/prompt_manager_finalize.cpp` | PromptManager teardown registered by the accepted getter `func_0016e270` (`register_prompt_manager_cleanup`); returns its receiver. File-local helpers keep the `(owner, index)` shape of the accepted sibling `func_001c1600`. **Qualification (one spelling):** `if (owned) free_handle(owned);` inside the enclosing `if (owned)`. The image contains both tests; ARMCC keeps an explicitly repeated test but folds the test of a delete-expression and of a null-checking inline helper (both give 104 bytes), so the original spells out a null-checked free inside a guard (commented in source). |
| `func_00183ff8` | 228 | middleware | `src/sdk/gx/gx_gl_get_framebuffer_attachment_parameter.c` | [INFERENCE] GL framebuffer attachment query over the existing `Framebuffer`/`FramebufferAttachment` model (`render_state.h`): colour slot by default, depth and depth-stencil slot 1; object name tested before the internal kind; one short-circuit guard for the cube-face query. The target argument is unused (callers pass `GL_FRAMEBUFFER`). Three call sites in the accepted `func_00130e24`. |
| `func_00193a8c` | 104 | game | `src/sdk/gx/gx_frame_buffer_flush_invalidate.c` | [INFERENCE] Queues the PICA frame-buffer flush (register 0x111) and invalidate (0x110) writes on the shared command cursor. Output-shaping: each pair open-coded with the cursor advanced after every word and the room test repeated (commented). The word stores go through `(unsigned *)` conversions of the canonical byte cursor `data_00242fc8` (`game/command_buffer.h`); see **Command cursor** below. |
| `func_00165420` | 304 | game | `src/nw4c/lyt/window_right_top_texcoords.cpp` | Right-top twin of the c045-r2 bottom-corner helpers `func_001651b8`/`func_001652ec` (upstream `GetRTTexCoord` in `lyt_Window.cpp`, pinned `15ddb5632`; SPDX and dated modification notice). Address name only, declared beside its twins in `texture_coordinates.h`; four call sites in uncredited `Window` code. Output-shaping: the two anchor coordinates are converted to `f32` once before the chained stores (the upstream implicit conversion does not reproduce the retail order; commented). |
| `func_00175ab8` | 212 | game | `src/engine/layout/display_set_handle_color.c` | Display handle colour: stores four byte channels in the `W8DisplayHandle`, then dispatches the cached bytes by display type to the existing byte-channel setters. The `screen.h` prototype now takes `unsigned char` channels (below). No range check on the slot index; the credited callers pass 0..14 of 32 (no defect claimed). |
| `func_0018c874` | 200 | middleware | `src/sdk/gx/gx_gl_alloc_cube_texture.c` | [INFERENCE] GL driver texture object for a cube-map name (0x1cc bytes: shared sampler parameters plus six 0x44-byte face bindings) in the GL allocator's FCRAM area; a driver object, not the nw::gfx `ResCubeTexture` resource. Output-shaping: post-clear defaults in image order (mag before min, maximum before minimum LOD) and the chained three-float reset (commented). Callers uncredited. |
| `func_001ae908` | 220 | game | `src/game/common/touch_panel_constructors.cpp` | `W19SelectionPanel::W19SelectionPanel()`: the statistics panel built by getter `func_001ada1c` (BL `0x001ada44`) and published at ScreenResourceManager +0x88. One mask word, 25 four-byte `SelectionCell` allocations (kept if already present), 12 `InputSnapshot` allocations. |
| `func_001b6310` | 220 | game | `src/game/common/touch_panel_constructors.cpp` | `CharacterPanel::CharacterPanel()`: the character panel built by getter `func_001b50bc` (BL `0x001b50e4`) and published at +0x7c. Same mask/slot helper with 27 full 0x34-byte `WidgetSlot` allocations, then two `InputSnapshot` allocations at +0x84. |

Panel qualifications (both rows, commented in source and in `input.h`): the mask/slot initialization is one
inline template helper and the input allocation a separate loop; the word count is the quotient
`(bits_per_word + 31) / 32` of the stored width and only mask word 0 is cleared. Each `InputSnapshot` construction
stores its rectangle twice: first through a four-float `InputRectangle` constructor whose returned `this` the
caller consumes (an 8-byte helper that v20 removes, R1, defined in the candidate-only unit
`src/models/touch_panels/input_rectangle_ctor.cpp`), then through the retained setter `func_001670e4` (call site
inlined by v20, body credited at `0x001670e4`). Both callee identities are **[INFERENCE]** from the VFP inputs,
the subobject offset and the store pattern. The new unit has no ARMCC extension.

**Command cursor.** `data_00242fc8` is declared once, `unsigned char *` (`game/command_buffer.h`), because its
users advance it by byte counts. `func_00193a8c` converts the pointer value for its word stores; it declares no
second view of the object. The accepted `func_001306c8` does the same (`(unsigned *)data_00242fc8` passed to
`func_0018423c`), and the c016-r2 review recorded that a local conversion of this pointer value is not a second
declaration of the pointer object. The native `__cb_current_command_buffer` view in
`include/nw/gfx/gfx_GlImplement.h` (bound to the same address) is not used by any c046 unit.

## Shared layouts and revised interfaces

Field widths below agree with every credited access.

- `include/game/screen.h`: `func_00175ab8` takes `unsigned char red, green, blue, alpha` (was `int`): the setter
  stores bytes and forwards them to byte-channel callees; the twelve credited calling units pass constants, and
  `TitleScreenScene::onUpdate` (`scene_01_update.cpp`) an `unsigned char` alpha. `WidgetSlot` gains a C++-only default constructor clearing the event
  pointer (the `CharacterPanel` constructor's `new WidgetSlot` clears only +0).
- `include/game/render_state.h`: `struct TextureParameters` and `struct TextureBinding` move here from identical
  local copies in the accepted `gx_gl_alloc_texture_object.c` and `gx_gl_release_texture_binding.c` (duplicate
  type definitions removed; layouts unchanged). `func_00183ff8` is declared here; the accepted caller
  `func_00130e24` drops its local declaration (interfaces policy: no inline declaration of a credited function).
- `include/game/input.h`: `InputRectangle` declares a default and the four-float constructor; `PointerState`
  declares its constructor and `clear()` (previously the duplicate `ControlTriplet`); `func_001670e4` is declared
  here (moved from `animation.h`, which includes `input.h`); `InputSnapshot` (0x24 pointer state + 0x10 rectangle
  + state word = 0x38, the allocation size) gets the inline constructor described above.
- `include/game/animation.h`: `func_001670e4` declaration removed (moved).
- `include/game/character_panel.h`: `reserved84[0x0c]` becomes `struct InputSnapshot *inputs[2]` (+0x84, word stores
  by the constructor) and `unsigned char input_enabled` (+0x8c, byte stores by the two existing input-enable
  setters) plus `reserved8d[3]`; `CharacterPanel()` declared.
- `include/game/selection_components.h`: `W19SelectionPanel::slots` are `struct SelectionCell *[25]` (four-byte
  allocations whose only field is the event pointer; was `WidgetSlot *`, 0x34 bytes); includes
  `selection_collections.h`; `W19SelectionPanel()` declared.
- `include/game/texture_coordinates.h`: declares `func_00165420` beside its twins (dated modification line).
- `include/game/control_triplet.h`: **deleted**. `ControlTriplet` was a second model of the 0x24-byte
  `PointerState` (same bytes, field names from the accepted touch sampler `func_00170418`).
- `include/game/screen_actions.h`: `ScreenActionOwner` **deleted** (c045-r2 post-review fix, below);
  `func_0016c0f8` is declared on a forward-declared `struct UserSetupScene`. `ScreenAction` and the two slot helper
  prototypes are unchanged. One includer.

## Revised existing units (in place, re-MATCH)

Eight units are revised for this checkpoint's own functions (table). Ten more are revised for the c045-r2
post-review fixes and are listed in the next section; all 18 re-MATCH and no credited byte changes.

| Source | Functions | Profile | Change |
|---|---|---|---|
| `src/sdk/gx/gx_gl_alloc_texture_object.c` | `func_0018c93c` | game | Local `TextureParameters`/`TextureBinding` removed; uses the `render_state.h` definitions. |
| `src/sdk/gx/gx_gl_release_texture_binding.c` | `func_0018c9d4` | middleware | Local `TextureBinding` removed. The unverified `ORIGINAL BUG:` (no null check) is withdrawn: its nine callers are uncredited, so reachability is not established; a plain note remains. |
| `src/wave3/func_00130e24.c` | `func_00130e24` | game | Local `func_00183ff8` declaration removed (now in `render_state.h`). |
| `src/wave18/func_001670a8.cpp` | `func_001670a8` | game | `ControlTriplet::clear` → `PointerState::clear` with `PointerState` field names; same stores. |
| `src/wave18/func_00170388.cpp` | `func_00170388` | game | `ControlTriplet()` → `PointerState()`; same stores. |
| `src/game/record/record_statistics_panel_prepare.c` | `func_001ae2e4` | game | Slot locals typed `SelectionCell *`. Its unreachable `ORIGINAL BUG:` (outer loop continuing past index 12 when `word_count > 1`) is withdrawn: the constructor `func_001ae908` gives the panel one mask word. |
| `src/game/dictionary/idiom_dictionary_set_layout.cpp` | `func_0016c60c` | game | Writes `panel->input_enabled` instead of `reserved84[8]` (same byte). |
| `src/models/func_001b8908/panel_accessors.c` | (R1 helper, no credit) | game | `L034_set_input_enabled` writes `input_enabled` (same byte); witnessed by its caller `func_001b8908`. |

New candidate-only helper unit (no credit): `src/models/touch_panels/input_rectangle_ctor.cpp`.

## c045-r2 post-review fixes

Folded in from **Post-review corrections (seq 38 finalize)** in `docs/known-issues-c045-astra-wave-r2.md`
(reviews `claude-c045r2-a`/`-b`; their probes are in `scratch/review/c045-astra-wave-r2/claude-c045r2-{a,b}/probes/`).
As directed, a-F04 (`CameraViewUpdater::s_TypeInfo` kept as the game global `data_002437c4`) waits for a type-info
checkpoint. b-F04's notes concern only the c045-r2 document and candidates file.

| Source | Functions | Profile | Finding | Change |
|---|---|---|---|---|
| `src/engine/layout/display_data_set_part_color.c` | `func_0015e998` | game | a-F01, a-F03 | Receiver `struct BoundDisplayObject *`; writes `bindings[index]` (`DisplayBinding`) and passes `payload.link`. Output-shaping comment on the stored-channel arguments. |
| `src/engine/layout/display_data_set_part_alpha.c` | `func_0015e96c` | game | a-F01 | Same retype as its colour sibling; `[INFERENCE]` role comment added. |
| `src/game/scenes/user_setup_scene_apply_action_list.cpp` | `func_0016c0f8` | game | a-F02, b-F02 | Takes `UserSetupScene *`; passes `scene->slots19->handles`; tests `(scene->profile.code & 1) != 0`. |
| `src/engine/system/vram_allocator_allocate_bank_zero.c` | `func_001177a0` | middleware | a-F03, b-F03 | Shaping comment only. |
| `src/game/common/ui_transform_cache.c` | `func_00174454`, `func_00170f20` | game | a-F03, b-F03 | Shaping comment only. |
| `src/game/question/question_record_get_position_id.c` | `func_001e3420` | game | a-F03, b-F03 | Shaping comment only. |
| `src/engine/graphics/render_object_slots_destroy_all.cpp` | `func_00102474` | game | b-F03 | Shaping comment only. |
| `src/sdk/misc/ac_ipc_00240042_add_deny_ap_type.c` | `func_0013e2b8` | game | b-F03 | Shaping comment only. |
| `src/sdk/snd/ndsp_publication_event_init.cpp` | `func_001f5944` | game | b-F03 | Shaping comment only (merged into the function's comment block). |
| `src/engine/layout/screen_create_masked_slots.c` | `func_0017697c` | game | b-F01 | Unreachable `ORIGINAL BUG:` replaced by the precondition note used in `exam_frame_slots_init.c`. |

- **a-F01.** The only caller of `func_0015e998`, `0x001eb95c`, passes the same pointer to the accepted
  `BoundDisplayObject *` functions `0x001815a8`, `0x0015e684`, `0x00170014` and `0x0016fff8`. Every offset both
  setters use is a `DisplayBinding` field: the colour bytes at +0x10..+0x13 and the text surface `payload.link`
  at +0x28. `DisplayData`/`DisplayPart` are **not retired**: four other accepted units still type their receivers
  on them. `func_0015e49c`, `func_0015e5c4` and `func_0015e624` reach `DisplayPart::surface` (+0x28);
  `func_0016f4ec` (also called from `visual_owner_align_items.c`) reaches `DisplayPart::container` (+0x1c), which
  `DisplayBinding` types as `holder`. Retyping them would need their callers checked and that +0x1c member
  reconciled. That is outside these fixes, so this is a disclosed second model and not a claim that the objects
  differ. Paths are unchanged: the accepted `BoundDisplayObject` setters `display_data_set_{top,bottom}_color.c`
  already use the `display_data_` prefix.
- **a-F02 / b-F02.** The receiver is the scene (`UserSetupScene_Update` `0x001bf018` passes `r4`, its scene).
  `profile.code` is the `unsigned short` at +0xbc + 0x32 = +0xee; bit 0 compiles to the same `ldrb` as the old byte
  view. `ScreenActionOwner`, with its `top_slots` duplicate of `UserSetupScene::slots19`, is deleted. The c045-r2
  statement that the view had to stay until `profile.code` is understood no longer applies.
- **a-F03 / b-F03.** Each comment states a spelling that a probe confirms is output-shaping: changing only that
  spelling mismatches. `001177a0`: literal bank 0 → +0xd. `0015e998`: incoming arguments → 0x48/0x44.
  `00170f20`: no co-located getter → +0x0. `001e3420`: one expression → +0x18. These four are reviewer-a probes.
  The packager's private `scratch/pk/c046/probes/` add three more. `00102474`: array indexing in the call, or an
  explicit null test, `Destroy()` and clear → +0xd. `0013e2b8`: static-buffer slot set up before the request
  words → 0x5c/0x60. `001f5944`: initialization and registration inline → 0x2c/0x28.
  **Correction to c045-r2:** its candidate reason for `0013e2b8` also calls the 64-bit temporary and the
  success-only reply read code-shaping. They are not: an `unsigned[2]` save and a conditional-expression reply
  both MATCH, so neither is commented as shaping.

## Name bindings

Seven renames, no other name change (−7 / +7): the stale c010 spellings of the two panel constructors had no type
in the tree, and `ControlTriplet` is retired with its header.

| Removed | Added | Address | Evidence |
|---|---|---|---|
| `_ZN14ControlTriplet5clearEv` | `_ZN12PointerState5clearEv` | `001670a8` | [INFERENCE] Clears the three bool/point pairs of the 0x24-byte `PointerState` updated by `func_00170418`; callers `0x001e8bec`, `0x001e94f0`, `0x001e9ed0`. |
| `_ZN14ControlTripletC1Ev` / `C2Ev` | `_ZN12PointerStateC1Ev` / `C2Ev` | `00170388` | [INFERENCE] Constructs the same object: first member of each `InputSnapshot` (BLs at `0x001ae984`, `0x001b638c`) and of the list items (`game/list_controller.h` +0x0c). |
| `_ZN16W22ResourceGroupC1Ev` / `C2Ev` | `_ZN17W19SelectionPanelC1Ev` / `C2Ev` | `001ae908` | [INFERENCE] Only caller `func_001ada1c`, the getter of the ScreenResourceManager +0x88 `W19SelectionPanel`; the body fills exactly that layout. |
| `_ZN21W22LargeResourceGroupC1Ev` / `C2Ev` | `_ZN14CharacterPanelC1Ev` / `C2Ev` | `001b6310` | [INFERENCE] Only caller `func_001b50bc`, the getter of the +0x7c `CharacterPanel`; the body fills exactly that layout. |

`readability_report.py --check`: PASS.

## Reopened R1 callers and compiler qualifications

Every `include/` change reopens all removed-helper callers: the **63** credited before this checkpoint
(unchanged rows) plus the **2 new** constructors, **65 rows / 29,056 B**. Each row is **QUALIFIED
[INFERENCE]**: the discarded callee symbol and source identity are witnessed by our separate compiled object and
exact caller comparison, not a symbol read back from the linked image. In the candidate build receipt the 63
existing rows equal seq 38's finalize receipt `accept/c045-astra-wave-r2/receipts/c045-astra-wave-r2-a.json`
in caller, rewrite rule, offset,
target, word, removed symbol and size. Columns: caller, source, removed helper(s) with byte offsets in the caller.

| Caller | Source | Removed helper and call offsets |
|---|---|---|
| `func_0010be58` | `src/models/func_0010be58/func_0010be58.c` | `result_failure_bits` (inline_insn: +0x24) |
| `func_00112628` | `src/models/linear_buffer/func_00112628.c` | `InitializeLinearBufferAllocator` (inline_insn: +0xc) |
| `func_00112b5c` | `src/models/linear_buffer/func_00112b5c.c` | `InitializeLinearBufferAllocator` (inline_insn: +0xc) |
| `func_001131d4` | `src/models/linear_buffer/func_001131d4.c` | `InitializeLinearBufferAllocator` (inline_insn: +0xc) |
| `func_00134190` | `src/wave20/func_00134190.cpp` | `destroy_text_writer_copy` (inline_nop: +0x60) |
| `func_0013f06c` | `src/models/func_0013f06c/func_0013f06c_unbound.cpp` | `frame_heap_release_lock` (inline_nop: +0xc); `frame_heap_release_unlock` (inline_nop: +0x90) |
| `func_0015f890` | `src/models/func_0015f890/func_0015f890.cpp` | `completeTextResourceDestruction` (inline_nop: +0x1c) |
| `func_0015f8f0` | `src/game/scenes/scene_12_question_setup.cpp` | `tier4_page_count` (inline_insn: +0x34); `r41279_item_identifier` (inline_insn: +0x12c, +0x148); `tier4_panel_set_answer_id` (inline_insn: +0x13c) |
| `func_00161650` | `src/game/scenes/scene_12_exit_impl.cpp` | `release_choice_transient` (inline_nop: +0x48) |
| `func_001616f8` | `src/game/scenes/scene_12_init.cpp` | `TU924_page_count` (inline_insn: +0x4c); `TU924_reset_prompts` (inline_nop: +0x74) |
| `func_00167284` | `src/wave19/func_00167284.c` | `register_animation_state_cleanup` (inline_nop: +0x34) |
| `func_001686dc` | `src/game/scenes/scene_11_question_setup.cpp` | `tier4_page_count` (inline_insn: +0x74); `tier4_item_hint_id` (inline_insn: +0x1c4); `r41279_item_identifier` (inline_insn: +0x250, +0x26c); `tier4_panel_set_answer_id` (inline_insn: +0x260) |
| `func_00168d14` | `src/models/func_00168d14/func_00168d14.c` | `set_character_panel_minimum` (inline_insn: +0x8c) |
| `func_00169018` | `src/models2/training_visibility/func_00169018.c` | `r41279_item_category` (inline_insn: +0x44) |
| `func_001690a8` | `src/game/question/question_handwriting_refresh_item.c` | `tier4_item_hint_id` (inline_insn: +0x34, +0x60); `tier4_item_hint_detail_text` (inline_insn: +0x44, +0x54); `tier4_item_name_count` (inline_insn: +0xf8, +0x114, +0x150) |
| `func_0016e270` | `src/wave12/func_0016e270.cpp` | `register_prompt_manager_cleanup` (inline_nop: +0x64) |
| `func_00171208` | `src/game/menu/my_kanken_fade_out_start.cpp` | `set_scene_index` (inline_insn: +0x4) |
| `func_00171994` | `src/game/training/training_fade_out_start.cpp` | `set_scene_index` (inline_insn: +0x4) |
| `func_00172e00` | `src/models/func_00172e00/transition-qualified-removed.cpp` | `set_completion` (inline_insn: +0x4) |
| `func_00173078` | `src/checkpoint12/intake-r29/final_func_00173078/func_00173078.cpp` | `item_page_kind` (inline_insn: +0x40) |
| `func_001730ec` | `src/models/func_001730ec/func_001730ec_removed.c` | `w19_item_category` (inline_insn: +0x40); `w19_item_value` (inline_insn: +0x54) |
| `func_00176e24` | `src/engine/scene/scene_release_components.c` | `release_deferred_list20` (inline_nop: +0x10); `release_deferred_list16` (inline_nop: +0x1c) |
| `func_00179ad8` | `src/game/question/question_choice_text_controller.c` | `tier4_item_hint_id` (inline_insn: +0x40, +0x6c); `tier4_item_hint_detail_text` (inline_insn: +0x50, +0x60); `tier4_page_count` (inline_insn: +0x108); `tier4_item_name_count` (inline_insn: +0x1a4, +0x1f4) |
| `func_001819f4` | `src/wave18/func_001819f4.c` | `register_drawing_input_cleanup` (inline_nop: +0x34) |
| `func_00185bfc` | `src/wave7/func_00185bfc.c` | `register_stream_manager_cleanup` (inline_nop: +0x34) |
| `func_00185d1c` | `src/wave4/func_00185d1c.c` | `register_object_manager_cleanup` (inline_nop: +0x34) |
| `func_001916e8` | `src/wave7/func_001916e8.c` | `register_stream_manager_cleanup` (inline_nop: +0x34) |
| `func_001a00f8` | `src/models/func_001a00f8/func_001a00f8.c` | `r4040_transition_active` (inline_insn: +0x28) |
| `func_001a0250` | `src/game/scenes/scene_07_init.cpp` | `initialize_selector` (inline_nop: +0xb8); `initialize_handle_panel` (inline_nop: +0xc4); `initialize_category_panel` (inline_nop: +0xf8) |
| `func_001a2814` | `src/models/func_001a2814/func_001a2814_tu.cpp` | `tu441_update_secondary` (inline_nop: +0x38) |
| `func_001a3ee0` | `src/models/func_001a2814/func_001a2814_tu.cpp` | `tu441_transition_active` (inline_insn: +0x28) |
| `func_001a40bc` | `src/game/scenes/scene_09_init.cpp` | `initialize_selector` (inline_nop: +0x84); `initialize_handle_panel` (inline_nop: +0x90); `initialize_category_panel` (inline_nop: +0xc4) |
| `func_001a8048` | `src/models/transition_setters/func_001a8048_value_setter.c` | `transition_active` (inline_insn: +0x28) |
| `func_001a8224` | `src/game/scenes/scene_08_init.cpp` | `initialize_selector` (inline_nop: +0x74); `initialize_handle_panel` (inline_nop: +0x80); `initialize_category_panel` (inline_nop: +0xb4) |
| `func_001ab680` | `src/game/scenes/scene_10_flow.cpp` | `tier4_pageset_set_content` (inline_insn: +0x5a8, +0x6bc) |
| `func_001ac040` | `src/game/scenes/scene_10_init.cpp` | `initialize_selector` (inline_nop: +0x64); `initialize_handle_panel` (inline_nop: +0x70); `initialize_category_panel` (inline_nop: +0x94) |
| `func_001ae908` | `src/game/common/touch_panel_constructors.cpp` | **new:** `_ZN14InputRectangleC1Effff` (inline_insn: +0x94) |
| `func_001b0978` | `src/game/scenes/scene_04_init.cpp` | `initialize_handle_panel` (inline_nop: +0x15c); `initialize_category_panel` (inline_nop: +0x180) |
| `func_001b48c8` | `src/checkpoint10/func_001b48c8.c` | `register_sound_resource_cache_cleanup` (inline_nop: +0x34) |
| `func_001b6310` | `src/game/common/touch_panel_constructors.cpp` | **new:** `_ZN14InputRectangleC1Effff` (inline_insn: +0x94) |
| `func_001b8424` | `src/game/dictionary/kanji_dict_detail_step.c` | `tier4_menu_row_selected` (inline_insn: +0x334, +0x348) |
| `func_001b8908` | `src/models/func_001b8908/func_001b8908_removed.cpp` | `L034_set_input_enabled` (inline_insn: +0x40, +0x1c8); `L034_get_selected` (inline_insn: +0x1d0, +0x1e4) |
| `func_001b8c14` | `src/game/scenes/scene_15_init.cpp` | `initialize_selector` (inline_nop: +0xb0); `initialize_handle_panel` (inline_nop: +0xc8); `initialize_category_panel` (inline_nop: +0x130) |
| `func_001b9f18` | `src/models/func_001b9f18/func_001b9f18.cpp` | `scene_drawing_state` (inline_insn: +0x204) |
| `func_001ba338` | `src/game/scenes/scene_02_init.cpp` | `initialize_user_geometry` (inline_nop: +0xc0) |
| `func_001bbfc4` | `src/game/scenes/scene_16_detail_update.cpp` | `tier4_menu_row_selected` (inline_insn: +0x1c8, +0x1dc) |
| `func_001bc5ac` | `src/game/scenes/scene_16_init.cpp` | `set_message_layout_ready` (inline_insn: +0x70); `initialize_selector` (inline_nop: +0xbc); `initialize_handle_panel` (inline_nop: +0xd4); `initialize_category_panel` (inline_nop: +0x13c) |
| `func_001bd68c` | `src/models/func_001bd68c/func_001bd68c.cpp` | `r41262_drawing_state` (inline_insn: +0x204) |
| `func_001bdc7c` | `src/game/scenes/scene_17_init.cpp` | `initialize_selector` (inline_nop: +0x64); `initialize_handle_panel` (inline_nop: +0x7c) |
| `func_001c09e8` | `src/game/user/user_setup_name_input_update.c` | `scene_drawing_state` (inline_insn: +0x218) |
| `func_001c21c8` | `src/game/menu/menu_calendar_view_get_instance.cpp` | `register_display_collection_cleanup` (inline_nop: +0x8c) |
| `func_001ddde4` | `src/models/func_001ddde4/func_001ddde4.c` | `r41279_item_identifier` (inline_insn: +0x68); `r41279_item_category` (inline_insn: +0x128, +0x164) |
| `func_001ddfb4` | `src/game/question/question_handwriting_toggle_answer_view.c` | `r41279_item_category` (inline_insn: +0xb4); `r41279_item_identifier` (inline_insn: +0x218, +0x234); `tier4_panel_set_answer_id` (inline_insn: +0x228) |
| `func_001de2c0` | `src/game/question/question_prompt_header_init.c` | `tier4_page_count` (inline_insn: +0x38); `r41279_item_category` (inline_insn: +0x1e4) |
| `func_001dfcb0` | `src/game/training/training_item_category_step.c` | `r41279_item_category` (inline_insn: +0xa4) |
| `func_001e0afc` | `src/models/func_001e0afc/training_initialize_grouped_reset.cpp` | `TU924_page_count` (inline_insn: +0xb0); `TU924_reset_prompts` (inline_nop: +0x170); `TU924_reset_optional` (inline_nop: +0x228) |
| `func_001e30a0` | `src/game/training/question_handwriting_input_step.c` | `scene_drawing_state` (inline_insn: +0x13c) |
| `func_001e52a8` | `src/game/extra/name_edit_input_update.c` | `r41262_drawing_state` (inline_insn: +0x288) |
| `func_001e5d38` | `src/models2/counted_resources/func_001e5d38.cpp` | `w19_item_category` (inline_insn: +0x40) |
| `func_001e6df8` | `src/game/common/item_page_set_populate.c` | `set_item_page_limit` (inline_insn: +0xdc) |
| `func_001eade0` | `src/wave18/func_001eade0.cpp` | `register_style_owner_cleanup` (inline_nop: +0xc0) |
| `func_001ed874` | `src/models/func_001ed874/func_001ed874.cpp` | `initialize_selector` (inline_nop: +0x118); `initialize_handle_panel` (inline_nop: +0x124); `initialize_category_panel` (inline_nop: +0x164) |
| `func_001f580c` | `src/checkpoint10/func_001f580c_default.c` | `register_resource_service_lock_cleanup` (inline_nop: +0x14) |
| `func_00214d18` | `src/sdk/apt/apt_static_init.c` | `register_waitable_handle_cleanup` (inline_nop: +0x44) |
| `func_00216518` | `src/wave20/func_00216518.cpp` | `destroy_text_writer_copy` (inline_nop: +0x60) |

The R1 helper of `func_001b8908` (`src/models/func_001b8908/panel_accessors.c`) is revised in this checkpoint
(named byte, same store); its row is unchanged. The unchanged `func_0015f890` explicitly installs the `ItemPage`
dispatch table at `00223508` (`func_00172f50` consumes the destructor slot): qualified project-side table
reconstruction, not proof of the historical C++ type or a new native vtable alias. Existing removed or folded
helper meanings remain inferred.

Extension inventory: the nine new functions and the eight revised units use no ARMCC extension (no `__forceinline`,
`__inline`, `__declspec(noinline)`, `__softfp`, `__weak`, `__svc`, CP15 register, intrinsic, register pinning or
asm). Reopened unchanged R1 callers that keep a direct `__forceinline`: `func_001b8908`, `func_001bdc7c`,
`func_001c09e8`, `func_001e52a8`, `func_001b8424`; `func_00214d18` keeps `__schedule_barrier()`. Each such row
is QUALIFIED. `include/game/screen.h` keeps its existing `static __forceinline widget_display`; no new header
extension.

## Model uses, retained defects, and ABI adjudication

**v20 and literal v1.** Two new linker-rewrite rows, both in the new constructors (above): the R1 removal of the
`InputRectangle` constructor at +0x94 and the inlined call of the retained setter `func_001670e4` at +0xb0
(`inline_insn`, target `0x001670e4`, word `0xec800a04`). Every other function's rewrite rows, every literal
rebinding and every U1/special-member record in the candidate build equal seq 38's finalize receipt (checkout
paths normalized). No new anonymous literal rebinding, no U1 change.

**`ORIGINAL BUG:` comments.** None in any new function. Three retained claims are withdrawn in revised units: two
in the revised-units table, and `func_0017697c` (b-F01) in **c045-r2 post-review fixes**. No other revised unit
carries one.

**argcheck** (composed ledger, flock'd): exits 2 with a review list, like the seq 38 runs (c045-r2's composed run
and reviewer a's run on the finalized ledger, both 102 issues / 59 flagged / 593 notes). Summary: 3,241 functions,
103 issues, 60 flagged, 593 notes. With declaration line numbers ignored, the only change in issues or notes is one
new review candidate: `func_00193a8c` `void_result_consumed` at caller `func_0011d330` `0x0011d354`.
**Adjudicated false positive:** after the call the caller reloads `r0` under a predicate
(`ldrbne r0, [r4, #0x64f]`) before the predicated compare; the call's `r0` is never consumed. The panel
constructors, `func_00175ab8`, `func_00183ff8`, `func_0018c874`, `func_00165420`, `func_0014b358` and `func_001c1970`
have no issue or note. `func_001670e4`'s existing note (`s2` not observed) only moved from `animation.h` to
`input.h`. The c045-r2 post-review revisions add or remove no issue or note; `func_0015e998`'s existing `r3` note
(green loaded cross-block at `0x001eba48`) is unchanged by the retype.

**Inherited models (disclosed, not introduced here).** `game/command_buffer.h` and `game/material.h` declare
`data_00242fc8` as `unsigned char *`, `nw/gfx/gfx_GlImplement.h` as `unsigned *__cb_current_command_buffer`
(same address, used only by `src/nw4c/font_RectDrawer.cpp`); c046 uses only the first. The GL driver structures in
`render_state.h` are project C models of an unpublished driver ([INFERENCE] names).

## Targets not packaged

Staged rows of the ten lanes that are already in `c045-astra-wave-r2` (mid-nm1 9, mid-nm2 11, mid-nm4 4 including
`ResTexture::Setup` `001c74e8`, close-nm2 4, close-nm3 2) are not repeated. Dropped:

| Function | Bytes | Lane | Reason |
|---|---:|---|---|
| `func_0010e094` | 232 | mid-nm3 | `nw::lyt::GraphicsResource::GetResourcePath` matches only as the native member, which needs a new NintendoWare name binding; c046 names no library internal. The accepted constructor `0010e17c` also still models the object as the project `LayoutDrawStorage`. |
| `func_001431f0` | 220 | mid-nm3 | `nw::lyt::TexResource::Set` calls `ut::IsValidBinaryFile` natively: needs a new NintendoWare name binding and replacing two accepted C units (`func_001813a0`, `func_001db354`) by native moves. Excluded by the no-naming/no-moving rule; calling the C view instead would put a C shadow of `ut::BinaryFileHeader` under a native unit. |
| `func_0016ba0c` | 464 | big-nm1 | `ARCConvertPathToEntrynum`: five new NintendoWare/runtime name bindings, three moves of accepted ARC units into `lyt_Arc.cpp` and a field reorder in the pinned `lyt_Arc.h`. Excluded (library naming and moves). |
| `func_0016bbdc` | 300 | big-nm2 | Matches only as a file-static `nw::gfx::res::TexImage2D` kept by `__attribute__((used))` under a new NintendoWare name, while the three accepted callers reach the same address through the C alias `func_0016bbdc` in `graphics_resource_abi.h`: one function with two identities, an internal-linkage definition called from other units. The address-named `extern "C"` spelling differs by 19 bytes. |
| `func_0020e2a8` | 92 | mid-nm3 | Static initializer of six 64-bit constants; matches only with a binding of `__sti___29_gx_command_word_constants_cpp`, whose symbol embeds a project-chosen file name. The constants have no reader in the image besides the initializer (pool-word scan), so no area, file or class name is evidenced. |
| `func_0011f104` | 304 | big-nm1 | Model binding release: needs the display-slot binding retype of 35 accepted units (`screen.h`, `graphics_resources.h`, `radar.h`), including `src/wave13/func_00181100.cpp`, which c045-r2 (seq 38) revised. A shared-contract change out of proportion with one function; separate contract packet. |
| `func_001456e4` | 240 | big-nm2 | HOME-sign scene: calls the binders `0x00181520`/`0x001814e8`, whose parameter contract is unresolved (c045-r2 b-F01: their bodies match only with the string pointers typed `__softfp float`); declaring them locally as `uintptr_t`/`const char *` fixes a caller contract that disagrees with the only matching callee spelling. Also needs a new inferred R1 setter with an unused slot argument and a retype of accepted `func_00181588`. |
| `func_00216594` | 220 | mid-nm1 | As c045-r2: would bind `0016471c` natively beside the R1 caller `00216518`'s shadow model (and names a library internal). |
| `func_0014b54c` | 64 | mid-nm4 | As c045-r2: with the pinned inline `TevStage()` only its sole referencing unit can emit the out-of-line copy. |
| `func_0017fe04` | 92 | mid-nm4 | As c045-r2: Material C1 would add a second definition of the `Color8` C1 vector callback (`0014b438`). |
| `func_001016c4` | 32 | close-nm1 | Needs `__weak`, not an approved extension. |
| `func_00181520`, `func_001814e8` | 160 | close-nm2 | String pointers typed `__softfp float` (pun); pointer form mismatches. |
| `func_0017fc7c` | 144 | opus-lane1 | `nw::lyt::Material::SetTexCoordGenNum` (name already bound) matches only with a unit-local `inline` definition of the pinned header's protected member `Material::GetTexCoordGenAry()`, the per-unit inline redefinition of a header-declared member that c045 r1 failed on (a-F04/b-F08). The image keeps that member out of line: `0x0014d22c` is byte-identical (40 B) to the bound const twin `0x001f169c`, and is already credited as the C unit `src/engine/layout/layout_func_0014d22c.c` (`RenderParameterBlock` view). Retail `SetTexCoordGenNum` therefore inlines an out-of-line member of its own translation unit; the clean form adopts that accepted C unit natively as `Material::GetTexCoordGenAry()` in the same unit (a move and a name of a NintendoWare internal). A header-inline member contradicts upstream (`lyt_Material.cpp:323`) and the image; a non-member inline helper leaves 4 differing rows and a written-out offset 12. |
| `func_001401fc` | 96 | opus-lane1 | `nw::gfx::res::ResShape::Cleanup` dispatches through upstream's file-local `s_Shape_CleanupTable` at `data_002434f4` = {`func_001c8994`, `func_001c7f1c`} (pointer cells in the image). The staged unit declares the table locally and unsized (`extern "C" CleanupFunc data_002434f4[]`). Under the explicit-dispatch-table ruling every slot must have its provider's exact type, but slot 1 (upstream `ResParticleShape_Cleanup(ResShape)`, the 4-byte empty `func_001c7f1c`) is accepted as C `void func_001c7f1c(void *object)` (`src/wave3/func_001c7f1c.c`). A typed `void (*[2])(ResShape)` table in `game/resource_dispatch.h` (the `data_002434e4` precedent) needs that provider retyped to the native `ResShape` value, a C to C++ move of a NintendoWare internal; a mixed-slot table would pass a `void *` receiver. The two documented `SetFlags(DisableFlag(ref().m_Flags, …))` spellings are acceptable qualifications; the table alone blocks it. |

Not eligible: trial-profile matches only (`func_0011ffe0`, `func_00216ba8`, `func_0012f5a0`, `func_0012f608`;
CompilerGrid's `func_0014afac`, `func_0014b088`, `func_001af424`) and v22-only candidates (`func_001c6440`
RenderContext D1, `func_001b5214`). These are evidence, not credit.

## Gates (composed seq 38 + c046)

- `tools/match.py` (frozen profiles, v20, literal v1; R1 helper units as `--extra-source`): **MATCH** for all
  8 candidate units (9 functions), all 18 revised units (the 8 own revisions, `func_001b8908` with its revised
  helper, and the 10 post-review revisions), the twin `window_bottom_texcoords.cpp`, the 12 units calling
  `func_00175ab8`, and all 65 R1 callers. The only includer of `screen_actions.h` is the revised
  `user_setup_scene_apply_action_list.cpp`.
- `tools/interfaces.py check --allow-unchecked-cpp`: **3,156 units, 2,048 checked, 1,108 unchecked for C++
  declarations; 0 disagreements, 0 policy findings** (the first run's one policy finding, the inline
  declaration of `func_00183ff8` in `func_00130e24.c`, is fixed above).
- `tools/argcheck.py` (flock'd): as above; no new finding on c046 functions except the adjudicated false positive.
- `tools/readability_report.py --check`: PASS.
- One serialized fresh candidate build on this composition, `pk-c046-wave6-s38-try1`: **PASS, 3,241 / 4,545
  functions; 443,804 / 1,120,082 B**; credited extents exact, `code.bin` and recompressed ExeFS `.code`
  identical. It compiles every unit of the composed ledger, so every header dependent below re-MATCHes in it.
  Earlier compositions also passed: seq 37 + c045-r2 (`pk-c046-wave6-s37-try1`, before the post-review fixes),
  seq 35 + c040-r4 + c042-r2 + c045-r2 (`pk-c046-wave6-r4-try1`) and the one on c040-r3 (`pk-c046-wave6-try2`);
  `pk-c046-wave6-try1` was stopped by the packager before it ran and has no result.
- `git diff --check` clean; no ROM bytes, keys, disassembly or compilers committed.

## Header-dependent units

Nine changed or removed headers. Unique transitive includers in the candidate build (per-unit header hashes;
counts overlap): **1,951 units**.

| Header | Candidate includers |
|---|---:|
| `include/game/input.h` | 1,777 |
| `include/game/screen.h` | 878 |
| `include/game/animation.h` | 513 |
| `include/game/character_panel.h` | 137 |
| `include/game/selection_components.h` | 106 |
| `include/game/render_state.h` | 79 |
| `include/game/texture_coordinates.h` | 2 |
| `include/game/screen_actions.h` | 1 |
| `include/game/control_triplet.h` (deleted; former includers `func_001670a8.cpp`, `func_00170388.cpp`) | 2 |

`user_setup_scene_apply_action_list.cpp` now also includes `game/scene_classes.h`, which brings in `input.h` and
`animation.h`; that accounts for the one extra includer of each. It was already counted through `screen.h`.

The full per-header lists are in the packager's private `scratch/pk/c046/includers.json`.

## Post-review corrections (seq 39 finalize)

Both blind reviews (`claude-c046-a`, `claude-c046-b`) returned `PASS_WITH_QUALIFICATIONS` with no blocker or major finding. Open items, none with a byte effect:

- **a-F01 / b-F01:** `func_00175ab8` has two output-shaping spellings that are neither commented nor listed above: it dispatches the stored `handle->color[i]` bytes instead of the incoming arguments (the argument spelling compiles to 0xd0 against 0xd4), and keeping the helper separate (inlining it mismatches at +0x15).
- **b-F02:** the extension list above omits two reopened post-review units: `func_0013e2b8` (CP15 thread-local register, `__svc(0x32)`, `__schedule_barrier`, forced-inline IPC helpers) and `func_001f5944` (`__schedule_barrier`).
- **a-F03 / b-F03:** the caller-contract audit gives 103 issues / 60 flagged / 591 notes, not 593. `func_001670e4`'s "s2 not observed" note was not moved to `input.h`; it disappeared because the new constructors' call sites now supply s0–s3.
- **a-F02 / b-F05:** `func_00193a8c` casts the project's byte alias of the command-buffer cursor; the pinned `gfx_GlImplement.h` declares the native `__cb_current_command_buffer` as `unsigned *`, and the cast-free native form matches once `0x00242fcc` is bound to `__cb_current_max_command_buffer`. That retyping is left to a later packet. The remark above that the native view is used only by `font_RectDrawer.cpp` is wrong: that file declares its own upstream `int *` copy.
- **Notes:** `func_00165420` uses `static_cast<f32>` where its twins use `static_cast<u32>` (both match); `CharacterPanel` now has a C++ constructor while its destructor stays the C function `func_001b63ec`; the `PointerState` at +0x0c lives in the list group (`W6ListGroup`), not `W6ListItem`; `AllocationSystem` overlaps the separate `data_002429f8` declaration (`[INFERENCE]` upstream `__dmpgl_allocator`/`__dmpgl_deallocator`); `func_00130e24` keeps its local `RenderbufferValue` union.

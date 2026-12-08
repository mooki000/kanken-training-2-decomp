# Known Issues — `c041-drift-wave`

## Scope & Summary

`c041-drift-wave` is staged on main `d5d543abf` (finalized seq 34, `c043-nw4c-names-r3`: `3,167` functions /
`422,468 B`). It was first packaged on the reverted c043-r1 stage and is re-applied here by cherry-pick; no
c043-r1 content is carried (`config/names.json` was re-derived from the seq 34 file, below). It packages the
header-drift bucket of the v21 sweep (DriftPort: functions whose earlier MATCHing sources stopped compiling
against today's `include/`, re-ported to the current headers) and V21Sweep's two-function harvest packet.
Every MATCH below was re-run on this checkout under the live models **`armlink5-inline-branchnop-v20` +
`anonymous-string-records-v1`**, and every gate is composed over `config/matches.json` (seq 34) plus this
checkpoint's candidates (Packager Gates).

- **`24`** new functions, **`+12,704 B`** (per-function sizes from `config/catalogue.json`): `22` from
  DriftPort (`11,476 B`) and `2` from V21Sweep's packet (`1,228 B`). If finalized after seq 34 as prepared,
  progress would move from `3,167 / 4,545` functions (`69.68%`) and `422,468 / 1,120,082 B` (`37.72%`) to
  **`3,191 / 4,545` (`70.21%`)** and **`435,172 / 1,120,082 B` (`38.85%`)**. These are projected candidate
  totals, not LIVE progress; the candidate build `pk-c041r-drift-wave-try2` reports exactly these credited
  totals (Packager Gates).
- **`1`** new helper-only unit (`functions []`): `src/engine/layout/helpers/message_layout_set_ready.c`, the
  candidate-only setter removed by R1 inside `func_001bc5ac`.
- **Revised existing units (`16` functions, `2,816 B`, plus the helper-only `release_choice_transient.c`; all
  re-MATCH):** type and declaration follow-ups of the header changes (Revised Accepted Units), including the
  `ExamScene +0xe0` model adopted by integrator decision (one model with the queued `c045`).
- **Headers:** `18` modified (`include/nw/lyt/lyt_TextBox.h` and `17` under `include/game/`) and `1` new
  (`include/game/text_formatter.h`); no header removed (Reopened Scope: Headers).
- **`config/names.json`:** `+8` `[INFERENCE]` names (among them the retail
  `_ZN2nw3lyt7TextBox17AllocStringBufferEth`) and `4` stale readability labels retired; net `+4` entries
  (`2,044` -> `2,048`).
- **Projected readability** (`tools/readability_report.py` `compute`, seq 34 -> after this checkpoint; not
  LIVE): semantic names for creditable functions `1,520` -> **`1,521 / 4,545`** (`33.44%` -> `33.47%`); within
  credited matches `1,227 / 3,167` (`38.74%`) -> `1,235 / 3,191` (`38.70%`); units in subsystem folders `2,187 /
  3,098` (`70.59%`) -> `2,211 / 3,122` (`70.82%`); descriptive filenames `2,263` (`73.05%`) -> `2,287`
  (`73.25%`). The `+1` creditable name is `0x001b4870`; the other new function names sit at addresses that
  already had a label, and `0x0019198c` is a `multi_entry` catalogue row, not creditable. `8` of the `24`
  credited addresses carry a semantic name.

**Review footprint: `94` function rows** = `24` new functions (`7` of them new R1 callers) + `16` revised
existing functions (`2,816 B`) + `56` reopened R1 callers carried from seq 34 (`23,060 B`), less the `2` R1
callers that are also revised (`func_00161650`, `func_001dfcb0`); plus the name entries (evidence below).

### New functions

| Function | Size | Profile | Source | Author | Name / identity |
| --- | ---: | --- | --- | --- | --- |
| `func_0015e474` | 12 B | `game` | `src/engine/layout/display_set_link_scale.c` | drift-port | `func_0015e474` |
| `func_0015e60c` | 24 B | `game` | `src/engine/layout/display_pane_link_get_font_size.cpp` | drift-port | `func_0015e60c` |
| `func_0015ea0c` | 84 B | `sdk` | `src/engine/layout/display_set_binding_color.c` | drift-port | `func_0015ea0c` |
| `func_0015ecf4` | 864 B | `game` | `src/engine/layout/text_formatter_format_rich.c` | ultra-close-big-finisher (V21Sweep packet) | `func_0015ecf4` |
| `func_001608b4` | 2,444 B | `game` | `src/game/question/question_choice_answer_playback.c` | drift-port | `func_001608b4` |
| `func_001616f8` | 984 B | `game` | `src/game/scenes/scene_12_init.cpp` | drift-port | `QuestionChoiceScene::onInit` (new name) |
| `func_00162f9c` | 192 B | `game` | `src/game/scenes/scene_12_dtor.cpp` | drift-port | `QuestionChoiceScene::~QuestionChoiceScene` (D1 bound; D2 new) |
| `func_00167e08` | 220 B | `game` | `src/engine/layout/display_set_corner_color.cpp` | drift-port | `func_00167e08` |
| `func_0016c60c` | 996 B | `game` | `src/game/dictionary/idiom_dictionary_set_layout.cpp` | drift-port | `func_0016c60c` (label `IdiomDictionary_MainController`) |
| `func_0016e47c` | 336 B | `game` | `src/engine/layout/character_panel_set_slot_text.c` | drift-port | `func_0016e47c` |
| `func_0016e648` | 336 B | `game` | `src/engine/layout/character_panel_set_slot_char.c` | drift-port | `func_0016e648` |
| `func_00170c20` | 304 B | `game` | `src/engine/layout/text_widget_set_formatted_text.cpp` | drift-port | `func_00170c20` |
| `func_00172b38` | 204 B | `game` | `src/game/common/scalar_collection_create_objects.cpp` | drift-port | `func_00172b38` |
| `func_0017697c` | 364 B | `game` | `src/engine/layout/screen_create_masked_slots.c` | ultra-close-big-finisher (V21Sweep packet) | `func_0017697c` |
| `func_00179ad8` | 624 B | `game` | `src/game/question/question_choice_text_controller.c` | drift-port | `func_00179ad8` (label `QuestionChoice_TextController`) |
| `func_001a0250` | 768 B | `game` | `src/game/scenes/scene_07_init.cpp` | drift-port | `ExamScene::onInit` (new name) |
| `func_001b44fc` | 176 B | `game` | `src/game/common/optional_panel_collection.cpp` | drift-port | `func_001b44fc` |
| `func_001b4870` | 88 B | `game` | `src/game/common/optional_panel_collection.cpp` | drift-port | `R41169OptionalPanel::~R41169OptionalPanel` (new D1/D2) |
| `func_001b8c14` | 908 B | `game` | `src/game/scenes/scene_15_init.cpp` | drift-port | `KanjiDictionaryScene::onInit` (new name) |
| `func_001bc5ac` | 924 B | `game` | `src/game/scenes/scene_16_init.cpp` | drift-port | `IdiomDictionaryScene::onInit` (new name) |
| `func_001c0fb8` | 176 B | `game` | `src/game/exam/exam_frame_slots_init.c` | drift-port | `func_001c0fb8` |
| `func_001ddfb4` | 780 B | `game` | `src/game/question/question_handwriting_toggle_answer_view.c` | drift-port | `func_001ddfb4` |
| `func_001de2c0` | 568 B | `game` | `src/game/question/question_prompt_header_init.c` | drift-port | `func_001de2c0` |
| `func_001ea1cc` | 328 B | `game` | `src/game/common/visual_owner_draw_kind1_number.c` | drift-port | `func_001ea1cc` |
| **Total (24)** | **12,704 B** | | | | |

Source paths: every new unit sits under `src/{engine,game}/<area>/` with a descriptive name. `func_001ea1cc`
is `visual_owner_draw_kind1_number.c` because `src/game/common/visual_owner_draw_number.c` is the accepted kind
dispatcher `func_0017a034`. Rows carried from DriftPort's `MANIFEST.json` were re-run here, not copied; the
packager changes to the staged sources are listed per function (Interface Notes).

### Profiles (tested, not assumed)

Every new unit was compiled under all three frozen profiles with the same models (packager run `prof1`;
`func_001c0fb8` re-run after its `ExamResultIconSlots` retype: still `game` only, `middleware`/`sdk` MISMATCH):

- `game` only: `func_0015e60c`, `func_001608b4`, `func_001616f8`, `func_00167e08`, `func_0016c60c`,
  `func_0016e47c`, `func_0016e648`, `func_00170c20`, `func_00172b38`, `func_00179ad8`, `func_001b44fc` /
  `func_001b4870` (`middleware` and `sdk` refused by the in-place link: a `.data` section placed from its
  references falls outside the image), `func_001b8c14`, `func_001bc5ac`, `func_001c0fb8`, `func_001de2c0`,
  `func_001ea1cc`, `func_0015ecf4`, `func_0017697c` (each other profile MISMATCHes or, for `func_00179ad8`
  under `sdk`, is refused because a removed helper stays referenced).
- `sdk` only: `func_0015ea0c` (`game` and `middleware` MISMATCH at `+0x9`, a register swap; its neighbours
  `0x0015e9dc`/`0x0015ea60` are `game`, so it is an isolated `sdk` unit like the accepted `func_0015f6ec`).
- **Not unique:** `func_0015e474` MATCHes under all three profiles; `func_00162f9c`, `func_001a0250` and
  `func_001ddfb4` MATCH under `game` and `middleware` (`sdk` MISMATCHes, or for `func_001ddfb4` is refused for a
  referenced removed helper). Their profile `game` is `[INFERENCE]`: the accepted siblings
  (`display_set_animation_frame.c`, `scene_11_dtor.cpp`, `scene_08_init.cpp`/`scene_09_init.cpp`,
  `training_item_category_step.c`) are `game`.

## `config/names.json` (`+8`, `4` retired)

All entries `[INFERENCE]`. Every cited word was re-read from the original image on this checkout (addresses and
values only).

- **Scene `onInit` members (`4`, kind `function`):** slot[3] (`CallbackTarget::onInit`, `+0x0c` from the address
  point) of each scene vtable holds the function, and that cell is its only reference (no `bl` caller); slot[0]
  holds the already bound D1. Same form as `_ZN13TrainingScene6onInitEv` (c036/c038).
  - `_ZN19QuestionChoiceScene6onInitEv` -> `0x001616f8`: cell `0x00223524` (address point `0x00223518`);
    slot[0] = `0x00162f9c` (`_ZN19QuestionChoiceSceneD1Ev`).
  - `_ZN20KanjiDictionaryScene6onInitEv` -> `0x001b8c14`: cell `0x00223698` (`0x0022368c`); slot[0] =
    `0x001ba1f8` (`_ZN20KanjiDictionarySceneD1Ev`).
  - `_ZN20IdiomDictionaryScene6onInitEv` -> `0x001bc5ac`: cell `0x00223700` (`0x002236f4`); slot[0] =
    `0x001bd968` (`_ZN20IdiomDictionarySceneD1Ev`).
  - `_ZN9ExamScene6onInitEv` -> `0x001a0250`: cell `0x00223550` (`0x00223544`); slot[0] = `0x001a2a18`
    (`_ZN9ExamSceneD1Ev`).
- **Retired labels (`4`):** `QuestionChoiceScene_Prepare`, `KanjiDictionaryScene_Prepare`,
  `IdiomDictionaryScene_Prepare` and `ExamScene_Prepare` (kind `unmatched_function`), replaced at the same
  addresses by the mangled names above, as c038 retired `TrainingScene_Prepare` (claude-c036-b F10,
  claude-c035r2-b F07). No source, header or document outside `accept/` used them; each new entry's evidence
  names the label it replaces.
- **`_ZN19QuestionChoiceSceneD2Ev`** -> `0x00162f9c`: same-entry base-object destructor alias of the bound D1
  (no virtual bases), as `_ZN13TrainingSceneD2Ev`. The words holding `0x00162f9c` are the vtable cell
  `0x00223518` and `0x00203a24`, a literal-pool word of the accepted scene-singleton initializer
  `func_00203810` (`src/engine/scene/scene_singletons.cpp`, `0x00203810`..`0x00203a68`).
- **`_ZN19R41169OptionalPanelD1Ev`** and **`D2Ev`** -> `0x001b4870`: pool word `0x001b45a8` holds `0x001b4870`
  (its only reference) and is loaded into `r1` at `0x001b4578`, beside `__dso_handle` (`r2`, `0x001b4574`) and
  the object `bss_00246710` (`r0`, `0x001b457c`), for the static-destructor registration whose call armlink
  erased; D2 is the same-entry alias. Same form as `_ZN26DictionaryChoiceCollectionD1Ev`/`D2Ev` (c039). The
  class name is the existing opaque `R41169OptionalPanel` (`ScreenResourceManager::optional_panel`).
- **`_ZN2nw3lyt7TextBox17AllocStringBufferEth`** -> `0x0019198c` (kind `unmatched_function`; new name; seq 34
  has no name at this address: `c043-nw4c-names-r3` dropped its upstream one-parameter spelling
  `...AllocStringBufferEt` in favour of this one, see its "Names not added"). Slot 28 (`+0x70`) of the
  `nw::lyt::TextBox` vtable (vptr `0x00224370`; `_ZTVN2nw3lyt7TextBoxE` at `0x00224368`, bound in seq 34): cell
  `0x002243e0` holds `0x0019198c`, and slot 29 (cell `0x002243e4`) is the bound
  `_ZN2nw3lyt7TextBox16FreeStringBufferEv` `0x001cf67c`, the upstream declaration order. **Retail signature:**
  the shipped body copies `r2` to `r7` at entry (`0x00191994`), compares it with the display string buffer's
  byte at `+9` (`0x001919a8`) and tests its bit 3 (`0x001919f4`, `0x00191a54`), which selects the
  16-byte-aligned allocation path; the game caller `func_00170c20` sets `r2 = 0` before its slot-28 call
  (`0x00170d04`). The pinned upstream `lyt_TextBox.cpp:211` takes only `u16 minLen`, so the one-parameter
  mangling does not describe the retail function. `u8` and the parameter name `flags` are `[INFERENCE]`. No
  source refers to the symbol (the call is virtual).
- Not changed (inherited pattern, noted): the readability labels `QuestionChoiceScene_Dtor`,
  `IdiomDictionary_MainController` and `QuestionChoice_TextController` keep kind `unmatched_function` at
  addresses this checkpoint credits, as `QuestionHandwritingScene_Dtor` does for the credited
  `scene_11_dtor.cpp`; their text is not re-evidenced here.

## Reopened Scope: Headers

### Headers (`18` modified, `1` new, `0` removed)

Every header change was checked against **every original access** of the field or call it describes, not only
the new function's (packager scan of the scene member functions' disassembly; widths in parentheses).

- **`include/nw/lyt/lyt_TextBox.h`** (GPL-3.0 §5(a) notice: `Modified 2026-12-07: AllocStringBuffer takes the
  retail second argument ...`): `virtual void AllocStringBuffer(u16 minLen, u8 flags)` (upstream 15ddb56:
  `AllocStringBuffer(u16 minLen)`). **Retail difference** with the evidence of the `...AllocStringBufferEth` entry above;
  `flags` and `u8` are `[INFERENCE]`. Class layout and vtable order are unchanged (slot 28 stays `+0x70`; the
  new caller's `ldr r3, [r0, #0x70]` MATCHes). No accepted unit calls, defines or binds `AllocStringBuffer`, and
  none emits `_ZTVN2nw3lyt7TextBoxE` (the key function `~TextBox` is not defined; `src/nw4c/lyt_TextBox.cpp`
  defines only non-key members). `878` composed-ledger units reach the header; all re-MATCH (sweep below).
- **`include/game/text_formatter.h` (new):** `struct TextFormatter { unsigned char reserved00[0x44]; float
  max_width; }`, `bss_0049daa4`, `bss_0049db14`, `func_0015ecf4` and `func_001af7ec`. One model shared by the
  rich formatter (`func_0015ecf4`, V21Sweep) and its caller `func_00170c20` (DriftPort): DriftPort's unit had a
  local `TextFormatter {reserved[0x44]}` / `TextLayoutFormatter {core; max_width}` pair and V21Sweep's an
  incomplete `TextFormatter`; both now include this header. Only `+0x44` is evidenced: the uncredited
  `func_0017060c` stores the maximum width into **both** objects (`vstr` at `0x00170684` into `bss_0049daa4`
  and at `0x00170748` into `bss_0049db14`) and `func_00170c20` reads it from `bss_0049daa4`, so both use the one
  struct. The rest of each object is not modelled: the next referenced symbols are at `+0x70`
  (`bss_0049db14`) and `+0x64` (`bss_0049db78`); no unit defines either object (they are `extern`), and neither
  formatter reads its receiver (`func_001af7ec` overwrites `r0` first; `func_0015ecf4` never reads it).
- **`include/game/scene_classes.h`:**
  - `QuestionChoiceScene`: `reserveda8[2]` -> `float elapsed` (`+0xa8`; `vstr` in onInit `0x0016171c`,
    `vldr`/`vstr` in `func_00160694` `0x0016084c`/`0x00160858`) and `int selected` (`+0xac`; word `str` at
    `0x00161720`); `reservedc4` -> `int field_c4` (word `str` at `0x00161734`); `reservedd8[0xa8]` -> `int
    text_index` (`+0xd8`; word `ldr`/`str` in `func_001608b4` at `0x00160ddc`, `0x00160e04`, `0x00160fec`,
    `0x00160ff8`, `0x0016102c`) + `reserveddc[0xa4]`; `reserved181[3]` -> `flag181` (`strb` at `0x0016173c`),
    `restart` (`+0x182`; `strb`/`ldrb` at `0x001609e0`, `0x00160a48`, `0x00160bb0`, `0x00160bd8`) and
    `reserved183`; `reserved284[0x104]` -> `unsigned short character` (`+0x284`; `strh` through `add rX, r4,
    #0x200` at `0x00160e14`, `0x00160e28`, `0x0016103c`, `0x00161054`) + `reserved286[0x102]`. Names
    `elapsed`/`selected` follow the `QuestionHandwritingScene` twin (`phase`, `elapsed`, `selected` in the same
    order); the others are `[INFERENCE]` roles or `field_*`.
  - `QuestionChoiceScene +0x388`: `struct QuestionChoiceTransient *transient` -> **`struct L041PromptTable
    *prompts`** (the `QuestionChoiceTransient` forward declaration is removed from `resource_runtime.h`). One
    class with `QuestionHandwritingScene::prompts` (`+0x3d4`): both scenes' `onEnter` store the result of
    `func_001ebda4` there (`0x00161ae4`/`0x00161ae8` for scene 12, `0x001e11dc`/`0x001e11e0` for scene 11;
    `func_001ebda4` has exactly these two callers); both pass it as the unused first argument of
    `func_00177bcc`/`func_001ebe04` (scene 12 in the uncredited `func_00160454`: `ldr r3, [r4, #0x388]` then
    `mov r0, r3` before the calls at `0x00160554`, `0x001605cc`, `0x00160610`, `0x00160660`; scene 11 in
    `func_001de2c0`); both `onInit`s reset it through the same erased `TU924_reset_prompts`; both teardown
    paths pass it to `func_001acc18`. Every accepted access is a word `ldr`: `onExit` `0x00161694`, `onUpdate`
    `0x00162f5c`, and the new `onInit` `0x00161768` and destructor `0x00162fec`. The accepted
    `scene_12_exit_impl.cpp` and `scene_12_update.cpp` are respelled `transient` -> `prompts` (Revised Accepted
    Units).
  - `IdiomDictionaryScene`: `reserveda8[2]` -> `float elapsed` (`vstr` at `0x001bc5d8`) and `int fieldac`
    (word `str` at `0x001bc5dc`), the `KanjiDictionaryScene` twin names; no other access in the scene's
    functions.
  - `ExamScene`: `reservedb4[2]` -> `int secondary_selection` (`+0xb4`; word `str` in `0x001a0550` at
    `0x001a0580`, `0x001a058c`, `0x001a0598`, `0x001a27e8`; `ldr` in `func_00178154` `0x0017816c` and onInit
    `0x001a0280`; `MyKankenScene`/`TrainingScene` twin name) and `int field_b8` (`+0xb8`; word `ldr`/`str` in
    `func_00163770`, `func_00178154` and onInit `0x001a02dc`). Inline member `set_stage(layer, stage)` (`depth =
    layer; stages[layer] = stage`), C++ only, like `IdiomDictionaryScene::set_state`: output-shaping
    qualification (below).
  - `extern "C" func_00178154(struct ExamScene *, int entered)` (`[INFERENCE]` parameter role: onInit passes
    `1`, `onSubUpdate` `0`); the accepted `scene_07_sub_update.cpp` drops its local declaration.
  - **`ExamScene::selection_slots` (`+0xe0`): `struct WidgetSlot **` -> `struct ExamResultIconSlots *`**
    (integrator decision; the same declaration as the queued `c045` package, one model). `ExamScene::onEnter`
    (`0x001a0550`) stores the result of the uncredited getter `func_001c0ec0` there (`bl` at `0x001a05b4`,
    `str r0, [r4, #0xe0]` at `0x001a05b8`). The getter's guarded local static `bss_00290e54` is three pointer
    words (`12 B`; the next symbol `bss_00290e60` is at `+0xc`): for each null word it allocates **8 bytes**
    (`mov r0, #8`, `_ZnwjPKv` at `0x001c0f04`/`0x001c0f08`), stores only the null object at `+0`
    (`strne r7, [r0]`, `0x001c0f10`) and registers the destructor `0x001c1094` (pool word `0x001c0f58`). The
    accepted release `func_001c0f5c` releases each `+0` object and clears exactly `8` bytes, and every access in
    the accepted users and in `func_001c0fb8` is the pointer at `+0`, so the element is the existing
    `PairHandle {ResourceEvent *object; unsigned reserved;}`. The former `WidgetSlot **` view (a larger slot with
    state, text and label fields) described another object.
- **`include/game/item_pages.h`:** `ItemPage::flags` `unsigned char *` -> **`signed char *`**. Every original
  access is a byte: `func_0015f834` reads it with `ldrsb` (`0x0015f838`, the only access whose sign matters);
  `func_0015f840` stores `strb` (`0x0015f844`); `func_0015f6ec` (`ldrb` + zero test, `0x0015f708`) and
  `func_0015f5b0` (`ldrb` + `== 1`, `0x0015f5c8`) are sign-independent; `func_001677a4` allocates and zeroes it;
  `func_0015f5e4` frees it. The accepted users are respelled where the type is named (`func_001677a4` cast,
  `func_0015f5b0` local pointer; Revised Accepted Units). `func_0015f840`'s `unsigned char flags` parameter is
  stored into the signed element (value conversion, unchanged code). Also declares `func_0015f6d0` /
  `func_0015f834` over `const struct ItemPage *`.
- **`include/game/selection_collections.h`:** `struct ExamResultIconSlots { struct PairHandle *slots[3]; /* C++
  */ ~ExamResultIconSlots(); }` after `PairHandle` (one definition with a C++-only destructor declaration,
  `[INFERENCE]` name; the destructor `0x001c1094` is uncredited and no unit here emits or binds it); and the
  C++-only `struct R41169OptionalPanel :
  HandleCollection<ScalarHandle, 10> { struct ResourceDescriptor **descriptors; ~R41169OptionalPanel(); }`,
  `0x38` bytes (asserted), and `struct ResourceDescriptor;`. C keeps the incomplete type (no C unit dereferences
  it). **Packager fix:** DriftPort's unit-local class was `0x34` bytes; the object is `0x38` (`bss_00246710` to
  the next symbol `bss_00246748`) and `+0x34` is a word used by three functions: `func_001721e4` stores
  `bss_00246790` or `bss_0024680c` there (`str` at `0x00172268`), `func_001b45ac` reads it (`0x001b4660`,
  `0x001b46a4`, element `+0x78`) and `func_001b4730` reads it (`0x001b47d4`, element passed to
  `func_0017a818`). The getter constructs `+0x00..+0x33` only (mask dimensions `32`/`1`/`0`, ten 4-byte handles
  with a null object) and leaves `+0x34` to zero-initialised storage; still MATCH. One model: every other
  declaration of `R41169OptionalPanel` is an incomplete forward declaration.
- **`include/game/screen.h`:** declares `func_0015e480`, `func_0015e5f0` and `func_0015e60c` (the accepted
  `display_pane_link_set_scale.cpp` / `display_alignment_get_bounds.c` definitions and the new `func_0015e60c`),
  so the new C unit `display_set_link_scale.c` and C++ unit `text_widget_set_formatted_text.cpp` need no local
  declarations; the accepted `display_alignment_get_bounds.c` drops its local `func_0015e60c` declaration.
- **`include/game/wave2_pure_c_decls.h`:** `func_0016e47c(struct CharacterPanel *panel, ...)` (was `struct
  WidgetController *`), and `struct CharacterPanel;` replaces the then-unused `struct WidgetController;`. Every
  caller passes a character panel: the accepted `func_00168f40` (now passes `panel` instead of
  `&panel->controller`) and the uncredited workers `func_00175dcc`/`func_001b5374`. The sibling
  `func_0016e648` is already declared over `CharacterPanel *` (`screen.h`). This removes DriftPort's
  first-member cast in the new unit.
- **`include/game/training_screen.h`:** declares `func_001ddfb4(struct QuestionHandwritingScene *, int
  show_answer)`; the accepted R1 caller `training_item_category_step.c` drops its local declaration (interfaces
  would otherwise report an inline declaration of a credited function).
- **`include/game/controller.h`:** declares `func_001799b4`, `func_0017775c`, `func_00179ad8`, `func_0015feb4`,
  `func_00160014` over `QuestionChoiceScene *`, with the `[INFERENCE]` roles from the accepted
  `question_choice_step.c`, which drops its two local declarations (interfaces policy finding on
  `func_00179ad8`, below).
- **`include/game/resource_runtime.h`:** drops `struct QuestionChoiceTransient;`; `release_choice_transient(struct
  L041PromptTable *prompts)`; `func_001c0f5c` and the new `func_001c0fb8` over `struct ExamResultIconSlots *`
  (above); declares `func_001c1d4c(struct WidgetSlot **)` beside its release counterpart `func_001c1cfc`. The
  accepted `func_001c1d4c` is retyped from a unit-local `W16SingleDisplay {DisplayHandle *}` view to the accepted
  type of `ExamScene::footer_slots` (`+0xe4`, `WidgetSlot **`, the type of `func_001c1cfc`); it touches only
  `slots[0]` and its `+0` object (identical object). The footer's element type is not re-derived here.
- **`include/game/menu_controller.h`:** `func_001c1080(struct ExamResultIconSlots *icons)` (was `void *object`;
  the accepted R1 caller `ExamScene::onUpdate` (`func_001a2814`, `func_001a2814_tu.cpp`) passes
  `selection_slots`; the callee only counts to three and never reads it).
- **`include/game/text_choices.h`:** `func_00177bcc`/`func_001ebe04` over `const struct L041PromptTable *`
  (accepted definitions retyped from their opaque `CategoryTextCatalog`/`LookupContext` contexts).
- **`include/game/deferred_callback.h`:** `data_00218490` (scene 16), `data_002184a8` (scene 15),
  `data_002185d0` (scene 12), `data_00218610` (scene 7), each `const MemberCallback`: the image holds `{0x10,
  1}` at each address (ARM C++ ABI virtual member pointer: vtable offset `0x10`, `onUpdate`), the form of the
  existing `data_00218498` `{0x14, 1}`.
- **`include/game/drawing_screen.h`:** `func_001bbc50(IdiomDictionaryScene *)` (accepted
  `idiom_dict_search_and_refresh.c`) and `data_001bc29c` (empty UTF-16 string); the accepted C units
  `idiom_dict_search_and_refresh.c` and `src/wave15/func_0016c9f0.c` keep their identical local declarations of
  `data_001bc29c` (inherited, unchanged).
- **`include/game/w11_control.h`:** `func_001b02a4(W11ControlScreen *)` (uncredited) and
  `func_0016dd10(W11ControlScreen *, int)` (accepted `dictionary_control_set_all.c`).
- **`include/game/messages.h`:** candidate-only `set_message_layout_ready(struct MessageLayout *, unsigned
  char)` (`[INFERENCE]`, R1 helper of `func_001bc5ac`).
- **`include/game/character_panel.h`:** `func_00179e5c(CharacterPanel *, int, int)` (accepted
  `choice_panel_select_mode_slot.c`).
- **`include/game/text.h`:** `func_00177bf4` (accepted `utf16_append_bounded.c`, previously undeclared).
- **`include/game/pane_descriptors.h`** (V21Sweep): `extern struct NameTable *bss_00244378[30];` moves from the
  C++-only block to the shared block (the same type in both language views) for the C unit `func_0017697c`.
- **Partially opaque `*VTable` structs:** none of the touched headers defines one. `item_pages.h`'s
  `ItemPageVTable` (`unsigned null_entry; void (*destroy)(struct ItemPage *)`) is the fully typed explicit table
  of the ruling (below); `screen.h` only forward-declares `struct NameTableVTable`. **`stream_worker.h` is not
  touched**: its `W22StreamVTable` is partially opaque, which is why `func_0010292c` is dropped (Targets Not
  Packaged).

**Re-MATCH sweep of the changed headers (final tree, seq 34 ledger):** every unit of the composed ledger whose
sources reach a changed or new header through `#include` (`960` units, an over-approximation that ignores
`#ifdef`), plus all `55` R1 caller units with their helper sources: **`900` existing units outside the new and
revised ones, all MATCH** (packager run `sweep2`, under `scratch/.heavy.lock`), plus the `23` new units and `16`
revised units (all MATCH). Among them are the ExamScene units that pass `selection_slots` without a source
change (`scene_07_dtor.cpp` `func_001a2a18`, `scene_07_exit_impl.cpp` `func_001a0200`, and the R1 unit
`func_001a2814_tu.cpp`). None of the seven `c043-nw4c-names-r3` units reaches a changed header.

## Revised Accepted Units

Each re-MATCHes under its accepted profile (`game`).

| Function | Size | Source | Change |
| --- | ---: | --- | --- |
| `func_001c1d4c` | 120 B | `src/game/exam/exam_new_badge_init.c` | receiver `struct WidgetSlot **slots` from `resource_runtime.h` (was a unit-local `W16SingleDisplay {DisplayHandle *handle}` view of the same word); identical object |
| `func_00177bcc` | 40 B | `src/game/question/question_prompt_get_by_category.c` | unused first parameter `const struct L041PromptTable *prompts` (was opaque `CategoryTextCatalog`) |
| `func_001ebe04` | 24 B | `src/game/question/question_prompt_get_by_group.c` | unused first parameter `const struct L041PromptTable *prompts` (was opaque `LookupContext`) |
| `func_0015f6d0` | 28 B | `src/game/question/question_text_data_get_row.c` | `const struct ItemPage *` (`values`, `+0x18`) instead of the unit-local `TrainingTextData` view |
| `func_0015f834` | 12 B | `src/game/question/question_text_data_get_type.c` | `const struct ItemPage *` (`flags`, `+0x1c`, now `signed char *`) instead of `TrainingTextData` |
| `func_001632ac` | 208 B | `src/game/scenes/scene_07_sub_update.cpp` | local `extern "C"` declaration of `func_00178154` removed (now in `scene_classes.h`) |
| `func_00161650` | 168 B | `src/game/scenes/scene_12_exit_impl.cpp` | `release_choice_transient(prompts)` (was `transient`); R1 caller |
| `func_00162f0c` | 108 B | `src/game/scenes/scene_12_update.cpp` | `func_001acc18(prompts)` (was `transient`) |
| `func_001677a4` | 188 B | `src/wave14/func_001677a4.cpp` | allocation cast `(signed char *)` for `ItemPage::flags` |
| `func_0015e5f0` | 28 B | `src/engine/layout/display_alignment_get_bounds.c` | local `func_0015e60c` declaration removed (now in `screen.h`) |
| `func_001dfcb0` | 472 B | `src/game/training/training_item_category_step.c` | local `func_001ddfb4` declaration removed (now in `training_screen.h`); R1 caller |
| `func_0015f5b0` | 52 B | `src/game/exam/exam_page_total_items.c` | local `const signed char *values` (was `const unsigned char *`, an incompatible-pointer assignment once `flags` is signed); same `ldrb`/`cmp #1` |
| `func_00168f40` | 216 B | `src/game/question/handwriting_build_hint_boxes.c` | passes `panel` to the retyped `func_0016e47c` (was `&panel->controller`) |
| `func_00161240` | 1,040 B | `src/game/question/question_choice_step.c` | local declarations of `func_00179ad8`/`func_001799b4` removed (now in `controller.h`, with their role comments) |
| `func_001c0f5c` | 92 B | `src/game/exam/exam_result_icons_release.c` | receiver `struct ExamResultIconSlots *icons` (was `struct WidgetSlot **`); walks `icons->slots` as `PairHandle *` and clears `sizeof(struct PairHandle)` (`8`, was `offsetof(struct WidgetSlot, text)`, also `8`); text identical to the queued c045 source |
| `func_001c1080` | 20 B | `src/game/exam/exam_result_icons_tick.c` | receiver `struct ExamResultIconSlots *icons` (was `void *object`), declared in `menu_controller.h`; text identical to the queued c045 source |
| **Total (16)** | **2,816 B** | | |

Plus the helper-only `src/engine/scene/helpers/release_choice_transient.c` (no function): parameter `struct
L041PromptTable *prompts` and comment; its symbol name is unchanged, so the R1 row of `func_00161650` is
unchanged.

## Reopened Removed-Helper (R1) Callers

Every header change reopens every credited R1 caller. The composed ledger has **`63`** R1 callers: the **`56`**
of seq 34 (`23,060 B`; the seq 33 set, `c043-nw4c-names-r3` added none) and **`7`** new functions (`5,556 B`).

**Qualification for every R1 row (`[INFERENCE]`):** the selected `armlink5-inline-branchnop-v20` R1 rewrites
establish the surviving instructions only, not the historical existence, identity or outlining of the removed
candidate-only helpers named in each row. No helper receives credit; every caller carries a visible
`[INFERENCE]` note.

**Seq 34 rows (`56`):** the table of `docs/known-issues-c039-small-wave-names-r2.md` ("Reopened Removed-Helper
(R1) Callers") applies unchanged: same callers, sizes, profiles, helpers and notes. Every caller unit re-MATCHes
with its helper sources under the changed headers, and their rewrite rows in `pk-c041r-drift-wave-try2` equal
`accept/c039-small-wave-names-r2/prepare.json` `linker_rewrites` row for row (all `57` functions there: the
`56` R1 callers and `func_001aff94`; offset, rule, target, word, removed symbol, section, size, unit;
`accept/c043-nw4c-names-r3/prepare.json` records no rows). Caller and helper sources are byte-identical to
seq 34 except:

- `func_00161650` (`src/game/scenes/scene_12_exit_impl.cpp`) and its helper
  `src/engine/scene/helpers/release_choice_transient.c`: `transient` -> `prompts` (above);
- `func_001dfcb0` (`src/game/training/training_item_category_step.c`): local `func_001ddfb4` declaration
  removed.

Their R1 rows are unchanged. No accepted unit named any of the renamed reserved members (each was a
`reserved*` array or word before this checkpoint); the only renamed member used by accepted code is
`QuestionChoiceScene::transient` -> `prompts` (`func_00161650`, R1 caller, and `func_00162f0c`). The R1 caller
`func_001a2814` (`ExamScene::onUpdate`) now passes the retyped `selection_slots` to the retyped
`func_001c1080` (source unchanged, same row). The other seq 34 R1 callers that include the changed scene,
item-page or selection headers use them only through unchanged members; the `func_001ed874` helper callers
pass `R41169OptionalPanel *` to the empty `initialize_category_panel`, whose C unit still sees the incomplete
type.

**New R1 callers (`7`, new functions):**

| Function | Size | Caller source | Removed helper(s) (R1 rows, offset) | Helper source(s) |
|---|---:|---|---|---|
| `func_001616f8` | 984 B | `src/game/scenes/scene_12_init.cpp` | `TU924_page_count` (`inline_insn` `+0x4c`), `TU924_reset_prompts` (`inline_nop` `+0x74`) | `src/models/func_001e0afc/removed_initializers.c` |
| `func_00179ad8` | 624 B | `src/game/question/question_choice_text_controller.c` | `tier4_item_hint_id` (`+0x40`, `+0x6c`), `tier4_item_hint_detail_text` (`+0x50`, `+0x60`), `tier4_page_count` (`+0x108`), `tier4_item_name_count` (`+0x1a4`, `+0x1f4`) (7 `inline_insn`) | `src/game/common/question_hint_accessor.c`, `src/game/common/question_item_accessors.c`, `src/game/common/item_page_count_accessor.c` |
| `func_001a0250` | 768 B | `src/game/scenes/scene_07_init.cpp` | `initialize_selector` (`+0xb8`), `initialize_handle_panel` (`+0xc4`), `initialize_category_panel` (`+0xf8`) (3 `inline_nop`) | `src/models/func_001ed874/selector_initializer.c`, `handle_panel_initializer.c`, `category_initializers.c` |
| `func_001b8c14` | 908 B | `src/game/scenes/scene_15_init.cpp` | `initialize_selector` (`+0xb0`), `initialize_handle_panel` (`+0xc8`), `initialize_category_panel` (`+0x130`) (3 `inline_nop`) | same three |
| `func_001bc5ac` | 924 B | `src/game/scenes/scene_16_init.cpp` | `set_message_layout_ready` (`inline_insn` `+0x70`), `initialize_selector` (`+0xbc`), `initialize_handle_panel` (`+0xd4`), `initialize_category_panel` (`+0x13c`) (3 `inline_nop`) | `src/engine/layout/helpers/message_layout_set_ready.c` (new) + the three |
| `func_001ddfb4` | 780 B | `src/game/question/question_handwriting_toggle_answer_view.c` | `r41279_item_category` (`+0xb4`), `r41279_item_identifier` (`+0x218`, `+0x234`), `tier4_panel_set_answer_id` (`+0x228`) (4 `inline_insn`) | `src/models/func_001ddde4/item_accessors.c`, `src/models/func_001ddde4/item_identifier.c`, `src/game/common/panel_answer_id_setter.c` |
| `func_001de2c0` | 568 B | `src/game/question/question_prompt_header_init.c` | `tier4_page_count` (`+0x38`), `r41279_item_category` (`+0x1e4`) (2 `inline_insn`) | `src/game/common/item_page_count_accessor.c`, `src/models/func_001ddde4/item_accessors.c` |
| **Total (7)** | **5,556 B** | | | |

The helpers are the accepted candidate-only definitions already used by the seq 34 callers (`TU924_*` by
`func_001e0afc`, the initializers by `func_001ed874` and the scene `onInit`s, the `tier4_*`/`r41279_*`
accessors by `func_001690a8`, `func_001ddde4` and others), except the new `set_message_layout_ready` (one store
of `MessageLayout::ready`; `[INFERENCE]` identity).

## Explicit Dispatch / Callback Tables (`docs/rulings/2026-10-25-explicit-dispatch-tables.md`)

- **Reopened unchanged R1 function `func_0015f890`** (`src/models/func_0015f890/func_0015f890.cpp`): installs the
  explicit typed dispatch table `data_00223508` into `ItemPage::vtable` (`include/game/item_pages.h`, touched
  here), whose typed `destroy` slot is consumed by `func_00172f50` (`src/checkpoint10/func_00172f50.cpp`).
  Requires a `QUALIFIED` row; historical class spelling remains `[INFERENCE]`. The `ItemPageVTable` layout is
  unchanged.
- **No new or revised unit** defines, installs or calls through an explicit table. The new scene `onInit`s pass
  the typed `MemberCallback` constants (`deferred_callback.h`) to the accepted `func_00177b10`, as the accepted
  scene `onInit`s do; these are C++ member pointers, not explicit tables.

## Documented ARMCC Compiler Extensions (`docs/rulings/2026-10-17-armcc-extensions.md`)

Checked by grepping every new source, every revised source and the changed headers for `__forceinline`,
`__inline`, `__declspec`, `__schedule_barrier`, `__svc`, `__current_pc`, `__return_address`, `__asm`,
`__packed`, `__weak`, `__attribute__` and `NW_FORCE_INLINE`, and for calls of header-inlined `__forceinline`
functions (`widget_display`, `matrix34Identity`, `W11BaseCommand::operator new`, the `nw::lyt`
`NW_FORCE_INLINE` bit helpers, the CP15/IPC helpers).

- **New functions: none.** The staged sources' extensions were dropped by the packager after probing that the
  plain spelling gives the same bytes: `static __inline` -> `static` in `question_choice_answer_playback.c`,
  `question_choice_text_controller.c` and `question_prompt_header_init.c`; `static __forceinline` -> `static`
  in `scene_12_dtor.cpp` and `scalar_collection_create_objects.cpp` (DriftPort recorded them as needed; all
  five units MATCH without them). V21Sweep's packet already had none. The C++ units use standard `inline`
  only.
- **Revised functions** (each requires a `QUALIFIED` row, extensions unchanged): direct `static __forceinline`
  helpers `set_state`/`switch_layer` in `func_00161240` (`question_choice_step.c`, accepted text). The other
  `13` revised functions use none.
- **Reopened R1 callers** (each requires a `QUALIFIED` row): direct `__forceinline` in `func_001b8908`,
  `func_001bdc7c`, `func_001c09e8`, `func_001e52a8` and `func_001b8424`; `__schedule_barrier()` in
  `func_00214d18` (output-shaping, as recorded since c035). The `7` new R1 callers use none.

## Linker & Literal Model Uses (`armlink5-inline-branchnop-v20` + `anonymous-string-records-v1`)

From the `pk-c041r-drift-wave-try2` receipts (seq 34 + this checkpoint, final tree):

- **R1:** `63` callers (`56` seq 34 rows reproduced exactly, `7` new above); `51` removed-helper records (`+1`:
  `set_message_layout_ready`).
- **U1:** `22` deleting-destructor removals (`+1`: `_ZN19QuestionChoiceSceneD0Ev`, `200 B`, in
  `scene_12_dtor.cpp`, vtable `_ZTV19QuestionChoiceScene`); `22` section rewrites (`+1`, the same removal). As in
  `scene_11_dtor.cpp`, the D0 removal needs the single directly supplied object, which is why the destructor's
  erased teardown call is the catalogued `func_001acc18` and not an R1 helper.
- **Non-R1 rows in new functions:** `func_0015e474` `branchnop` at `+0x8` (tail branch to `func_0015e480`);
  `func_00162f9c` `inline_nop` at `+0x54` (target `0x001acc18`, the identity call, as `scene_11_dtor.cpp`
  `+0x64` and `scene_12_update.cpp` `+0x54`); `func_001b44fc` `inline_nop` at `+0x84` (target `0x00164ebc`, the
  empty `__aeabi_atexit` registration stub) and `+0x90` (target `0x00215ec4`, the return-only
  `__cxa_guard_release`): the erased guard release and destructor registration of the native local static, the
  same two rows and offsets as the accepted `func_001b6400`/`func_001b695c`. No other new function, and neither
  retyped exam-icon function (`func_001c0f5c`, `func_001c1080`), has a row.
- **Literal rebindings:** `1` (the seq 34 row; none new). No model transition, so no `model_reviews` rows.

## Caller-Contract Audit (`tools/argcheck.py`)

Whole-ledger argcheck on the composed seq 34 ledger (flock'd): `58` flagged functions / `100` issue records /
`640` notes (`3,191` functions), exit `2` as for every whole-ledger run (unparsed C++ and inherited findings).
Against the c039-r2 packager run (`57` / `98` / `632`, `3,160` functions), compared row by row with declaration
lines ignored, **no row is removed and five rows are added**, all on newly credited functions and all
adjudicated (`c043-nw4c-names-r3` and the `ExamResultIconSlots` retype add or remove no row):

- **`func_0015e474` `missing_core_parameters` `r3`** at the one site `0x001eb0c4` (uncredited `func_001eafa4`):
  false positive. The site is a tail call `b 0x0015e474` right after the epilogue `pop {r3, r4, r5, r6, r7,
  lr}`; `r3` is the restored alignment register, not an argument. The arguments are `r0` (`mov r0, r4`), `r1`
  (`#0`) and `s0`-`s2` (`vldmia`), the accepted `screen.h` prototype `(DisplayObject *, int, float, float,
  float)`; the other `7` sites set the same registers.
- **`func_001608b4` `declared_inputs_not_observed` `r0`:** its one site is the tail call `b 0x001608b4` at
  `0x0015f8e8` in the `onSubUpdate` dispatcher `0x0015f8bc`, which forwards its own `this` in `r0` unchanged.
- **`func_00172b38` and `func_0017697c` `declared_inputs_not_observed` `r0`:** every caller loads the scene
  component into `r0`, tests it and calls (`ldr r0, [r4, #0x64]; cmp r0, #0; beq` before `bl 0x00172b38` at
  `0x001a0330`; `ldr r0, [r4, #0x60]; cmp r0, #0` before `bl 0x0017697c` at `0x001617cc`); the `cmp` consumes the
  write in the tool's window. `func_0017697c`'s row was already reported by V21Sweep against the unchanged
  `screen.h:445` prototype.
- **`func_001ea1cc` `declared_inputs_not_observed` `r0`-`r3`:** its one site `0x0017a0b4` is a case of the
  accepted kind dispatcher `func_0017a034` (`visual_owner_draw_number.c`, a jump table), which forwards its own
  four parameters unchanged.
- **Inherited rows with sites inside a new function:** `func_0015e948`, `func_001826fc` and `func_00195a08`
  `missing_core_parameters` `r3` at `0x0016e5c4`, `0x0016e5a0` and `0x0016e5b4` lie in `func_0016e47c`
  (present in the c039 run, when it was uncredited). Same pattern: tail calls after `pop {r3, r4, ...}`.
- C++ functions without a parsed C declaration (`func_001616f8`, `func_00162f9c`, `func_001a0250`,
  `func_001b4870`, `func_001b8c14`, `func_001bc5ac`) were checked by hand: the four `onInit`s are reached only
  through their vtable slots and the destructor through its slot and the pool word `0x00203a24` of
  `func_00203810` ([INFERENCE] its static-destructor registration); none has a `bl` caller, and each takes
  `this` in `r0`. `func_001b4870` is reached only through the registration pointer `0x001b45a8`.
- Changed prototypes (`func_0016e47c`, `func_00177bcc`, `func_001ebe04`, `func_0015f6d0`, `func_0015f834`,
  `func_001c1d4c`, `func_00178154`, `func_001c0f5c`, `func_001c0fb8`, `func_001c1080`) add no row.

## Interface Notes and Qualifications for Reviewers

Each output-shaping spelling is commented in the source; where it says the plain form differs, a packager or
author probe MISMATCHed.

- **`func_0015e474`:** `DisplayObject *` -> `BoundDisplayObject *` prefix cast, the form of the accepted
  `display_set_animation_frame.c`; `index` and `z` are unused (accepted `screen.h` prototype kept).
  `func_0015e480` now comes from `screen.h` (DriftPort's local declaration removed).
- **`func_0015e60c`:** the font size (`nw::lyt::Size`, two floats) is copied through a `float[2]` with `memcpy`
  and two `memcpy` stores, the spelling of the accepted `display_data_get_size.c`, to reproduce the word
  `ldm`/`str` copy. Packager probes: a `nw::lyt::Size` local with member `memcpy`s MISMATCHes (VFP loads, size
  `0x20`/`0x18`); plain member assignments MISMATCH at `+0x4` (`vldr`/`vstr`). The TextBox pointer is read into
  a local (register choice).
- **`func_0015ea0c`:** `sdk` profile (above).
- **`func_0015ecf4`** (V21Sweep): `advance_line` is a static helper called only from the default branch while
  the `0x3001`/`0x3002` branch spells out the same statements, and the switch reads `src[in_idx]` rather than the
  cached `ch` (author probes: exact size, first difference `+0x38`; `0x368`/`0x360`). The receiver is unused
  (`[INFERENCE]`, kept for the callers' `r0`). The substitution table `data_002182cc` is declared in the unit as
  `const struct CharSubstitute[44]` (from/to pairs; entry `43` is the zero terminator and the next referenced
  symbol `data_0021837c` is at `+0xb0`) and copied with the accepted `func_00192720`.
- **`func_001608b4`:** `goto start_context` from case 6 into the case-5 block (the shared resource-start path);
  `restore_state` swaps `current`/`previous` through two locals (loaded as one `ldrd`).
- **`func_001616f8`:** `QuestionChoiceScene *screen = this` alias and `static inline` `init_layer`/`set_state`
  helpers, the shape of the accepted `QuestionHandwritingScene::onInit`; the erased prompt-table reset is the
  accepted `TU924_reset_prompts`.
- **`func_00162f9c`:** the exit sequence is a plain `static` helper taking the scene; ARMCC emits the vtable store
  and the tail call of the `ScreenResourceManager` D2; D0 removed by U1.
- **`func_0016c60c`:** C++ with direct inherited members (the same body in C lets ARMCC tail-merge the two
  `func_001eafa0` calls of the row loop). `CharacterPanel::reserved84[8]` (`+0x8c`) is written through a static
  helper, the byte the accepted `L034_set_input_enabled` (`src/models/func_001b8908/panel_accessors.c`) writes;
  naming it would change that R1 helper's source. The row refresh stores its page argument into both `page` and
  `item_count` (the only call passes `0`, so every row shows the empty string): **not** claimed as an original
  bug (DriftPort's `ORIGINAL BUG:` comment was replaced): the original stores one zero register to `+0xbc` and
  `+0xc4` (`0x0016c8ac`, `0x0016c8bc`), and both natural spellings (`item_count = 0`, or a reset before the
  page-driven refresh form) MISMATCH (packager probes: `+0x40`; `+0x5`).
- **`func_0016e47c`:** prototype retyped to `CharacterPanel *` (header change above); no cast remains.
- **`func_0016e648`:** none (DriftPort's former `__forceinline` was not needed).
- **`func_00170c20`:** the first formatter is taken through a local pointer for `max_width` (register shaping);
  the UTF-16 output (`unsigned short *`, accepted `screen.h` prototype) is passed to the native
  `TextBox::SetString` as `const wchar_t *`; `AllocStringBuffer(length, 0)` is the retail two-argument call.
- **`func_00172b38`:** the 13-handle limit is the original's literal although `ScalarCollection` holds `20`
  handles; it only ends the column loop. DriftPort's `ORIGINAL BUG:` comment (reads past the single mask word,
  later rows passing 13 handles) was **removed as unreachable**: the collection is built by
  `MaskDimensions(32)`, so `word_count` is `1` and only row `0` occurs.
- **`func_00179ad8`:** page/item lookups in static helpers (old shape; author's `__inline` dropped).
- **`func_001a0250`:** the inline member `ExamScene::set_stage` is output-shaping (direct stores or a static
  helper schedule the `secondary_selection` load earlier, DriftPort probe); the stand-ins of the old source
  became the accepted `initialize_selector`/`initialize_handle_panel`/`initialize_category_panel`.
- **`func_001b44fc`:** native function-local static `R41169OptionalPanel bss_00246710` (`0x38` bytes, above);
  guard release and destructor registration erased (`2` `inline_nop` rows).
- **`func_001b4870`:** the clear loop is a static helper taking `HandleCollection<ScalarHandle, 10> *` (a loop
  in the destructor body swaps `r6`/`r7`); the release/reset helpers re-read `entries[index]` as in the accepted
  `func_001b6904.cpp`. Handle type `ScalarHandle` (4-byte handle, `object = 0`) from the getter's construction
  `[INFERENCE]`; `SelectionCell` is layout-identical.
- **`func_001b8c14`:** direct member spelling (a `this` alias or an inlined static helper swaps `r6`/`r7` in the
  colour loop).
- **`func_001bc5ac`:** the erased one-store `MessageLayout::ready` setter is the new candidate-only helper;
  `static inline` layer helpers.
- **`func_001c0fb8`:** two static helpers (`initialize_slot`, `initialize_slots` with step/base parameters)
  shape register allocation (a flat loop differs by `r6`/`r7`). Receiver `struct ExamResultIconSlots *`
  (integrator decision, above); the helpers take `icons->slots` as `struct PairHandle **` and touch only
  `slots[i]` and `slot->object` (`+0`). DriftPort's `WidgetSlot **` form and this one give the same bytes
  (MATCH re-run after the retype).
- **`func_001ddfb4`:** page/item lookups in static helpers and a `set_pair` wrapper (old shape).
- **`func_001de2c0`:** the kanji digit table `data_00218830` is copied to a local (struct copy) of the in-unit
  type `KanjiDigitTable` (ten `const unsigned short *`; entry `0` is null and the next referenced symbol
  `data_00218858` is at `+0x28`); the tens digit comes from a static out-parameter helper (author's `__inline`
  dropped). `digits.entries[tens]` is used only for `tens >= 2`; a total of `100` or more would index past the
  table, but no caller was shown to reach it, so no `ORIGINAL BUG:` is claimed.
- **`func_001ea1cc`:** the `y` coordinate is copied through a float temporary with `memcpy` and the scale pair
  with one `memcpy` (spellings of the accepted `animation_owner_set_bounds.c` /
  `visual_owner_draw_single_digit.c`); `DisplayObject *` -> `BoundDisplayObject *` prefix casts for the type
  5/6 forwarders, as in the accepted sibling.
- **`func_0017697c`** (V21Sweep): the call arguments for screen `4` and active `1` are the named locals
  `target_screen` and `active`, declared first (folding them, or the C++ form of
  `screen_slot_enable_and_label.cpp`, MISMATCHes: 34 rows, `+0x65`).
- **One model per object:** `TextFormatter` (new header) replaces two unit-local views;
  `R41169OptionalPanel` has one complete definition; `QuestionChoiceScene::prompts` is the same incomplete
  `L041PromptTable` as scene 11's; `ExamScene +0xe0` has the one `ExamResultIconSlots` model, shared with its
  accepted consumers and the queued c045 (the `WidgetSlot **` view of it is gone); the unit-local
  `KanjiDigitTable` and `CharSubstitute` describe data no other unit declares.
- **No new local declaration of a credited function** (interfaces policy `0` after the controller, screen and
  training-screen header moves).

## Preserved `ORIGINAL BUG:` Comments

New units (each re-read against the original; allocation-failure comments follow accepted wording, e.g.
`func_00174210`, `func_001b6c90`):

- `func_0016e47c` (`character_panel_set_slot_text.c`), twice: `unchecked allocation return from func_00193110`
  (the label buffer is cleared and filled, the formatted buffer passed on, without a null test).
- `func_001c0fb8` (`exam_frame_slots_init.c`): `the label setup is not skipped if allocation fails.`
- `func_0017697c` (`screen_create_masked_slots.c`): `the label is set up even if func_0017a818 returned null.`
- `func_001608b4`, `func_00179ad8`, `func_001ddfb4`: `failed page/item lookups are used without null checks.`
  (wording of the accepted `question_handwriting_configure_input.c`).
- `func_001616f8` (`scene_12_init.cpp`): `data_0023ecf4 (allocated with the non-throwing startup allocator) is
  passed unchecked to TU924_page_count, which reads its count ([INFERENCE] failure reachability unproved).`
  (as the accepted `scene_08_init.cpp` and `training_initialize_grouped_reset.cpp`).
- `func_001ea1cc` (`visual_owner_draw_kind1_number.c`): `kind indexes bss_00245344 without a bounds check, and
  nodes[index] is dereferenced without a null check.` (the accepted sibling `visual_owner_draw_single_digit.c`
  carries the same text).

**Removed from the staged sources as not exactly true or not reachable:** `func_00172b38` (single mask word,
above); `func_0016c60c` (`item_count = page`, above); and in `func_001616f8`, `func_001b8c14`, `func_001bc5ac`
"tests the navigation panel but initialises the animation state, which is not null-checked": the test/use
mismatch is real (`ldr r0, [r4, #0x60]; cmp r0, #0` then `ldr r0, [r4, #0x6c]; bl 0x0017673c`, which stores
through its argument at once), but the base constructor sets `animation` from `func_00167284`, which returns the
static `bss_0024424c`, and no scene clears it, so no null pointer reaches the call; the sources now say so in a
plain comment. Revised units keep their accepted comments (`func_001c1d4c`, `func_00177bcc`, `func_00168f40`,
`func_001dfcb0`).

## Packager Gates (pre-prepare; `tools/accept.py` not run)

- Ledger: `config/matches.json` (seq 34) composed with `config/candidates/c041-drift-wave.json`
  (`accept.compose_units`): `3,122` units, `3,191` functions, no moves.
- `tools/match.py` (v20 + `anonymous-string-records-v1`), final tree: the `23` new units (`24` functions)
  MATCH under their profile (each also run under the other two, above); the `16` revised units MATCH; the
  header sweep above is clean (`900` further units, every R1 caller with its helpers).
- `tools/interfaces.py check --allow-unchecked-cpp`: `3,122` units, **`0` disagreements, `0` policy** (`2,133`
  checked). (An earlier run reported one policy finding, the local `func_00179ad8` declaration in
  `question_choice_step.c`, fixed above.)
- `tools/argcheck.py` (flock'd): as in the Caller-Contract Audit.
- `tools/readability_report.py --check`: rc `0` (`config/names.json` valid; `2,048` entries).
- Candidate build **`pk-c041r-drift-wave-try2`** (`--fresh`, flock'd on the heavy lock, same models, seq 34 +
  this checkpoint): **PASS**, `3,191 / 4,545` functions and `435,172 / 1,120,082 B` credited; `code.bin` and
  ExeFS `.code` identical; every source and header hash it recorded, and its `names.json` hash, equal the
  committed tree. (`pk-c041r-drift-wave-try1`, started before the `ExamResultIconSlots` retype, was stopped
  unfinished and is not evidence. On the earlier c043-r1 base the same package built as
  `pk-c041-drift-wave-try1`/`try2`, PASS, in the `c041` checkout.)
- `git diff --check` clean; no ROM bytes, keys, disassembly or compilers are committed (packets, probes, ledgers,
  argcheck JSON and builds stay in git-ignored `scratch/` and `build/`).

## Targets Not Packaged

From DriftPort's bucket (`28` targets; the three snd-lane functions `LoadWaveArchiveTable` `0x0014077c`
(392 B), `func_0014385c` (264 B) and `func_001d01dc` (328 B) were left to SndAuthor from the start):

- **`func_0010292c`** (264 B, `ArchiveStreamWorker_Start`; DriftPort MATCH, **dropped by the packager**): it
  needs `W22StreamWorker`'s reserved words named (`capacity`, the thread handle, stack and signal) in
  `include/game/stream_worker.h`, which also defines the partially opaque `W22StreamVTable` (`reserved00[3]`,
  `reserved10[7]`). Touching that header is barred (HANDOFF §4 rule 6) and is the reason c034/c035 deferred this
  function; typing the remaining stream slots needs evidence this checkpoint does not have.
- **`func_001e9ea4`** (204 B): one model per class: `W6ListGroup +0x0c` is `struct PointerState` in the accepted
  C model, but this function (and the uncredited `func_001e8b10`) resets it with the bound
  `ControlTriplet::clear`; both structs have the same `0x24`-byte layout. Needs an integrator decision.
- **`func_00168a4c`** (652 B) and **`func_0017775c`** (656 B): `ScreenResourceManager +0x80` is
  `SoundResourceCache *` while its callees are accepted over unit-local views (`CarouselScreen`,
  `DisplayState`); `func_00179130` is accepted with four parameters while these callers pass three; the
  alternate text buffers sit in reserved space.
- **`func_00141cd8`** (1,504 B): MATCHes only through a `union { int entries[8]; float raw[8]; }` copy (storage
  punning); natural spellings copy the 8-word table with integer `ldm`/`stm`.
- **`func_00151724`** (244 B), **`func_00185934`** (312 B): snd lane (`SequencePlayer` C view over native
  readers; native `SoundArchiveLoader` member); `func_00151724` also needs v21.

From V21Sweep's step 1 (not in its packet): **`func_0014852c`** (64 B; near miss under the real
`func_0014b17c` contract, the only MATCH passes a synthetic 28-byte struct by value) and **`func_001039ac`**
(732 B; shadows `bss_002d3dd0` with a unit-local `DrawingSystemFull` and needs the partially opaque
`RenderTargetVTable` typed; GFX native-adoption lane).

## Post-review corrections

Findings from the accepted reviews (`claude-c041-a`, `claude-c041-b`). Sources are unchanged here; the
model fixes are made in the next functions checkpoint (`c045-astra-wave`).

- **Text formatter model (claude-c041-b F01, major):** `text_formatter.h`'s `TextFormatter` is a second
  model of `bss_0049daa4`/`bss_0049db14`, which `static_objects.h` already models as
  `W15fObjectA`/`W15fObjectB`. They are game subclasses of `nw::font::TagProcessorBase<wchar_t>` (vtables
  `data_002234dc`/`data_002235f4`: destructor, null D0, Process, CalcRect; installed by `func_0015e6b4` as
  `TextBox::m_pTagProcessor` at +0xf4). The "one model" and "text layout formatter" statements above are
  wrong.
- **ExamScene +0xe0 (claude-c041-b F02, major; claude-c041-a F03):** besides `ExamResultIconSlots`, the
  accepted `func_001c0e7c` (`ActionSlots`), `func_00173dac` (`W6DisplayHandle **`) and `func_001c1068`
  (`W17Panel1068 *`) still model the same singleton; the +4 word left `reserved` is read as an active flag
  by two of them. Both retypes are shown to match by the reviewer's probes.
- **Footer slots (claude-c041-b F03):** `func_001c1d4c` takes `WidgetSlot **` (0x34-byte elements), but the
  footer singleton allocates 8-byte elements (`mov r0,#8` at `0x001c1cac`).
- **`ItemPage::flags` (claude-c041-b F04):** the accepted local view in `func_0015f7e4` keeps
  `unsigned char *`; its `strb` at `0x0015f81c` is missing from the access list.
- **`ORIGINAL BUG:` in `func_001ea1cc` (claude-c041-b F05):** not reachable; its only caller has checked
  the node for null and dispatches only kind 1. The comment is withdrawn next.
- **Undocumented output-shaping spellings (claude-c041-a F01):** `func_001b8c14` (`enable_control_reset`
  wrapper), `func_00172b38` (`create_scalar_object` wrapper), `func_0015ea0c` (colour assignment order),
  `func_0016e47c` (if-chain helper), `func_00167e08` (case-label order); eight listed spellings lack the
  promised source comment. Conversely, the `(signed char)` casts in `func_001ddfb4`, the `(int)column` cast
  in `func_00172b38` and the `screen = this` alias in `func_001616f8` are not output-shaping (claude-c041-b).
- **`[INFERENCE]` notes (claude-c041-a F02):** the new R1 callers `func_00179ad8`, `func_001ddfb4`,
  `func_001de2c0` and `func_001616f8` lack the per-source removed-helper comment.
- **Notes:** `data_001bc29c` is `L"\x3000"`, not an empty string; `scene_12_init.cpp` matches standalone
  only with `training_initialize_grouped_reset.cpp` linked in.

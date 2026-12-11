# Known issues — `c045-astra-wave-r2`

## Scope

Second round of `c045-astra-wave`. The r1 stage `1b9267d47` was reverted at `f805c332c` after both blind
reviews failed (`accept/c045-astra-wave/reviews/claude-c045-a.json`, `claude-c045-b.json`; probes in
`scratch/review/c045-astra-wave/`). **Base:** finalized seq 36 (`c040-names-rehome-r4`, finalized at
`d94a6b4d5`, STATUS `3791a8b18`, over seq 35 `c041-drift-wave`) plus the packaged `c042-snd-native-family-r3`
(`d5ee8b23b` on main `c57d0ba50`, preparing; this commit's parent). Every gate and the candidate build compose
`config/matches.json` (seq 36) **plus** `config/candidates/c042-snd-native-family-r3.json` **plus**
`config/candidates/c045-astra-wave-r2.json`: 3,147 units, 3,232 functions. c042-r3 and c045-r2 share no
function, source, move or name key; the only file both change is `config/names.json`, which is c042-r3's file
(names +122 / −8 over seq 36) plus this checkpoint's 41 added and 2 retired keys (no key or address clash). This
checkpoint therefore lands after c042-r3; if c042-r3 changes, this commit is rebased onto it. r2 was first
packaged on the staged, later reverted c040-r3 and then on c040-r4 + c042-r2; neither rebase needed a source
change. **Seq 36 check:** no new or moved function of this checkpoint, and no source path it adds, moves or
deletes, is among c040-r4's 125 moves or its 10 undone moves. Eight units revised in place here (`00170f6c`,
`001c1dc4`, `001c1abc`, `001c13f4`, `0016c0f8`, `001b6c90`, `001685c0`, `00168618`) are units seq 36 moved
byte-identically; they are edited at their seq 36 paths. No added line, name evidence or note here uses any of
the names c040-r4 dropped, and seq 36 changes no header.

Proposes **29 new functions / 3,372 bytes** (r1: 34 / 3,908; five entries / 536 B dropped, see **Revisions
from c045**). This is a candidate, not finalized credit. Frozen profiles only: 26 game, 2 middleware, 1 sdk;
these are successful selections, not uniqueness or historical compiler claims. Linker
`armlink5-inline-branchnop-v20`, literals `anonymous-string-records-v1`. Over seq 36 + c042-r3
(3,203 / 438,608 B) the composed candidate is **3,232 / 4,545 functions (71.11%), 441,980 / 1,120,082 B
(39.46%)**; over seq 36 alone (3,191 / 435,172 B) it would be 3,220 / 438,544 B. By intake: close-nm2 4 / 288 B,
close-nm3 2 / 132 B, mid-nm1 4 / 636 B, mid-nm2 7 / 996 B, the shared mid-nm1/mid-nm2 destructor unit
8 / 736 B, mid-nm4 4 / 584 B. All sizes are catalogue extents; aliases, old bodies, data, helpers and stripped
sections are excluded.

## Revisions from c045

| Finding | r2 resolution |
|---|---|
| **b-F01** (blocker): binders `func_001814e8`/`func_00181520` typed string-pointer arguments as `__softfp float` | **Dropped** both (56 + 104 B). The pointer-typed form mismatches (reviewer probe) and no non-punning spelling was found. The accepted `func_0018269c`/`func_001851f0`/`func_001971a0` stay unchanged in their seq 36 unit `src/engine/archive/archive_get_entry_data.c` (no move here). `func_00196e14`'s declaration is untouched; the r1 ABI paragraph is withdrawn. |
| **a-F01** (blocker): `func_001c7d7c` typed through the project class `TargetCubeTextureB2KJ` | `func_001c7d7c` uses the native `ResCubeTexture` and its native `GetImage(face)`. The retail difference is recorded in the pinned `include/nw/gfx/res/gfx_ResTexture.h` with a dated note: the six per-face offsets at +0x38 are one array (`toFaceImages[6]`, name **[INFERENCE]**) that `GetImage` indexes, as both retail cube consumers do (word loads at +0x38 + 4·face in 001c7d7c and 001c8244); the six named accessors read the same words as upstream; `toImagesTables` (+0x50) is unchanged. `TargetCubeTextureB2KJ`, its data struct and `target_cube_image` are deleted from `game/graphics_resource_abi.h`. The accepted `func_001c8244` now calls the native `GetImage` through a by-value helper (qualified code shape: the direct call allocates registers differently) and re-MATCHes. |
| **a-F02 / b-F03** (major): `func_001245d0` read the native camera vectors through `bss_004b97ec` and the merged `bss_004b97f8[2]` | The accepted `src/checkpoint10/collect-r2/func_00215904.cpp`, the static initializer of upstream `gfx_CameraViewUpdater.cpp`, now defines the native `CameraViewUpdater::VIEW_TARGET_POSITION`, `VIEW_UPWARD_VECTOR` and `VIEW_VIEW_ROTATE` (bound at 0x004b97ec / 0x004b97f8 / 0x004b9804, kind `bss`). Both game declarations are removed from `runtime_type_initializers.h`; `func_001245d0` reads the native statics. Both units re-MATCH; the `const` statics keep their dynamic initialization (0x5c / 0x5c). `data_002437c4` keeps its address name like the rest of its RuntimeTypeInfo family; it is `CameraViewUpdater::typeInfo` **[INFERENCE]** (upstream root definition). |
| **a-F03 / b-F07 / b-F09**: pinned `TevStage()`/`Color8()` moved out of line | Both pinned headers (`lyt_Types.h`, `ut_Color.h`) are restored to their seq 35 text, i.e. the upstream inline constructors; neither header changes in this checkpoint. **Dropped** `func_0014b54c` (TevStage C1, 64 B): with the inline constructor, the out-of-line copy is the one ARMCC emits for the one-element 12-byte array construction in its only referencing function (DrawingInput_InitDisplays, pool word 0x001498fc), which is not in this wave; it is deferred to that unit. **Dropped** `func_0017fe04` (Material C1, 92 B): under the inline header its unit refers to an emitted `Color8` C1 vector callback that would be a second definition at 0x0014b438, and the pinned `SetU32(WHITE)` body keeps a `rev` the retail entry lacks (b-F09). `func_0014b438` keeps its accepted seq 35 source `src/nw4c/lyt/lyt_func_0014b438.c` (no revision, no move). The name-only `Material::SetTevStageNum` binding (0x0014d0a4) is consistent with the inline constructor; b-F09's spelling no longer exists. |
| **a-F04 / b-F08**: per-unit inline redefinitions of header-declared members | All moved into their shared headers, with dated notes: `nn::math::VEC2()`/`VEC3()` are `{}` like `VEC4()` (project header `nn/math.h`); `TagProcessorBase()`/`~TagProcessorBase()` are inline and empty in the pinned `font_TagProcessorBase.h` (upstream declares both and supplies no body); `Material::InitMatMemNums` is inline with the upstream body in the pinned `lyt_Material.h`; and, found by the same audit, the private `LookAtTargetViewUpdater` constructor is inline with the upstream body in the pinned `gfx_LookAtTargetViewUpdater.h`. A scan of every new and revised unit finds no remaining unit-local `inline` definition of a header-declared member. All includers re-MATCH (candidate build). |
| **b-F02** (major): two models of the 19-slot user-setup collection | One model per owner: `screen.h` adds `UserSelectTopSlots` (3), `UserSelectBottomSlots` (5), `UserSetupTopSlots` (19) and `UserSetupBottomSlots` (18), arrays of four-byte `AssetSlot` pointers. The scene fields (UserSelectScene +0x234/+0x238, UserSetupScene +0x210/+0x214) and the getters 001c3124/001c357c/001c37b8/001c424c use these types; the scenes pass `->handles` to the per-slot helpers, as the title owners' cleanup endpoints do. Accepted `func_001c3988` and the declared `func_0016c358` take `AssetSlot *const *` (the 0x20-byte `DisplayHandle` element is gone), and `ScreenActionOwner`'s +0x210 word is `UserSetupTopSlots *top_slots`. The eight user scene units, 001c3988 and 0016c0f8 re-MATCH. The partial `ScreenActionOwner` view remains and is disclosed under **Inherited models**. |
| **a-F07** (minor): explicit-this C cleanups beside class destructors | The four user cleanups are class destructors of those owners (`~UserSelectTopSlots` 001c3520, `~UserSelectBottomSlots` 001c375c, `~UserSetupTopSlots` 001c39b0, `~UserSetupBottomSlots` 001c441c; D1/D2 names bound), exactly like the other four. No explicit-this C function remains in the unit. |
| **b-F04** (major): `lyt_Window.h` reorder rested on two C shadows | Accepted `func_001f01b8`/`func_001f0320` are native `Window::GetMaterial(u32) const` / `GetMaterialNum() const` in `src/nw4c/lyt/lyt_Window_GetMaterial.cpp` (moves from `src/wave18/func_001f01b8.c` and `src/wave12/func_001f0320.c`), reading the revised layout. Their native names were already bound. The unit-local `ObjectLookup`/`ObjectLookupEntry` shadows and `sound_track.h`'s `EncodedByteCount` and its declaration are deleted. The header notice now cites these readers and the destructor. |
| **b-F05** (major): native `CalcLineRectImpl` binding beside the R1 caller 00216518's shadow | **Dropped** `func_00216594` (wide `CalcStringRectImpl`, 220 B) and the `CalcLineRectImpl` name. 00216518 (an R1 caller) and its siblings 00134190/0013420c keep the inherited `TextWriterState`/`TextBounds` model; a native `CalcLineWidth` needs the removed copy destructor modelled natively, which is outside this wave. |
| **a-F05** (minor): `material.h` explicit-this Material constructor | `material.h` no longer declares `func_0017fe04`. Accepted `func_00181100` uses `new (data_002232d5) nw::lyt::Material()` (reviewer probe P7) and re-MATCHes. The two unused `MaterialInit` trial names are replaced by native Material C1/C2 names (kind `unmatched_function`, body not credited). |
| **a-F06** (minor): setup-table slot 3 took `void *` | `data_002434fc` is declared in `game/resource_dispatch.h` beside `data_00243510`, with `func_001c8890(ResTexture)`. Slot 3 moves from `src/wave3/func_001c8890.c` to `src/nw4c/gfx/gfx_ResProceduralTexture_Setup.cpp` with the native `ResTexture` value (project-written empty body) and re-MATCHes. |
| **b-F06** (minor): unreachable `ORIGINAL BUG:` claims | Withdrawn in 001c2020, 001b7e9c, 001b6c90 and 001c1d4c (label clause), and in 001c0fb8 (same class, same unit set); each now states why no null display reaches 0x0017a968. 0014aa94's null-material claim is replaced by a note on its sole caller (0x00149888 has already used the same material through 0014aaf4/0014ab30 and passes one stage). Out-of-scope sources with the same wording are listed under **Original bugs**. |
| **b-F10** (minor): two seq 35 corrections not applied | `drawing_screen.h` documents `data_001bc29c` as U+3000 followed by the terminator; `controller.h` declares `func_00179ad8(..., int reset)` with the definition's description. |
| **a-F08** (note): THIRD_PARTY.md | Lists `include/game/texture_coordinates.h` and the revised `func_00215904.cpp`. |
| **a-F09 / b-F14** (notes): stale copies | The held `src/checkpoint10/collect-r2/func_0014b54c.cpp` is deleted. The upstream `TextureFlipInfo` inside the accepted `src/nw4c/lyt_Window.cpp` stays: that unit reproduces the upstream file text, and the anonymous-namespace type is a distinct entity (no ODR clash). |
| **a-F12** (note): identical metric providers | The six wave20 sources carry **[INFERENCE]** identity notes (two copies each of `CharWriter::GetFontHeight`/`GetFontWidth` and `TextWriterBase::GetLineHeight`; which copy is the member is unproven). |
| **a-F13 / b-F13 / b-F15** (notes) | Inherited models, disclosed under **Inherited models**. |
| **a-F10 / b-F11, a-F11 / b-F12** | Argcheck and verification recomputed for r2 (**Model uses**, **Gates**). |

Other r2 changes: undated `Modified:` notices in the r1 NW4C units are dated, the LookAt destructor notice gains
its pinned-commit line, and `lyt_Window.h` keeps its 2026-10-17 line beside the 2026-12-07 one.

## New functions

| Entry | Bytes | Profile | Candidate source | Evidence and qualifications |
|---|---:|---|---|---|
| `func_00102474` | 96 | game | `src/engine/graphics/render_object_slots_destroy_all.cpp` | Eight records, stride 0xe0, native GfxObject pointer at +0xdc. Each non-null pointer is destroyed through the native allocator/destructor and cleared; the per-element reference and SafeDestroy expansion are qualified. No C shadow vtable. |
| `func_001177a0` | 92 | middleware | `src/engine/system/vram_allocator_allocate_bank_zero.c` | First-bank counterpart of 001177fc; allocate, require a positive returned slot, take its address from the same bank. Using the same bank local for both operations changes scheduling; no provenance claim for the profile. |
| `func_001245d0` | 212 | game | `src/nw4c/gfx/gfx_LookAtTargetViewUpdater_Create.cpp` | Allocator-only `LookAtTargetViewUpdater::Create`: allocate the 16-byte wrapper and 32-byte resource; initialize target/up from the native `CameraViewUpdater::VIEW_TARGET_POSITION`/`VIEW_UPWARD_VECTOR` (0x004b97ec/0x004b97f8). The header-inline no-work VEC3 construction and private constructor and the global placement new preserve allocation order and the wrapper-null branch; failure paths under **Original bugs**. |
| `func_0013e2b8` | 96 | game | `src/sdk/misc/ac_ipc_00240042_add_deny_ap_type.c` | AC command 0x24: input/output are separate 512-byte configuration parameters that may alias (the caller 0013614c passes the same address and mask 0x40). Save both words of the TLS slot, install its output descriptor, issue the IPC, restore both words on both paths. Scheduling and ABI below. |
| `func_0014aa94` | 96 | game | `src/engine/layout/display_set_tev_stages.cpp` | Get binding zero's native Material; narrow the count to u8 for `SetTevStageNum`, then copy TevStage elements using the full signed count. The sole caller has already used the same material and passes one stage. No alias to an accepted C-view provider. |
| `func_0014d058` | 76 | middleware | `src/nw4c/lyt/material_tev_stage_arrays.cpp` | Mutable `Material::GetTevStageAry`; same capacity-dependent offset calculation as the existing const overload. Preserve its ordered helper chain in the same middleware TU. |
| `func_0014e4cc` | 56 | game | `src/nw4c/lyt/lyt_Material_Init.cpp` | Native `Material::Init`: black, white, copied white; clear both six-field count groups (header-inline upstream `InitMatMemNums`), pointer and flag. Distinct native Color8 references, uniform-byte fill and Set copy are code-shaping. Constructors at 0017fe04 and 0016aaa0 call the same entry. |
| `func_0015e998` | 68 | game | `src/engine/layout/display_data_set_part_color.c` | Store four bytes in the selected display part; call the surface updater with the stored channels, not the incoming expressions. That spelling affects register selection. |
| `func_001651b8` | 308 | game | `src/nw4c/lyt/window_bottom_texcoords.cpp` | Lower-left window texture coordinates: same six flip rules as retained lower-right 001652ec. Unsigned widening of corner samples, inline lookup and writable .data declaration with read-only references affect the compiled form. |
| `func_00169e8c` | 272 | game | `src/nw4c/font/font_RectDrawer_SetVertexColor.cpp` | RectDrawer: normalize the two colors, then choose four corner vectors for the gradation mode. The same-unit normalizer and native no-work VEC4 default construction matter; all eight workspace components are assigned before use. |
| `func_0016e06c` | 52 | game | `src/engine/layout/resource_descriptor_constructors.cpp` | The base default constructor stores the descriptor defaults before the derived vptr and kind=1; count and names start at zero. Out-of-line base and derived constructors belong together for this match; DSO/TU provenance is not claimed. |
| `func_00170f20` | 76 | game | `src/game/common/ui_transform_cache.c` | Reset four TransformEntry records through the existing getter. Co-locating that definition and using the four-iteration loop, rather than standalone direct indexing, shapes code. No assertion about out-of-range gameplay input. |
| `func_0019ec88` | 112 | sdk | `src/sdk/apt/apt_close_session_and_unlock.c` | Close the APT session, check with the current PC, release a nonzero mutex, handle failure. Both sign-test paths contain `__nop()`; the compiler folds them to one hardware hint. Different from an armlink branch NOP. |
| `func_001af644` | 248 | game | `src/game/text/tag_flow_digit.cpp` | Decimal digit accumulator, four phases. At completion, divide by accumulated width, restore X/Y into the native writer without touching Z, and clear bit 0 with a word RMW. Mixed-width bitfields and representation-preserving copies are code-shaping; zero-width path retained. |
| `func_001b6d58` | 92 | game | `src/game/common/icon_collection_destructors.cpp` | `~MenuOptionGroup`: six top-title asset slots (getter 001b6bf4). The native complete/base destructor aliases denote one body. |
| `func_001b7f64` | 92 | game | `src/game/common/icon_collection_destructors.cpp` | `~TitleBottomLogoGroup`: four bottom-title asset slots (001b7e00), distinct from the six-slot top owner. Same AssetSlot cleanup. |
| `func_001c1094` | 96 | game | `src/game/menu/fixed_display_slots_destroy.cpp` | Three eight-byte exam entries (001c0ec0); release clears both words of the reloaded entry. Complete/base aliases share the entry. |
| `func_001c15a4` | 92 | game | `src/game/common/icon_collection_destructors.cpp` | `~L044TrainingFrame`: twenty-seven record asset slots (001c10f4). Bar slots 5–16 are only part of the owner; 001c1190 uses 17–26. Complete/base aliases are not double credit. |
| `func_001c1c18` | 92 | game | `src/game/menu/fixed_display_slots_destroy.cpp` | Nine four-byte calendar SelectionCells (001c1a20). Clear the resource pointer of the reloaded allocation; complete/base aliases share the entry. |
| `func_001c20fc` | 92 | game | `src/game/common/icon_collection_destructors.cpp` | `~W18DisplayCollection`: ten ability asset slots (001c1f84). Both ability scenes use this owner; complete/base aliases share the entry. |
| `func_001c3520` | 92 | game | `src/game/common/icon_collection_destructors.cpp` | `~UserSelectTopSlots`: three four-byte asset slots; getter 001c3124, UserSelectScene+0x234. Complete/base aliases share the entry. |
| `func_001c375c` | 92 | game | `src/game/common/icon_collection_destructors.cpp` | `~UserSelectBottomSlots`: five four-byte asset slots; getter 001c357c, UserSelectScene+0x238. Complete/base aliases share the entry. |
| `func_001c39b0` | 92 | game | `src/game/common/icon_collection_destructors.cpp` | `~UserSetupTopSlots`: nineteen four-byte asset slots; getter 001c37b8, UserSetupScene+0x210. Complete/base aliases share the entry. |
| `func_001c441c` | 92 | game | `src/game/common/icon_collection_destructors.cpp` | `~UserSetupBottomSlots`: eighteen four-byte asset slots; getter 001c424c, UserSetupScene+0x214. Complete/base aliases share the entry. |
| `func_001c74e8` | 120 | game | `src/nw4c/gfx/gfx_ResTexture_Setup.cpp` | Pinned native `ResTexture::Setup` overload: five-way dispatch through the setup table at 002434fc (declared in `game/resource_dispatch.h`); a void inline dispatcher with return-of-hook in each arm preserves a separate image-hook call. No struct/table casts. |
| `func_001c7d7c` | 156 | game | `src/nw4c/gfx/gfx_ResCubeTexture_Cleanup.cpp` | Native `ResCubeTexture` cleanup, the second entry of the five-hook table at 00243510 (cell 00243514). Faces through the native `GetImage` over the retail +0x38 face-offset array. Cube and face by value, resolved image by reference (code-shaping); no metadata or table credit. |
| `func_001cf104` | 200 | game | `src/nw4c/lyt/lyt_Window_dtor.cpp` | Native Window D1. Release non-user-owned frame materials, frame storage, window material and content texture coordinates, then Pane D2. Deduced private-frame cleanup templates, override declaration order and v20 removal of D0 are qualified; no credit for D0. |
| `func_001e3420` | 72 | game | `src/game/question/question_record_get_position_id.c` | No record table → 0xffff; otherwise mask the two decremented bytes (section and number) and the set byte into their 5/6/5-bit fields. Named unsigned locals before the OR affect register allocation. |
| `func_001f5944` | 40 | game | `src/sdk/snd/ndsp_publication_event_init.cpp` | Placement value-initialize SignalState at data_00242d90+8 and register the existing APT/NDSP cleanup entry. Separate initialization/registration helpers and `__schedule_barrier` preserve the two stores before registration; the barrier is not a CPU fence. |

## Shared layouts and revised interfaces

Collection names and source-level destructor identities are **[INFERENCE]**. The getters allocate each missing
entry separately, initialize its first pointer, and supply their own singleton, cleanup address and DSO anchor at
the registration site. Where the call was erased, its original name cannot be read back. The native D1/D2 aliases
emitted by ARMCC are additional evidence for a single destructor section, not two credits. The release helpers
deliberately capture the allocation before calling the event release, then **reload** the table entry before
clearing its contents and delete the captured pointer before nulling the array entry. Inlining the helper layers
and specializing the count shape the register assignment for every destructor row. All eight
`icon_collection_destructors.cpp` rows are class destructors over `AssetSlot *handles[N]` owners.

| Owner | Getter | Singleton / extent | Entries and allocation | Evidence beyond the destructor |
|---|---|---|---|---|
| Top title (`MenuOptionGroup`) | 001b6bf4 | 00290d3c..00290d54 | 6 × 4 B | 001b6c90 initializes six; 00168618 releases six. |
| Bottom title (`TitleBottomLogoGroup`) | 001b7e00 | 00290d18..00290d28 | 4 × 4 B | Both title scenes keep separate top/bottom pointers; 001685c0 releases four. |
| Record (`L044TrainingFrame`) | 001c10f4 | 00290ef4..00290f60 | 27 × 4 B | Getter return stored at RecordScene+0x17c and passed straight to 001c1578; 001c13f4 releases 27. |
| Ability (`W18DisplayCollection`) | 001c1f84 | 00290e70..00290e98 | 10 × 4 B | 001c2020 initializes ten; 00170f6c releases ten. |
| User select top / bottom (`UserSelectTopSlots` / `UserSelectBottomSlots`) | 001c3124 / 001c357c | 3 pointer entries / 00290f78..00290f8c | 3 / 5 × 4 B | UserSelectScene+0x234 / +0x238; onEnter, onInit, onExit and the destructor pass the owner's handles to the load, show and release helpers. |
| User setup top / bottom (`UserSetupTopSlots` / `UserSetupBottomSlots`) | 001c37b8 / 001c424c | 19 pointer entries / 00290fd4..0029101c | 19 / 18 × 4 B | UserSetupScene+0x210 / +0x214 (stores at 0x001be6a0..0x001be6a4). 001c3988, 0016c358 and the action list 0016c0f8 read the same four-byte slots (only +0 of each). |
| Exam (`ExamResultIconSlots`) | 001c0ec0 | 12-byte owner | 3 × 8 B | ExamScene+0xe0; one ResourceEvent pointer initialized, two words cleared. Footer at +0xe4 remains separate. |
| Main menu (`W17SmallCollection`) | 001c1a20 | 00290e08, 36-byte owner | 9 × 4 B | Scene+0x220; calendar selection/position and cleanup use SelectionCell::object. |

`screen.h` owns the shared four-byte AssetSlot and the six title/user owners. `resource_runtime.h` no longer
defines a duplicate; `controller_transitions.h`, `playback_screen.h`, `selection_cleanup.h` and
`scene_classes.h` distinguish both title getters, fields and consumers; `scene_classes.h`,
`scene_enter_decls.h` and `screen_actions.h` type the four user owners, their getters and the 19-slot consumers.
`category_progress.h`, `display_groups.h` and `widget_slots.h` replace the partial record owner, retype its
resource accessors, and distinguish the ten-entry ability collection. `selection_collections.h`,
`display_groups.h`, `object_pool.h`, `menu_controller.h`, `scene_classes.h` and `resource_runtime.h` type the
calendar and exam allocations and their consumer interfaces. Unrelated WidgetSlot/DisplayHandle layouts are
unchanged. The original mid-nm1 `RETYPE-EVIDENCE.json` identifies each getter, consumer, source hash and
original comparison; its historical includer count is **not** used as this checkpoint's closure.

Additional contracts:

- `render_object_slots.h`: single external array model for 0x004989cc..0x004990cc (exclusive); eight native
  GfxObject pointers at offset 0xdc in 0xe0-byte records. The preceding CameraSelection ends at the array base;
  no separately bound interior globals or fictitious callbacks. Record-prefix meaning is unknown.
- `text_flow.h`: bit 0 is cleared by word RMW, bit 1 tested by byte loads in the two position walkers.
  State+0x24/+0x28 and +0x2c/+0x30 are paired floats. Six dimension/line-space providers use shared CharWriter,
  WideTextWriter and Font definitions instead of independent shadow classes.
- `nw/lyt/lyt_Window.h`: `GetMaterial` 001f01b8, `GetMaterialNum` 001f0320 and `~Window` 001cf104 use the
  material pointer at +0x164 and the byte frame count at +0x168. Moving the inherited GetVtxColor declaration
  before the destructor affects key-function emission, not the inherited slots. No Frame visibility change. GPL
  adaptation is dated in the header.
- `nw/gfx/res/gfx_ResTexture.h`: `ResCubeTextureData::toFaceImages[6]` at +0x38 replaces the six named offset
  members (same offsets, same named accessors); `GetImage(face)` indexes it.
- `nn/math.h`: the no-work VEC4 default constructor is inferred from the fully initialized RectDrawer workspace
  and the independent Window uniform-workspace construction (empty vs initializing control builds); VEC2/VEC3
  follow from the tag processor constructors and LookAt `Create`. None specifies values for unassigned
  components.
- `nw/font/font_TagProcessorBase.h`, `nw/lyt/lyt_Material.h`, `nw/gfx/gfx_LookAtTargetViewUpdater.h`: header
  inline bodies as listed under **Revisions** (a-F04 / b-F08).
- `game/resource_dispatch.h`: the setup table `data_002434fc` and slot 3 `func_001c8890(ResTexture)` beside
  the cleanup table; `game/graphics_resource_abi.h` loses the project cube class.
- `game/runtime_type_initializers.h`: the camera vector declarations are removed (native statics).
- `texture_coordinates.h`: native VEC2, Size, TexSize, u8 and six 10-byte flip rules. Public NintendoWare4Ctr
  15ddb5632db5a6f0d2f46e3827fc78df468684bd supplies the layout/formula; the 60-byte table at 002436dc has digest
  `10d266c8be6e02ebe3b41cbe722e9e4f7f6b1c7c61fe47ed4b4d1f4eeb79212e`. Reads through a const reference do not
  require the external .data object itself to be const: the const-object control changes 001651b8 at +0x1d but
  not the right-bottom function. This is an explicit code-shape qualification, not data credit.
- `apt_close_session_internal.h`: shared internal close-and-check inlines preserve the existing game-profile
  0011516c interface and the sdk-profile 0019ec88. Both use `__forceinline`, `__current_pc` and shared
  `__svc(0x23)`; the latter additionally uses `static __inline`, `__nop` and `__svc(0x14)`.
- `sound_track.h`: `EncodedByteCount` and the `func_001f0320` declaration are removed (native Window).
- `drawing_screen.h`, `controller.h`, `material.h`: comment/declaration corrections listed under **Revisions**.

## Seq 35 review corrections

- **Two native tag processors, not a C formatter or a second vptr view.** The static initializer at 001f5488
  calls 0015f590 at 001f55b4 on 0049daa4 and 001aff80 at 001f55c8 on 0049db14. At the associated vtable headers
  002234d4 / 002235ec both ABI words are zero. Their four address-point entries are respectively
  `{0015f5a0, null, 0015f054, 0015f3f4}` and `{001aff90, null, 001afa6c, 001afe6c}`: complete destructor,
  VFE-null deleting destructor, Process and CalcRect. The TextBox setter installs these at +0xf4 and sets the
  dirty flag at +0xfe. The native base is `nw::font::TagProcessorBase<wchar_t>`; game class names and their
  common state base are **[INFERENCE]**, not recovered RTTI. The two extents are bounded by the next referenced
  globals, 0x70 / 0x64. Padding after the common 0x48 prefix is not assigned meanings. The named virtual
  overrides preserve all four slots; declaring Process before the destructor selects an undefined key function
  without changing slot order. No vtable bytes are supplied by the game source.
- **One shared state, including the c045 digit/position workers.** Rich Process and CalcRect call 0017a5f0
  (0015f1c8/0015f1e8, 0015f488/0015f4ac). Plain Process calls 001af644 and 001af59c (001afa88, 001afbcc); plain
  CalcRect calls 001af59c at 001afef4. The receiver begins at the processor, not at a second structure.
  `text_flow.h` therefore replaces the old `TextFlowState` manual vptr with the native base; +0x44 is the line
  limit, set at 00170684/00170748 and read by 00170c20. The formatter functions themselves need no member
  access; C has incomplete game types only. `static_objects.h` no longer defines W15fObjectA/B, and
  `text_formatter.h` is removed. The four native lifecycle bodies (16/4 bytes each pair) re-MATCH, as do the
  three tag workers and both credited formatting users. The header-inline empty base operations and no-work
  vector default constructions preserve the sole final-vptr install observed in each constructor. The two
  eliminated D0s do not earn credit.
- **Exam +0xe0.** Getter 001c0ec0 owns the three pointer words at 00290e54..00290e60 and allocates eight bytes
  per entry. 00163770 passes the scene field to 001c0e7c at 001640b4 and 001640cc with indices 1 and 2; no
  reachable negative index at those calls. 00178154 passes it to 00173dac, and 001a0550 to 001c1068 at 001a05cc.
  The latter does not read the receiver. The former two test the word at +4, now `PairHandle::active`, distinct
  from the event pointer at +0. Their local ActionSlots/W6DisplayHandle and W17Panel1068 types are gone. The
  destructor clears both words after reloading the entry, as does 001c0f5c. The getter does **not** initialize
  the flag when it initializes the pointer.
- **Exam +0xe4.** The separate footer singleton at 0023efd8 has **one** pointer; getter 001c1c74 requests eight
  bytes at 001c1cac/001c1cb0. 001c1d4c fills the display pointer, 001c1e6c sets the +4 enabled word, 001c1cfc
  clears both words. The scene, initializer, release, 001c1dc4 and the R1 stand-in for 001a2814 now all agree
  with the existing `DisplayRegistration` users 00173d90/001c1ddc/001c1e6c. This is not the 0x34-byte
  WidgetSlot, nor does it change the calendar or three-entry exam owner. A released event's initial
  `bound.base` is precisely the pointer stored here. The nonthrowing badge descriptor factory can leave the table
  pointer null before 0017a818 (retained `ORIGINAL BUG`); a failed display creation never reaches the label call
  with a null display (b-F06).
- **ItemPage.** 001de638 calls 0017a4e8 at 001de82c, then passes that page at 001de838 to 0015f7e4. The reset
  writes -1 at +8, four words (eight UTF-16 code units) to each row referenced through +0x18 and a byte at
  0015f81c through +0x1c. A row local and a bounded eight-element loop match; inlining the row lookup into
  `memset` changes scheduling. `ItemPage::flags` remains signed (0015f834 uses a sign-extending byte load). No
  ResetEntryCollection/ResetEntry type remains.
- **Caller qualifications.** 0017a034 has excluded a null node and dispatched kind 1 before calling 001ea1cc at
  0017a0b4. No unguarded-index/null defect at that call. The five previously undocumented shaping spellings,
  eight missing comments, and four R1 provenance omissions are identified by source in the revised-unit table.
  `screen = this` in 001616f8, the `(int)column` cast in 00172b38 and signed-char casts in 001ddfb4 are not
  matching requirements. The 001bc29c string used by the idiom scene is U+3000 followed by the terminator, **not**
  empty (now also in `drawing_screen.h`). Standalone matching of 001616f8 requires the 001e0afc companion as well
  as `removed_initializers.c` so all three removed definitions have callers.

## Revised and moved existing units

**69** accepted sources are revised in place (69 credited functions in 68 units plus the helper-only
`tu441_removed_helpers.c`): the 56 r1 revisions (seq 36 paths) and 13 r2 revisions. **12** previously
credited functions move to **8** destination units and keep their credit exactly once (table after the
revisions). Paths are those of the composed ledger. Unchanged accepted sources whose headers changed are
header dependents (**Header-dependent units**), not revisions.

| Existing source (candidate path) | Credited entries | Profile | Revision |
|---|---|---|---|
| `src/checkpoint10/collect-r2/func_001c8244.cpp` | `func_001c8244` | game | r2: read the six faces through the native `ResCubeTexture::GetImage` (retail +0x38 array, pinned-header note) via a by-value helper instead of the retired `target_cube_image`; the helper is a qualified register-assignment shape. |
| `src/checkpoint10/collect-r2/func_00215904.cpp` | `func_00215904` | middleware | r2: define the native `CameraViewUpdater::VIEW_TARGET_POSITION`/`VIEW_UPWARD_VECTOR`/`VIEW_VIEW_ROTATE` (upstream `gfx_CameraViewUpdater.cpp`, SPDX and dated notice) instead of `bss_004b97ec` and the merged `bss_004b97f8[2]`; `data_002437c4` unchanged. |
| `src/checkpoint11/text_flow_x-r6.cpp` | `func_001af59c` | middleware | Use the shared tag flags and the anchored X/Y coordinate model. |
| `src/checkpoint11/text_flow_y-r5.cpp` | `func_0017a5f0` | sdk | Use the shared tag flags and the anchored X/Y coordinate model. |
| `src/engine/layout/character_panel_set_slot_text.c` | `func_0016e47c` | game | Qualify the if-chain dispatch helper. |
| `src/engine/layout/display_handle_set_active.c` | `func_00173dac` | game | Read/normalize PairHandle::active; use the event’s actual display prefix. |
| `src/engine/layout/display_set_binding_color.c` | `func_0015ea0c` | sdk | Qualify the blue/green/red assignment order on the white-default path. |
| `src/engine/layout/display_set_corner_color.cpp` | `func_00167e08` | game | Qualify the 0,2,1,3 case order. |
| `src/engine/layout/screen_create_masked_slots.c` | `func_0017697c` | game | Qualify the named target_screen and active locals. |
| `src/engine/layout/text_formatter_format_rich.c` | `func_0015ecf4` | game | Use the opaque rich processor receiver; qualify the default-branch helper and src[in_idx] switch. |
| `src/engine/layout/text_widget_set_formatted_text.cpp` | `func_00170c20` | game | Use the distinct native processors; retain the register-shaping local for the +0x44 load. |
| `src/engine/layout/widget_slot_apply_layout.c` | `func_001667e8` | game | Retype the record graph slot array and local slot variables to AssetSlot; position/visibility operate on the pointed-to event, not the allocation tail. |
| `src/engine/layout/widget_slot_set_active.c` | `func_0016c07c` | game | Retype the record graph slot array and local slot variables to AssetSlot; position/visibility operate on the pointed-to event, not the allocation tail. |
| `src/engine/layout/widget_slot_set_position.c` | `func_0016c020` | game | Retype the record graph slot array and local slot variables to AssetSlot; position/visibility operate on the pointed-to event, not the allocation tail. |
| `src/game/ability/ability_icons_prepare.c` | `func_001c2020` | game | Access the four-byte ability slot and its ResourceEvent pointer; leave the pointee and animation/render contracts unchanged. r2: withdraw the unreachable null-display `ORIGINAL BUG` (b-F06). |
| `src/game/ability/ability_icons_set_anim.c` | `func_00170fc4` | game | Access the four-byte ability slot and its ResourceEvent pointer; leave the pointee and animation/render contracts unchanged. |
| `src/game/ability/w18_display_collection_release_resources.cpp` | `func_00170f6c` | game | Access the four-byte ability slot and its ResourceEvent pointer; leave the pointee and animation/render contracts unchanged. |
| `src/game/common/optional_panel_collection.cpp` | `func_001b44fc`, `func_001b4870` | game | Shared unit with the optional-panel destructor; getter unchanged. Qualify the clear_handles helper. |
| `src/game/common/scalar_collection_create_objects.cpp` | `func_00172b38` | game | Qualify the create_scalar_object wrapper; the int column cast is not a matching requirement. |
| `src/game/common/visual_owner_draw_kind1_number.c` | `func_001ea1cc` | game | Withdraw unreachable null/kind ORIGINAL BUG; only the checked kind-1 case calls this function. |
| `src/game/exam/exam_action_slot_check.c` | `func_001c0e7c` | game | Read the same +4 active flag through PairHandle, no local ActionSlots. Caller supplies only 1 or 2. |
| `src/game/exam/exam_frame_slots_init.c` | `func_001c0fb8` | game | Qualify the initialize_slot(s) helper layers. r2: withdraw the same unreachable label-setup claim (b-F06 class). |
| `src/game/exam/exam_new_badge_init.c` | `func_001c1d4c` | game | Initialize the real eight-byte DisplayRegistration element, retaining null-preserving first-member conversion. r2: withdraw the unreachable label-setup clause (b-F06); the descriptor-allocation claim is kept. |
| `src/game/exam/exam_new_badge_release.c` | `func_001c1cfc` | game | Release the event and clear the reloaded footer registration’s pointer and enabled word. |
| `src/game/exam/exam_scene_request_new_icon_descriptor_table.cpp` | `func_001c1dc4` | game | Use the footer registration pointer array passed from +0xe4 (receiver unread). |
| `src/game/menu/menu_calendar_months_set_anim.c` | `func_001c1bf0` | game | Use the nine calendar slots and four-byte SelectionCell elements; no widget tail on the allocations. |
| `src/game/menu/menu_calendar_slot_show_pos.c` | `func_0016fcdc` | game | Use the nine calendar slots and four-byte SelectionCell elements; no widget tail on the allocations. |
| `src/game/menu/w17_small_collection_release_resources.cpp` | `func_001c1abc` | game | Use the nine calendar slots and four-byte SelectionCell elements; no widget tail on the allocations. |
| `src/game/question/question_choice_answer_playback.c` | `func_001608b4` | game | Qualify the shared case 5/6 goto path. |
| `src/game/question/question_choice_text_controller.c` | `func_00179ad8` | game | Identify the four inferred removed-helper names. r2: `controller.h` declares the parameter as `reset` (b-F10). |
| `src/game/question/question_handwriting_reset_entries.c` | `func_0015f7e4` | game | Reset shared ItemPage::cached_kind, the eight-code-unit row and the signed byte flag. |
| `src/game/question/question_handwriting_toggle_answer_view.c` | `func_001ddfb4` | game | Identify the three inferred erased helpers; the signed-char casts are not matching requirements. |
| `src/game/question/question_prompt_header_init.c` | `func_001de2c0` | game | Identify the two inferred erased helpers and qualify the out-parameter tens-digit helper. |
| `src/game/record/category_progress_bars_update.c` | `func_001c134c` | game | Use the complete record-frame owner and a four-byte AssetSlot; the twelve chart bars remain entries 5..16, not the whole owner. |
| `src/game/record/record_graph_bind_slot.c` | `func_0016bf90` | game | Use the complete record-frame owner and a four-byte AssetSlot; the twelve chart bars remain entries 5..16, not the whole owner. |
| `src/game/record/record_graph_render_bars.c` | `func_001c144c` | game | Use the complete record-frame owner and a four-byte AssetSlot; the twelve chart bars remain entries 5..16, not the whole owner. |
| `src/game/record/w18_wide_display_collection_release_resources.cpp` | `func_001c13f4` | game | Unify the 27-slot release provider with the existing RecordScene frame type and scene_lifecycle.h declaration. |
| `src/game/scenes/scene_02_dtor.cpp` | `func_001bb8e4` | game | r2: pass `slots3->handles`/`slots5->handles` of the typed user select owners. |
| `src/game/scenes/scene_02_enter.cpp` | `func_001ba5b8` | game | r2: store the typed owners returned by 001c3124/001c357c and pass their handles. |
| `src/game/scenes/scene_02_exit_impl.cpp` | `func_001ba280` | game | r2: pass `slots3->handles`/`slots5->handles` of the typed user select owners. |
| `src/game/scenes/scene_02_init.cpp` | `func_001ba338` | game | r2: pass `slots3->handles`/`slots5->handles`; R1 caller (`initialize_user_geometry`), matched with its helper. |
| `src/game/scenes/scene_03_dtor.cpp` | `func_001c0d54` | game | r2: pass `slots19->handles`/`slots18->handles` of the typed user setup owners. |
| `src/game/scenes/scene_03_enter.cpp` | `func_001be68c` | game | r2: store the typed owners returned by 001c37b8/001c424c and pass their handles. |
| `src/game/scenes/scene_03_exit_impl.cpp` | `func_001be180` | game | r2: pass `slots19->handles`/`slots18->handles` of the typed user setup owners. |
| `src/game/scenes/scene_03_init.cpp` | `func_001be248` | game | r2: pass `slots19->handles`/`slots18->handles` of the typed user setup owners. |
| `src/game/scenes/scene_12_dtor.cpp` | `func_00162f9c` | game | Qualify extracting the exit path in a helper. |
| `src/game/scenes/scene_12_init.cpp` | `func_001616f8` | game | Name the two inferred R1 helpers; the `screen = this` alias is not a matching requirement. |
| `src/game/scenes/scene_15_init.cpp` | `func_001b8c14` | game | Qualify the enable_control_reset wrapper. |
| `src/game/scenes/user_setup_scene_apply_action_list.cpp` | `func_0016c0f8` | game | r2: the owner view's +0x210 word is `UserSetupTopSlots *top_slots`; pass its handles to 0016c358/001c3988. |
| `src/game/title/menu_option_group_create_top_displays.cpp` | `func_001b6c90` | game | Use the four-byte slot element where inspected, and the four-slot title-bottom owner wherever applicable; original resource lookup and callback order unchanged. r2: withdraw the unreachable label-setup `ORIGINAL BUG` (b-F06). |
| `src/game/title/menu_option_group_release_bottom_resources.cpp` | `func_001685c0` | game | Use the same AssetSlot** argument at both title cleanup endpoints; the loops visit respectively four and six slots. |
| `src/game/title/menu_option_group_release_top_resources.cpp` | `func_00168618` | game | Use the same AssetSlot** argument at both title cleanup endpoints; the loops visit respectively four and six slots. |
| `src/game/title/title_bottom_logo_load.c` | `func_001b7f38` | game | Use the four-byte slot element where inspected, and the four-slot title-bottom owner wherever applicable; original resource lookup and callback order unchanged. |
| `src/game/title/title_bottom_logo_prepare.c` | `func_001b7e9c` | game | Use the four-byte slot element where inspected, and the four-slot title-bottom owner wherever applicable; original resource lookup and callback order unchanged. r2: withdraw the unreachable null-display `ORIGINAL BUG` (b-F06). |
| `src/game/title/title_bottom_logo_select.c` | `func_00167f7c` | game | Use the four-byte slot element where inspected, and the four-slot title-bottom owner wherever applicable; original resource lookup and callback order unchanged. |
| `src/game/title/title_top_logo_select.c` | `func_00168118` | game | Use the four-byte slot element where inspected, and the four-slot title-bottom owner wherever applicable; original resource lookup and callback order unchanged. |
| `src/game/user/user_setup_top_set_anim.c` | `func_001c3988` | game | r2: take `AssetSlot *const *` (nineteen four-byte slots) instead of the 0x20-byte `DisplayHandle` element; only +0 is read. |
| `src/models/func_001a2814/tu441_removed_helpers.c` | helper only | game | R1 stand-in for the footer update now takes DisplayRegistration **; erased identity remains [INFERENCE]. |
| `src/sdk/apt/apt_close_session.c` | `func_0011516c` | game | Share the close-and-check helper with the sdk counterpart; same ABI and failure path. |
| `src/wave13/func_00181100.cpp` | `func_00181100` | game | r2: construct with `new (data_002232d5) nw::lyt::Material()` instead of `::operator new` plus the explicit-this `func_0017fe04` alias (a-F05). |
| `src/wave17/func_001c1068.cpp` | `func_001c1068` | game | Use the same three-entry owner passed from +0xe0 (receiver unread). |
| `src/wave17/func_001c1578.cpp` | `func_001c1578` | game | Use L044TrainingFrame as passed directly by RecordScene::onEnter, replacing the separate W17Panel1578 declaration. |
| `src/wave18/func_001b7f50.cpp` | `func_001b7f50` | game | Use the four-byte slot element where inspected, and the four-slot title-bottom owner wherever applicable; original resource lookup and callback order unchanged. |
| `src/wave20/func_0017a690.cpp` | `func_0017a690` | game | Use shared native WideTextWriter/CharWriter/Font contracts instead of a local member/object model. r2: [INFERENCE] identity note (a-F12). |
| `src/wave20/func_0017a6c8.cpp` | `func_0017a6c8` | game | Use shared native WideTextWriter/CharWriter/Font contracts instead of a local member/object model. r2: [INFERENCE] identity note (a-F12). |
| `src/wave20/func_001f004c.cpp` | `func_001f004c` | game | Use shared native WideTextWriter/CharWriter/Font contracts instead of a local member/object model. r2: [INFERENCE] identity note (a-F12). |
| `src/wave20/func_001f0078.cpp` | `func_001f0078` | game | Use shared native WideTextWriter/CharWriter/Font contracts instead of a local member/object model. r2: [INFERENCE] identity note (a-F12). |
| `src/wave20/func_001f48f4.cpp` | `func_001f48f4` | game | Use shared native WideTextWriter/CharWriter/Font contracts instead of a local member/object model. r2: [INFERENCE] identity note (a-F12). |
| `src/wave20/func_002175b4.cpp` | `func_002175b4` | game | Use shared native WideTextWriter/CharWriter/Font contracts instead of a local member/object model. r2: [INFERENCE] identity note (a-F12). |

| Moved entry | From (accepted) | To (candidate unit) | Profile | Reason |
|---|---|---|---|---|
| `func_00164b7c` | `src/engine/layout/resource_descriptor_default_ctor.cpp` | `src/engine/layout/resource_descriptor_constructors.cpp` | game → game | Base and derived constructors share one unit (0016e06c). |
| `func_001f1610` | `src/nw4c/lyt/lyt_Material_GetTevStageAry.cpp` | `src/nw4c/lyt/material_tev_stage_arrays.cpp` | middleware → middleware | Const and mutable GetTevStageAry share their offset helpers (0014d058). |
| `func_00174454` | `src/game/common/ui_transform_cache_get.c` | `src/game/common/ui_transform_cache.c` | game → game | Getter co-located with the reset (00170f20). |
| `func_001652ec` | `src/checkpoint15/func_001652ec.cpp` | `src/nw4c/lyt/window_bottom_texcoords.cpp` | middleware → game | Both bottom-corner helpers in one unit (001651b8). |
| `func_0015f590`, `func_001aff80`, `func_0015f5a0`, `func_001aff90` | `src/wave15/func_0015f590.cpp`, `src/wave15/func_001aff80.cpp`, `src/wave2/func_0015f5a0.c`, `src/wave3/func_001aff90.c` | `src/game/text/tag_processors.cpp` | game → game | Native constructors and destructors of the two tag processors. |
| `func_001c6afc` | `src/checkpoint10/func_001c6afc.cpp` | `src/nw4c/gfx/gfx_LookAtTargetViewUpdater_dtor.cpp` | game → game | Native LookAtTargetViewUpdater D1 provider. |
| `func_001f01b8`, `func_001f0320` | `src/wave18/func_001f01b8.c`, `src/wave12/func_001f0320.c` | `src/nw4c/lyt/lyt_Window_GetMaterial.cpp` | game → game | r2 (b-F04): native `Window::GetMaterial(u32) const` / `GetMaterialNum() const` replace the `ObjectLookup`/`EncodedByteCount` shadows; `GetMaterial` spells out the upstream `GetContentMaterial`/`GetFrameMaterial` bodies that the retail override contains inline (written-out callee bodies are a qualified code shape). |
| `func_001c8890` | `src/wave3/func_001c8890.c` | `src/nw4c/gfx/gfx_ResProceduralTexture_Setup.cpp` | game → game | r2 (a-F06): setup-table slot 3 takes the native `ResTexture` value; empty body written for the project. |

## Name bindings

**+41 / −2** against the c042-r3 parent (no changed record): the 30 r1 keys that survive, three native camera
statics and eight user-owner destructor aliases; the two unused `MaterialInit` trial spellings at 0017fe04 are
retired in favour of the native Material C1/C2 names (kind `unmatched_function`: the body is not credited, the
binding serves `func_00181100`'s new-expression). Dropped with their functions: Color8 C1/C2, TevStage C1/C2,
wide `CalcStringRectImpl` and `CalcLineRectImpl` (r1 keys, never on main). D1/D2 and C1/C2 names at one address
are aliases. Names suggest identity; none opens additional byte credit.

| Name | Address | Kind | Evidence |
|---|---:|---|---|
| `_ZN2nw3gfx23LookAtTargetViewUpdater6CreateEPNS_2os10IAllocatorE` | `001245d0` | function | [INFERENCE] Called by camera setup with only an allocator; allocates exactly 16- and 32-byte native objects, installs existing LookAtTargetViewUpdater vtable, and initializes the same target and up vectors as the pinned native overload. |
| `_ZN2nw3lyt8Material14SetTevStageNumEh` | `0014d0a4` | unmatched_function | [INFERENCE] Input u8 count; initializes new 12-byte TevStage entries with the combiner defaults, then updates m_MemNum.tevStage. |
| `_ZN16RichTagProcessorC1Ev` | `0015f590` | function | [INFERENCE] Game wide tag processor: the startup initializer calls 0x0015f590 and registers 0x0015f5a0; its vptr is 0x002234dc, where slot 0 is the destructor, slot 1 is null and slots 2/3 implement Process/CalcRect. The native complete/base aliases share one entry. |
| `_ZN16RichTagProcessorC2Ev` | `0015f590` | function | [INFERENCE] Game wide tag processor: the startup initializer calls 0x0015f590 and registers 0x0015f5a0; its vptr is 0x002234dc, where slot 0 is the destructor, slot 1 is null and slots 2/3 implement Process/CalcRect. The native complete/base aliases share one entry. |
| `_ZN16RichTagProcessorD1Ev` | `0015f5a0` | function | [INFERENCE] Game wide tag processor: the startup initializer calls 0x0015f590 and registers 0x0015f5a0; its vptr is 0x002234dc, where slot 0 is the destructor, slot 1 is null and slots 2/3 implement Process/CalcRect. The native complete/base aliases share one entry. |
| `_ZN16RichTagProcessorD2Ev` | `0015f5a0` | function | [INFERENCE] Game wide tag processor: the startup initializer calls 0x0015f590 and registers 0x0015f5a0; its vptr is 0x002234dc, where slot 0 is the destructor, slot 1 is null and slots 2/3 implement Process/CalcRect. The native complete/base aliases share one entry. |
| `_ZN2nw3lyt4PaneD2Ev` | `0016a998` | unmatched_function | [INFERENCE] Base-subobject destruction at the end of Window::~Window calls 0x0016a998, already bound to Pane D1. Pane is the direct nonvirtual base; the address is shared by D1 and D2. |
| `_ZN9NameTableC2Ev` | `0016e06c` | function | [INFERENCE] Base-object constructor alias emitted by ARMCC at the same entry as the bound complete-object constructor _ZN9NameTableC1Ev (0x0016e06c). |
| `_ZN2nw3lyt8MaterialC1Ev` | `0017fe04` | unmatched_function | [INFERENCE] NW4C Material::Material(): installs the Material vptr, constructs the seven Color8 elements through the EABI vector constructor, calls the bound Material::Init (0x0014e4cc) and clears the name; func_00181100 calls it from a placement new-expression after operator new. Body not credited. |
| `_ZN2nw3lyt8MaterialC2Ev` | `0017fe04` | unmatched_function | [INFERENCE] Base-object alias of the Material C1 entry 0x0017fe04 in the ARMCC object. |
| `_ZN17PlainTagProcessorC1Ev` | `001aff80` | function | [INFERENCE] Game wide tag processor: the startup initializer calls 0x001aff80 and registers 0x001aff90; its vptr is 0x002235f4, where slot 0 is the destructor, slot 1 is null and slots 2/3 implement Process/CalcRect. The native complete/base aliases share one entry. |
| `_ZN17PlainTagProcessorC2Ev` | `001aff80` | function | [INFERENCE] Game wide tag processor: the startup initializer calls 0x001aff80 and registers 0x001aff90; its vptr is 0x002235f4, where slot 0 is the destructor, slot 1 is null and slots 2/3 implement Process/CalcRect. The native complete/base aliases share one entry. |
| `_ZN17PlainTagProcessorD1Ev` | `001aff90` | function | [INFERENCE] Game wide tag processor: the startup initializer calls 0x001aff80 and registers 0x001aff90; its vptr is 0x002235f4, where slot 0 is the destructor, slot 1 is null and slots 2/3 implement Process/CalcRect. The native complete/base aliases share one entry. |
| `_ZN17PlainTagProcessorD2Ev` | `001aff90` | function | [INFERENCE] Game wide tag processor: the startup initializer calls 0x001aff80 and registers 0x001aff90; its vptr is 0x002235f4, where slot 0 is the destructor, slot 1 is null and slots 2/3 implement Process/CalcRect. The native complete/base aliases share one entry. |
| `_ZN15MenuOptionGroupD1Ev` | `001b6d58` | function | [INFERENCE] Static MenuOptionGroup destructor: getter 001b6bf4 registers the entry; complete/base destructor aliases in the ARMCC object. |
| `_ZN15MenuOptionGroupD2Ev` | `001b6d58` | function | [INFERENCE] Static MenuOptionGroup destructor: getter 001b6bf4 registers the entry; complete/base destructor aliases in the ARMCC object. |
| `_ZN20TitleBottomLogoGroupD1Ev` | `001b7f64` | function | [INFERENCE] Getter 0x001b7e00 (four four-byte entries) loads the owner, this cleanup entry and __dso_handle at the erased registration site. ARMCC emits complete/base aliases at the same address. |
| `_ZN20TitleBottomLogoGroupD2Ev` | `001b7f64` | function | [INFERENCE] Getter 0x001b7e00 (four four-byte entries) loads the owner, this cleanup entry and __dso_handle at the erased registration site. ARMCC emits complete/base aliases at the same address. |
| `_ZN19ExamResultIconSlotsD1Ev` | `001c1094` | function | [INFERENCE] Getter 0x001c0ec0 (three eight-byte entries) loads the owner, this cleanup entry and __dso_handle at the erased registration site. ARMCC emits complete/base aliases at the same address. |
| `_ZN19ExamResultIconSlotsD2Ev` | `001c1094` | function | [INFERENCE] Getter 0x001c0ec0 (three eight-byte entries) loads the owner, this cleanup entry and __dso_handle at the erased registration site. ARMCC emits complete/base aliases at the same address. |
| `_ZN17L044TrainingFrameD1Ev` | `001c15a4` | function | [INFERENCE] Static L044TrainingFrame destructor: getter 001c10f4 registers the entry; complete/base destructor aliases in the ARMCC object. |
| `_ZN17L044TrainingFrameD2Ev` | `001c15a4` | function | [INFERENCE] Static L044TrainingFrame destructor: getter 001c10f4 registers the entry; complete/base destructor aliases in the ARMCC object. |
| `_ZN18W17SmallCollectionD1Ev` | `001c1c18` | function | [INFERENCE] Getter 0x001c1a20 (nine four-byte entries) loads the owner, this cleanup entry and __dso_handle at the erased registration site. ARMCC emits complete/base aliases at the same address. |
| `_ZN18W17SmallCollectionD2Ev` | `001c1c18` | function | [INFERENCE] Getter 0x001c1a20 (nine four-byte entries) loads the owner, this cleanup entry and __dso_handle at the erased registration site. ARMCC emits complete/base aliases at the same address. |
| `_ZN20W18DisplayCollectionD1Ev` | `001c20fc` | function | [INFERENCE] Static W18DisplayCollection destructor: getter 001c1f84 registers the entry; complete/base destructor aliases in the ARMCC object. |
| `_ZN20W18DisplayCollectionD2Ev` | `001c20fc` | function | [INFERENCE] Static W18DisplayCollection destructor: getter 001c1f84 registers the entry; complete/base destructor aliases in the ARMCC object. |
| `_ZN18UserSelectTopSlotsD1Ev` | `001c3520` | function | [INFERENCE] Static UserSelectTopSlots destructor: getter 001c3124 (three four-byte entries, UserSelectScene+0x234) registers the entry; complete/base destructor aliases in the ARMCC object. |
| `_ZN18UserSelectTopSlotsD2Ev` | `001c3520` | function | [INFERENCE] Static UserSelectTopSlots destructor: getter 001c3124 (three four-byte entries, UserSelectScene+0x234) registers the entry; complete/base destructor aliases in the ARMCC object. |
| `_ZN21UserSelectBottomSlotsD1Ev` | `001c375c` | function | [INFERENCE] Static UserSelectBottomSlots destructor: getter 001c357c (five four-byte entries, UserSelectScene+0x238) registers the entry; complete/base destructor aliases in the ARMCC object. |
| `_ZN21UserSelectBottomSlotsD2Ev` | `001c375c` | function | [INFERENCE] Static UserSelectBottomSlots destructor: getter 001c357c (five four-byte entries, UserSelectScene+0x238) registers the entry; complete/base destructor aliases in the ARMCC object. |
| `_ZN17UserSetupTopSlotsD1Ev` | `001c39b0` | function | [INFERENCE] Static UserSetupTopSlots destructor: getter 001c37b8 (nineteen four-byte entries, UserSetupScene+0x210) registers the entry; complete/base destructor aliases in the ARMCC object. |
| `_ZN17UserSetupTopSlotsD2Ev` | `001c39b0` | function | [INFERENCE] Static UserSetupTopSlots destructor: getter 001c37b8 (nineteen four-byte entries, UserSetupScene+0x210) registers the entry; complete/base destructor aliases in the ARMCC object. |
| `_ZN20UserSetupBottomSlotsD1Ev` | `001c441c` | function | [INFERENCE] Static UserSetupBottomSlots destructor: getter 001c424c (eighteen four-byte entries, UserSetupScene+0x214) registers the entry; complete/base destructor aliases in the ARMCC object. |
| `_ZN20UserSetupBottomSlotsD2Ev` | `001c441c` | function | [INFERENCE] Static UserSetupBottomSlots destructor: getter 001c424c (eighteen four-byte entries, UserSetupScene+0x214) registers the entry; complete/base destructor aliases in the ARMCC object. |
| `_ZN2nw3gfx23LookAtTargetViewUpdaterD2Ev` | `001c6afc` | function | [INFERENCE] D2 and D1 share the same section and entry in ARMCC's native destructor object. Independently the public native vtable's slot zero binds D1, and the full code-plus-literal fingerprint is unique at 0x001c6afc. The null deleting slot is not an address binding. |
| `_ZN2nw3lyt6WindowD2Ev` | `001cf104` | function | [INFERENCE] The ARMCC game object emits complete/base Window destructor aliases for one section at the bound Window D1 entry 0x001cf104; it cleans the frame array, material and texture coordinates before calling Pane D2. |
| `_ZTV16RichTagProcessor` | `002234d4` | rodata | [INFERENCE] Game wide tag processor: the startup initializer calls 0x0015f590 and registers 0x0015f5a0; its vptr is 0x002234dc, where slot 0 is the destructor, slot 1 is null and slots 2/3 implement Process/CalcRect. The vtable symbol names the eight-byte ABI header before that address point. |
| `_ZTV17PlainTagProcessor` | `002235ec` | rodata | [INFERENCE] Game wide tag processor: the startup initializer calls 0x001aff80 and registers 0x001aff90; its vptr is 0x002235f4, where slot 0 is the destructor, slot 1 is null and slots 2/3 implement Process/CalcRect. The vtable symbol names the eight-byte ABI header before that address point. |
| `_ZN2nw3gfx17CameraViewUpdater20VIEW_TARGET_POSITIONE` | `004b97ec` | bss | [INFERENCE] Upstream gfx_CameraViewUpdater.cpp static member (0,0,-1): the static initializer 0x00215904 of that translation unit stores the root type record 0x002437c4, then (0,0,-1) here, (0,1,0) at 0x004b97f8 and (0,0,0) at 0x004b9804; LookAtTargetViewUpdater::Create (0x001245d0) copies it into the new resource's target position. |
| `_ZN2nw3gfx17CameraViewUpdater18VIEW_UPWARD_VECTORE` | `004b97f8` | bss | [INFERENCE] Upstream gfx_CameraViewUpdater.cpp static member (0,1,0), second 12-byte vector stored by the static initializer 0x00215904; LookAtTargetViewUpdater::Create (0x001245d0) copies it into the new resource's upward vector. |
| `_ZN2nw3gfx17CameraViewUpdater16VIEW_VIEW_ROTATEE` | `004b9804` | bss | [INFERENCE] Upstream gfx_CameraViewUpdater.cpp static member (0,0,0), third 12-byte vector stored by the static initializer 0x00215904 in upstream declaration order. |

Retired: `_ZN12MaterialInitC1Ev` and `_ZN12MaterialInitC2Ev` (both 0017fe04; unused trial spellings, no kind).

## Reopened R1 callers and compiler qualifications

Every `include/` change reopens all **63** previously credited removed-helper callers (28,616 B). Each row is
**QUALIFIED [INFERENCE]**: the discarded callee symbol and source identity are witnessed by our separate compiled
object and exact caller comparison, not a symbol read back from the linked image. In the candidate build receipt
every row equals the seq 35 receipt (c041 prepare) in caller, rewrite rule, offset, target, word, removed symbol
and size; paths are those of the composed ledger. No new removed-helper caller. Columns: caller, source, and the
exact removed helper(s) with byte offsets in the caller.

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
| `func_001b0978` | `src/game/scenes/scene_04_init.cpp` | `initialize_handle_panel` (inline_nop: +0x15c); `initialize_category_panel` (inline_nop: +0x180) |
| `func_001b48c8` | `src/checkpoint10/func_001b48c8.c` | `register_sound_resource_cache_cleanup` (inline_nop: +0x34) |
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

The unchanged `func_0015f890` explicitly installs the `ItemPage` dispatch table at `00223508`; `func_00172f50`
consumes the destructor slot. This is qualified project-side table reconstruction, not proof of the historical
C++ type or a new native vtable alias. Existing removed or folded helper meanings remain inferred.

Extension inventory (including old functions; successful natural codegen is not source provenance):

- New `001f5944`: explicit `__schedule_barrier()`. `0019ec88`: the APT extensions listed under
  `apt_close_session_internal.h`. `0013e2b8` (AC IPC unit): `__schedule_barrier`, `__forceinline`
  TLS/header/transport helpers, an `__inline` descriptor helper, `ctrGetThreadLocalStorage`'s named CP15 register
  (`cp15:0:c13:c0:3`) and the shared `__svc(0x32)` declaration; the barrier is a compiler scheduling boundary, not
  a hardware fence. No `__softfp`, `__declspec(noinline)`, `__weak`, register pinning, asm or trial compiler
  profile in any r2 candidate unit (the r1 binder uses left with the binders).
- Directly changed `0016c07c` and `0016fcdc`: `static __forceinline` (activation/position/show helpers);
  `001c134c`, `00167f7c`, `00168118`: `static __inline` (bar updates/logo dispatch and loops); `0011516c`:
  current-PC intrinsic, moved forced inline close plus SVC. Reopened `001c0e7c`/`001c1cfc` retain their
  `static __inline` query/reset; `00173dac` retains `static __forceinline`. r2-revised `001bb8e4` and `001c0d54`
  (scene destructors) retain their existing `static __forceinline` exit helper. The helpers in the C++ slot
  destructors are ordinary inline templates, not ARMCC `__forceinline`.
- Reopened unchanged `001b8908`, `001bdc7c`, `001c09e8`, `001e52a8` and `001b8424`: direct `__forceinline`.
  `00214d18`: `__schedule_barrier()`. Every such row is QUALIFIED. Existing `command_state.h` forced operator-new
  and `matrix.h` forced `matrix34Identity` clients are not new extension uses.
- `001b7f50` and `001c1080`: retained residual-count loops contain no observable mutation; count recovery and
  exact empty-loop semantics remain **[INFERENCE]**. `0016fcdc` takes the first-member array decayed to a
  pointer; a struct-owner argument and extracted array local changed bytes at +0x0c. `001b6c90` uses
  null-preserving initial-member conversions: a conditional address-of member formulation changes +0x68. Neither
  control is credited.
- Header-level code shapes (r2): the inline bodies under **Revisions** a-F04 / b-F08 and the by-value cube-face
  helper in `001c8244`. The native processor override ordering and plain C/C++ helper outlines are code-shaping,
  not extra ARMCC extensions.

## Model uses, retained defects, and ABI adjudication

**v20 and literal v1.** No new R1 caller or anonymous literal rebinding, and no linker rewrite row on a new
function. All 330 functions with linker rewrites in the candidate build have rows identical (offset, rule,
target, word, removed symbol) to the c042-r3 composed build `pk-c042-snd-native-family-r3` (seq 36 + c042-r3); the 63 R1 rows
also equal seq 35. There are **four** additional checked U1 deleting-destructor eliminations: Window D0 (212 B;
D1 001cf104 and ABI header 00224260), RichTagProcessor/PlainTagProcessor D0 (4 B each; D1 0015f5a0/001aff90,
headers 002234d4/002235ec) and LookAtTargetViewUpdater D0 (52 B; D1 001c6afc, header 00223f34). Each original
deleting slot is null; none is credited. The U1 totals are 22 (seq 35, unchanged by seq 36 and c042-r3) and 26
(candidate). Candidate receipt: 51 removed-helper records across 44 units, 1 anonymous literal rebinding. No new
explicit game dispatch-table installer.

**Original bugs retained; input preconditions are not playtest claims.**

- `001245d0`: unchecked resource allocation in AllocateAndFill, and if only the wrapper allocation fails the
  separately allocated resource is not released. Both are allocator-failure paths, not assertions of a failure on
  a shipped run.
- `001af644`: an active four-part field can finish with the two width digits zero (encoded values 1,1), then
  divides by that width. A floating-point zero division, not a guaranteed exception.
- `001c1d4c`: the badge descriptor allocation result is not checked before the factory reads it.
- `0016c020`, `0016fcdc`: a successfully allocated slot may retain a null object if creation fails. Position
  writes guard the slot pointer but not the loaded object. `001c144c`: failure of `0016eea4` is forwarded to
  `00180358`, whose alignment setters dereference the display. No claimed bug solely because the calendar array,
  warmed descriptor, or caller-supplied bar count lacks a redundant local check.
- **Withdrawn (b-F06):** 001c2020, 001b7e9c, 001b6c90, 001c1d4c (label clause), 001c0fb8 and 0014aa94. A failed
  display creation never reaches 0x0017a968 with a null display: for a named entry the factory 0x0017a818 faults
  in its own name binding (0x00196e44) before returning, and without one 0x0017a968 returns before using the
  display (0x0017a988..0x0017a990). 0014aa94's only caller has already dereferenced the same material. Cube
  cleanup is called as the cube dispatch arm; six valid face references are a resource precondition, not a
  claimed bug. The same label-setup wording remains in sources outside this checkpoint (`func_00174210`,
  `src/game/scenes/user_select_create_slot_assets.cpp`, `list_apply_name_table.c`, `list_item_show_text.c`); they
  are neither revised nor reopened by this checkpoint and are left for their own review.

**Argcheck.** The composed ledger exits 2 with a review list: c042-r3's composed run on seq 36 (packager,
`scratch/pk/c042r3/argcheck.json` in checkout `c042r2`) **58 flagged functions / 100 issues / 590 notes**, candidate
**59 / 102 / 593** (166 rewrite sites, 882 unchecked functions). Ignoring declaration paths and lines, the only
added issue records are the header and definition of `0019ec88` for the **same call, 0011539c** (both r1
reviewers adjudicated it a false positive): `0011539c` lies in `func_00115354`, declared and accepted as void;
after the call every r0 use is a predicated reload of the saved response state (`ldrbne`/`ldrne r0,[sp,#4..]`)
before each store, so no path consumes a scalar result. Retain `void(void)`. Three added notes: `0013e2b8` r0/r2
(predicated `movne` at 0x00136170/0x00136174; the call passes the same configuration in r0/r1 and mask 0x40 in
r2), `0015e998` r3 (set cross-block at 0x001eba48) and `001c1578` r0 (RecordScene::onEnter forwards the getter
result 001c10f4 in r0; the body does not read it). The archive query `001971a0` record is unchanged from the
parent (its s0 use belongs to the inherited callers). C++ unparsed declarations are not an independent ABI proof.

## Inherited models (disclosed, not introduced here)

- `game/screen_actions.h` `ScreenActionOwner`: a partial view of `UserSetupScene` used only by the accepted
  action list 0016c0f8. Its +0x210 word now has the owner type; its byte at +0xee is the low byte of
  `UserSetupScene::profile.code` (0x7141 at onInit, bit 0 set), so replacing the view needs that field's meaning
  settled first. Not changed further.
- `UserSelectScene` declares `slots19`/`slots18` at +0x210/+0x214 (`AssetSlot **`); no accepted unit reads them
  and this checkpoint does not assign them a meaning.
- `screen.h` `NameTable` dual definition (C++ layout vs C struct with an opaque vtable word), used by the new
  `NameTable` C2 0016e06c consistently with its existing users (a-F13).
- `sound_track.h` `X03PendingCommand { unsigned words[128]; }` types the 512-byte AC configuration in the new
  `0013e2b8` as in the two accepted AC units (a-F13 / b-F15).
- `func_0014b438` (`src/nw4c/lyt/lyt_func_0014b438.c`) keeps its seq 35 explicit `void *` model of the
  `Color8` C1 entry; replacing it needs the Color8 constructor modelled in its emitting unit (see dropped
  `0017fe04`).
- The `TextWriterState`/`TextBounds` shadow used by the R1 callers 00134190/00216518 and 0013420c (b-F05).

## Targets not packaged

- r2 drops: `001814e8` / `00181520` (string pointers typed `__softfp float`; pointer form mismatches),
  `00216594` (would bind 0016471c natively beside the R1 caller's shadow), `0014b54c` (out-of-line TevStage C1;
  only its sole referencing unit can emit it with the pinned inline constructor), `0017fe04` (Material C1; its
  `Color8` vector callback would be a second definition at 0x0014b438). 536 B in total.
- `001016c4`: ordinary strong declarations (all three frozen profiles) produce 32/32 bytes but mismatched
  instructions. The positive game control requires **`__weak`**, which is not approved. Drop.
- `00216ba8`: the natural two-coordinate SetCursor fails with its names overlay under game (216/204), middleware
  (208/204) and sdk (216/204). A frozen middleware control matches only with the unjustified Z self-write, and
  close-nm3's other match uses trial 4.1 b1049 O3-time. Neither is admissible.
- `0011ffe0`: trial 4.1 b1049 O3-time only. `0012f5a0` and `0012f608`: trial 5.04 b82 O2-time only. No trial
  profile or new profile binding added.

## Gates (composed seq 36 + c042-r3 + c045-r2)

First packaged on c040-r3 (`524597c38`) + c042-r2 `36258c866` (build `pk-c045-astra-wave-r2-try1`), then on
c040-r4 + c042-r2 `4c49ded8f` (build `pk-c045-astra-wave-r2-try2`); both passed every gate below with the same
totals. After seq 36 finalized and c042-r2 was replaced by c042-r3, the commit was rebased onto `d5ee8b23b` and
every gate was re-run on that tree:

- Frozen-profile source comparison (`tools/match.py`, v20, literal v1, R1 helper units as `--extra-source`):
  **392 units / 417 credited functions MATCH**, covering all 25 candidate units (all 29 new functions and the
  12 moved ones), every unit revised in place by c045 r1/r2 or by c042-r3, every unit seq 36 moved, and every
  R1 caller; `scene_12_init.cpp` is matched with `training_initialize_grouped_reset.cpp` and
  `removed_initializers.c`. The helper-only footer stand-in `tu441_removed_helpers.c` has no credited function
  and is witnessed by its R1 caller 001a2814.
- `tools/interfaces.py check --allow-unchecked-cpp`: **3,147 units, 2,043 checked, 1,104 unchecked for C++
  declarations; 0 disagreements, 0 policy findings**. C++ class-definition ODR checking is active;
  `--allow-unchecked-cpp` does not establish C++ parameter ABI by parsing.
- `tools/argcheck.py` (flock'd): as above.
- `tools/readability_report.py --check`: PASS (names overlay accepted).
- One serialized fresh candidate build, `pk-c045-astra-wave-r2-try3`: **PASS, 3,232 / 4,545 functions;
  441,980 / 1,120,082 B**; credited extents exact, `code.bin` and recompressed ExeFS `.code` identical. This
  build compiles every unit of the composed ledger, so every header dependent below re-MATCHes in it. These are
  projections (+29 / +3,372 B over the c042-r3 composition), not finalized credit.
- `git diff --check` clean; no ROM bytes, keys, disassembly or compilers committed.

## Header-dependent units

There are 34 changed, new or removed headers (including the retired `text_formatter.h`; `lyt_Types.h` and
`ut_Color.h` are back to their seq 35 text and are not counted). The 1,361 unique transitive includers come from
the candidate build's per-unit header hashes; counts by header overlap. The two former users of the retired
header were revised to include the unified contract.

| Header | Candidate includers |
|---|---:|
| `include/game/apt_close_session_internal.h` | 2 |
| `include/game/category_progress.h` | 46 |
| `include/game/controller.h` | 12 |
| `include/game/controller_transitions.h` | 33 |
| `include/game/display_groups.h` | 33 |
| `include/game/drawing_screen.h` | 51 |
| `include/game/graphics_resource_abi.h` | 9 |
| `include/game/material.h` | 28 |
| `include/game/menu_controller.h` | 14 |
| `include/game/object_pool.h` | 19 |
| `include/game/playback_screen.h` | 55 |
| `include/game/render_object_slots.h` | 1 |
| `include/game/render_resource.h` | 10 |
| `include/game/resource_dispatch.h` | 19 |
| `include/game/resource_runtime.h` | 389 |
| `include/game/runtime_type_initializers.h` | 58 |
| `include/game/scene_classes.h` | 314 |
| `include/game/scene_enter_decls.h` | 10 |
| `include/game/screen.h` | 874 |
| `include/game/screen_actions.h` | 1 |
| `include/game/selection_cleanup.h` | 7 |
| `include/game/selection_collections.h` | 414 |
| `include/game/sound_track.h` | 113 |
| `include/game/static_objects.h` | 4 |
| `include/game/text_flow.h` | 6 |
| `include/game/text_formatter.h` | 0 |
| `include/game/texture_coordinates.h` | 1 |
| `include/game/widget_slots.h` | 49 |
| `include/nn/math.h` | 802 |
| `include/nw/font/font_TagProcessorBase.h` | 389 |
| `include/nw/gfx/gfx_LookAtTargetViewUpdater.h` | 2 |
| `include/nw/gfx/res/gfx_ResTexture.h` | 56 |
| `include/nw/lyt/lyt_Material.h` | 390 |
| `include/nw/lyt/lyt_Window.h` | 11 |

<details><summary>Exact includer paths</summary>

- `src/checkpoint10/` — `archive_access.cpp`, `func_0010e230.cpp`, `func_00116c1c.c`, `func_001306c8.c`, `func_0013888c.cpp`, `func_00140490.cpp`, `func_0014d308.cpp`, `func_0014d664.cpp`, `func_0014d7a0.cpp`, `func_0015e3f4.cpp`, `func_0015e534_vtb0.cpp`, `func_0015e57c_vtb0.cpp`, `func_0015e8c4.cpp`, `func_00167c34.cpp`, `func_00168cec.cpp`, `func_00168dd0.c`, `func_0016a888.cpp`, `func_0016cb6c.cpp`, `func_0016e1d0.cpp`, `func_0017e640.cpp`, `func_0017f504.cpp`, `func_0018075c.cpp`, `func_00184148.cpp`, `func_00191c94.cpp`, `func_001b0600_final.c`, `func_001b48c8.c`, `func_001b4ec8.cpp`, `func_001c2e98.c`, `func_001c5ea0_inherit.cpp`, `func_001c7380.cpp`, `func_001c7828.cpp`, `func_001c7a24.cpp`, `func_001c7d00.cpp`, `func_001c7e1c.cpp`, `func_001c7e90.cpp`, `func_001c7f20.cpp`, `func_001c80cc.cpp`, `func_001c8c3c_helper.cpp`, `func_001c8d14.cpp`, `func_001c8db0.cpp`, `func_001c9944_resources.cpp`, `func_001d0380.cpp`, `func_001d31cc.cpp`, `func_001d5f1c.cpp`, `func_001f3e50.cpp`, `func_0020e344.cpp`, `func_0020e390.cpp`, `texture_canonical.cpp`
- `src/checkpoint10/collect-r2/` — `func_00130fa0_public_range.cpp`, `func_0017a518.cpp`, `func_001c6a68.cpp`, `func_001c7ab4.cpp`, `func_001c8244.cpp`, `func_001cb10c_destructor.cpp`, `func_001cff58.cpp`, `func_001d2268_history_ref.cpp`, `func_001d2368.cpp`, `func_001d273c.cpp`, `func_001d860c.cpp`, `func_001eac48.cpp`, `func_001f165c_native_offset_chain.cpp`, `func_001f58bc.cpp`, `func_001f596c.cpp`, `func_002052f0.cpp`, `func_00205308.cpp`, `func_002069d4.cpp`, `func_00206a4c.cpp`, `func_0020e358.cpp`, `func_0020e370.cpp`, `func_0021086c.cpp`, `func_00210880.cpp`, `func_00210898.cpp`, `func_002108e8.cpp`, `func_00212500.cpp`, `func_0021252c.cpp`, `func_00212580.cpp`, `func_002126c8.cpp`, `func_002126dc.cpp`, `func_00212a8c.cpp`, `func_00212aa4.cpp`, `func_00212abc.cpp`, `func_00212ad0.cpp`, `func_00212b48.cpp`, `func_00213624.cpp`, `func_0021431c.cpp`, `func_00214334.cpp`, `func_0021434c.cpp`, `func_00214360.cpp`, `func_00214378.cpp`, `func_00214390.cpp`, `func_002143bc.cpp`, `func_002143d4.cpp`, `func_00214424.cpp`, `func_002145dc.cpp`, `func_00214fa0.cpp`, `func_00214fb8.cpp`, `func_00214fd0.cpp`, `func_002158c0.cpp`, `func_002158ec.cpp`, `func_00215904.cpp`, `func_00215960.cpp`, `func_00215978.cpp`, `func_002159c8.cpp`, `func_002159dc.cpp`, `func_002159f4.cpp`, `func_00215a0c.cpp`, `func_00215a24.cpp`, `func_00215a4c.cpp`, `func_00215a64.cpp`, `func_00215a7c.cpp`, `func_00215a94.cpp`, `func_00215aac.cpp`, `func_00215ac4.cpp`, `light_position.cpp`
- `src/checkpoint10/native/` — `layout_root_commands.cpp`, `pane_uniform_commands.cpp`
- `src/checkpoint11/` — `func_00164b34.cpp`, `func_001c7fa0.cpp`, `fx_delay-r3.cpp`, `layout_find_child-r12.cpp`, `pair_collection.cpp`, `primitive_set_cleanup-r9.cpp`, `shape_setup-r6.cpp`, `stream_header_reader-r9.cpp`, `text_flow_x-r6.cpp`, `text_flow_y-r5.cpp`, `texture_image_command-r9.cpp`
- `src/checkpoint11/intake-r7/nf170/` — `func_0014025c.c`
- `src/checkpoint11/intake-r7/nf176/` — `func_0014f114.cpp`
- `src/checkpoint11/intake-r7/nf207/` — `func_001c5140.cpp`
- `src/checkpoint11/intake-r7/np019/` — `func_00175848.cpp`
- `src/checkpoint11/intake-r7/np029/` — `channel_extent.cpp`
- `src/checkpoint11/intake-r7/np033/` — `func_001f169c.cpp`
- `src/checkpoint12/intake-r22/final_func_00153ebc/` — `func_00153ebc.cpp`
- `src/checkpoint12/intake-r22/final_func_0019c920/` — `func_0019c920.c`
- `src/checkpoint12/intake-r29/final_existing_pool_release/` — `pool_release.cpp`
- `src/checkpoint12/intake-r29/final_func_0016f08c/` — `func_0016f08c.cpp`
- `src/checkpoint12/intake-r34/attribute_initializer/` — `func_00214ef4.cpp`
- `src/checkpoint13/` — `transform_callbacks.cpp`
- `src/checkpoint14/` — `byte_parameters.cpp`, `channel_drop.cpp`, `menu_modes.cpp`
- `src/checkpoint15/` — `func_00174210.cpp`, `func_0017df84.cpp`, `func_001c8994.cpp`, `func_001cdcfc.cpp`, `func_001d603c.cpp`, `func_001f586c.cpp`
- `src/checkpoint15/recon-small/` — `category_variadic.c`
- `src/checkpoint16/` — `activate_context.cpp`
- `src/engine/archive/` — `archive_font_img_init_request.c`, `archive_font_img_request_entry.c`, `archive_font_load_primary.c`, `archive_font_load_secondary.c`, `archive_jiten_poll_primary.c`, `archive_jiten_poll_secondary.c`, `archive_jiten_release_primary.c`, `archive_jiten_release_secondary.c`, `archive_jiten_request_primary.c`, `archive_jiten_request_secondary.c`, `archive_load_ecd_dictionary_image.c`, `archive_load_ecd_font_image.c`, `archive_load_texture_entry.c`, `archive_queue_get_pending_count.c`, `archive_release_descriptor_table.c`, `archive_request_descriptor_table.c`, `archive_siken_commit_request.c`, `archive_siken_poll_deferred.c`, `archive_siken_release_deferred.c`, `archive_siken_release_entry.c`, `archive_siken_request_entry.c`, `archive_toc_boot_step.c`, `ecd_copy_worker_start.cpp`
- `src/engine/audio/` — `audio_manager_fade_channel.c`, `audio_manager_get_channel_resource.c`, `audio_manager_is_channel_active.cpp`, `audio_manager_release_tags.c`, `audio_manager_start_loader_thread.cpp`, `audio_manager_start_slot.c`
- `src/engine/graphics/` — `display_layer_clear_all.c`, `framebuffer_mark_changed.c`, `render_object_slots_destroy_all.cpp`, `render_resource_group_init.c`, `renderer_pool_allocate.c`, `renderer_pool_init.c`, `renderer_pool_release.c`, `renderer_shutdown_state_cleanup.cpp`, `texture_registry_allocate.c`, `texture_registry_delete.c`, `texture_registry_get_format.c`, `texture_registry_get_height.c`, `texture_registry_get_info.c`, `texture_registry_get_preferred_id.c`, `texture_registry_get_width.c`, `texture_registry_init.c`, `texture_registry_release.c`
- `src/engine/layout/` — `animation_bank_is_enabled.c`, `animation_bank_set_enabled.c`, `animation_get_frame_rate.c`, `animation_get_interval.c`, `animation_mode_record_get.c`, `animation_object_advance.c`, `animation_owner_get_child_state.c`, `animation_owner_get_flag.c`, `animation_owner_get_progress.c`, `animation_owner_is_active.c`, `animation_owner_is_enabled.c`, `animation_owner_set_bounds.c`, `animation_owner_set_child_position.c`, `animation_owner_set_child_text.c`, `animation_owner_set_enabled.c`, `animation_owner_set_position.c`, `animation_owner_set_slot_param.c`, `animation_owner_set_value.c`, `animation_owner_set_xy.c`, `animation_owner_update_element.c`, `animation_resource_get_count.c`, `animation_set_flag_a.c`, `animation_set_flag_b.c`, `animation_set_flag_c.c`, `animation_set_frame_rate.c`, `array_owner_ctor.cpp`, `character_panel_set_slot_char.c`, `character_panel_set_slot_text.c`, `display_alignment_get_bounds.c`, `display_alignment_set_param_a.c`, `display_alignment_set_param_b.c`, `display_apply_name_table.c`, `display_attach_to_screen_layer.c`, `display_bind_texture_slot.c`, `display_collection_set_active.c`, `display_configure_textured_quad.c`, `display_create_colored_quad.c`, `display_create_textured_quad.c`, `display_data_get_size.c`, `display_data_set_bottom_color.c`, `display_data_set_part_alpha.c`, `display_data_set_part_color.c`, `display_data_set_part_position.c`, `display_data_set_part_size.c`, `display_data_set_primary_scale.c`, `display_data_set_top_color.c`, `display_get_child_object.c`, `display_get_object_type.c`, `display_handle_set_active.c`, `display_is_animation_playing.c`, `display_layer_clear_group.c`, `display_layer_dequeue.c`, `display_layer_get_object.c`, `display_layer_get_slot.c`, `display_layer_pool_clear_handles.c`, `display_layer_pool_init.c`, `display_layer_release_slot.c`, `display_layer_set_depth.c`, `display_pane_link_get_font_size.cpp`, `display_pane_link_set_active.cpp`, `display_pane_link_set_position.cpp`, `display_pane_link_set_scale.cpp`, `display_queue_counter_disable.c`, `display_queue_counter_enable.c`, `display_queue_counter_init.c`, `display_queue_counter_is_ready.c`, `display_queue_counter_set.c`, `display_queue_counter_set_mode.c`, `display_queue_dequeue.c`, `display_queue_enqueue.c`, `display_queue_insert_sorted.c`, `display_queue_unlink.c`, `display_reset_animation_slot.c`, `display_set_animation_duration.c`, `display_set_animation_frame.c`, `display_set_animation_speed.c`, `display_set_binding_color.c`, `display_set_corner_color.cpp`, `display_set_link_active.c`, `display_set_link_scale.c`, `display_set_origin_2d.c`, `display_set_pane_alpha.c`, `display_set_pane_alpha_wrapper.c`, `display_set_pane_color_slot.c`, `display_set_pane_text_and_base_position_v.cpp`, `display_set_pane_visible.c`, `display_set_position.c`, `display_set_position_3d.c`, `display_set_rotation.c`, `display_set_scale_2d.c`, `display_set_set_active.c`, `display_set_set_position.c`, `display_set_set_position_wrapper.c`, `display_set_set_scale.c`, `display_set_set_text_wrapper.c`, `display_set_set_x.c`, `display_set_set_y.c`, `display_set_size.c`, `display_set_size_mixed.c`, `display_set_tev_stages.cpp`, `display_set_tex_coords.c`, `display_set_text_alignment.c`, `display_set_text_alignment_horizontal.c`, `display_set_text_alignment_vertical.c`, `display_set_text_spacing.cpp`, `display_surface_set_rotation.cpp`, `display_unbind_texture_slot.c`, `display_update_flag_slot_ex.c`, `display_update_slot_flag.c`, `display_vertex_pane_set_count.c`, `item_controller_set_record_visibility.c`, `layout_command_state_00172450.c`, `layout_command_state_001725e8.c`, `layout_command_state_0017280c.c`, `layout_command_state_00172988.c`, `layout_command_state_001748b8.c`, `layout_command_state_00174ef8.c`, `layout_command_state_00174f04.c`, `layout_command_state_00175108.c`, `layout_command_state_00175114.c`, `layout_func_0014d254.cpp`, `layout_func_001c228c.c`, `layout_resource_runtime_001ad288.c`, `list_controller_destroy.cpp`, `list_controller_release.cpp`, `message_layout_clear.c`, `message_layout_get_width.c`, `message_layout_select_index.c`, `message_layout_set_char.c`, `message_layout_set_enabled.c`, `message_layout_set_entry2_animation_pos.cpp`, `message_layout_set_packed_record.c`, `message_layout_set_pair_text.c`, `message_layout_set_position.c`, `message_layout_set_range.c`, `message_layout_set_resource_text.c`, `message_layout_set_slot_enabled.c`, `message_layout_set_visible.c`, `motion_screen_configure_widget.c`, `motion_screen_set_range.c`, `motion_screen_start_widget.c`, `motion_screen_update_widgets.c`, `panel_layer_apply_transform.c`, `quad_slot_owner_destroy.c`, `resource_control_a_set_value.c`, `resource_control_b_init.c`, `resource_control_b_is_ready.c`, `resource_control_b_set_value.c`, `resource_control_c_init.c`, `resource_control_c_is_ready.c`, `resource_control_c_set_value.c`, `resource_descriptor_constructors.cpp`, `resource_event_pool_allocate.c`, `resource_event_pool_destroy.c`, `resource_event_pool_reset_links.c`, `resource_event_release.c`, `screen_create_masked_slots.c`, `screen_set_four_slots_active.c`, `screen_slot_enable_and_label.cpp`, `selection_set_two_cells_active.c`, `text_formatter_format_rich.c`, `text_resource_get_entry.c`, `text_resource_get_entry_alt.c`, `text_widget_set_formatted_text.cpp`, `visual_owner_align_items.c`, `w11_handle_a_ctor.cpp`, `w11_handle_b_ctor.cpp`, `w6_list_controller_enable_preserve_selected_and_reset_items.c`, `w6_list_controller_is_list_moving.c`, `w6_list_controller_take_selected.cpp`, `widget_controller_set_slot_active_wrapper.c`, `widget_controller_set_slot_enabled.c`, `widget_controller_toggle_slot.c`, `widget_slot_apply_layout.c`, `widget_slot_set_active.c`, `widget_slot_set_position.c`
- `src/engine/layout/helpers/` — `message_layout_set_ready.c`
- `src/engine/scene/helpers/` — `init_user_geometry.c`, `release_choice_transient.c`, `release_deferred_lists.c`
- `src/engine/scene/` — `scene_00_enter.cpp`, `scene_00_exit.cpp`, `scene_01_enter.cpp`, `scene_01_exit.cpp`, `scene_02_enter.cpp`, `scene_02_exit.cpp`, `scene_03_enter.cpp`, `scene_03_exit.cpp`, `scene_04_enter.cpp`, `scene_04_exit.cpp`, `scene_05_enter.cpp`, `scene_05_exit.cpp`, `scene_06_enter.cpp`, `scene_06_exit.cpp`, `scene_07_enter.cpp`, `scene_07_exit.cpp`, `scene_08_enter.cpp`, `scene_08_exit.cpp`, `scene_09_enter.cpp`, `scene_09_exit.cpp`, `scene_10_enter.cpp`, `scene_10_exit.cpp`, `scene_11_enter.cpp`, `scene_11_exit.cpp`, `scene_12_enter.cpp`, `scene_12_exit.cpp`, `scene_13_enter.cpp`, `scene_13_exit.cpp`, `scene_14_enter.cpp`, `scene_14_exit.cpp`, `scene_15_enter.cpp`, `scene_15_exit.cpp`, `scene_16_enter.cpp`, `scene_16_exit.cpp`, `scene_17_enter.cpp`, `scene_17_exit.cpp`, `scene_18_enter.cpp`, `scene_18_exit.cpp`, `scene_19_enter.cpp`, `scene_19_exit.cpp`, `scene_20_enter.cpp`, `scene_20_exit.cpp`, `scene_animation_get_bound_state.c`, `scene_base_ctor.cpp`, `scene_base_dtor.cpp`, `scene_base_on_finish.cpp`, `scene_clear_display_layers.c`, `scene_component_001b41b8_release.c`, `scene_component_001b64b0_release.c`, `scene_flush_pending_display_update.cpp`, `scene_func_001eaed8.c`, `scene_is_homenix_active.c`, `scene_release_components.c`, `scene_reset_display_layers.c`, `scene_select.c`, `scene_set_callback.c`, `scene_set_enabled.c`, `scene_set_homenix_suspended.c`, `scene_set_screen_selection.c`, `scene_singletons.cpp`, `scene_update_homenix_sign.c`, `scroll_bar_set_offset.c`, `transition_controller_set_paused.c`, `transition_controller_start.c`, `transition_curtain_reset.c`, `transition_scene_activate.c`, `transition_scene_activate_wrapper.c`
- `src/engine/system/` — `engine_startup_init.c`, `engine_suspend_step.c`, `resource_options_release.c`, `sys_func_0011774c.c`, `sys_func_001932d8.c`, `sys_func_0019f518.c`, `sys_safe_memcpy.c`, `system_get_date_time.cpp`
- `src/game/ability/` — `ability_detour_position_icons.c`, `ability_icons_load.c`, `ability_icons_prepare.c`, `ability_icons_set_anim.c`, `ability_intro_set_mode.c`, `descriptors_diagnostic_icons.cpp`, `w18_display_collection_release_resources.cpp`
- `src/game/common/` — `animation_state_reset.c`, `app_selection_get_attempts.c`, `app_selection_get_category.c`, `app_selection_get_mode.c`, `app_selection_get_previous.c`, `app_selection_get_screen.c`, `app_selection_get_selection.c`, `app_selection_get_successes.c`, `app_selection_set_attempts.c`, `app_selection_set_category.c`, `app_selection_set_mode.c`, `app_selection_set_previous.c`, `app_selection_set_selection.c`, `app_selection_set_successes.c`, `bottom_bg_set_slot_thunk.c`, `button_list_widget_tick.c`, `category_config_add_rect.c`, `category_config_count_matching.c`, `category_config_finalize.c`, `category_config_find_kind.c`, `category_config_find_member.c`, `category_config_find_mode.c`, `category_config_get_group_count.c`, `category_config_get_item_count.c`, `category_config_get_item_kind.c`, `category_config_get_pattern_sel.c`, `category_config_get_value.c`, `character_panel_apply_slot_name_table.cpp`, `character_panel_get_char.c`, `character_panel_get_entry.c`, `character_panel_position_slot.cpp`, `character_panel_refresh_slots.c`, `character_panel_set_char.c`, `character_panel_set_indicator.cpp`, `character_panel_set_slot7.c`, `character_panel_set_slot_active.c`, `character_panel_set_slots_active.cpp`, `choice_grid_activate_entry_objects.cpp`, `choice_pane_widget_tick.c`, `common_is_kind_one.c`, `descriptors_bottom_bg.cpp`, `descriptors_buttons.cpp`, `descriptors_headers.cpp`, `descriptors_layouts.cpp`, `descriptors_mascot.cpp`, `descriptors_numeric_digits.cpp`, `descriptors_objects.cpp`, `descriptors_scroll_cursors.cpp`, `descriptors_top_bg.cpp`, `descriptors_windows.cpp`, `icon_collection_destructors.cpp`, `input_owner_set_group_enabled.c`, `item_controller_set_component_flag.cpp`, `item_page_set_populate.c`, `list_apply_name_table.c`, `list_controller_get_group_size.c`, `list_controller_get_item_value.c`, `list_controller_refresh.c`, `list_controller_select.cpp`, `list_controller_select_thunk.c`, `list_item_show_text.c`, `list_item_show_text_thunk.c`, `list_set_visible.cpp`, `menu_control_set_flag.c`, `menu_row_accessors.c`, `name_table_populate_names.cpp`, `optional_panel_collection.cpp`, `panel_answer_id_setter.c`, `question_bank_init_categories.c`, `question_bank_set_category_pattern_members.c`, `question_pageset_configure.c`, `question_session_dispatch_builder.c`, `scalar_collection_create_objects.cpp`, `scalar_collection_deactivate_entry.cpp`, `scalar_collection_get_instance.cpp`, `scroll_widget_drag_update.c`, `scroll_widget_next_update.c`, `scroll_widget_prev_update.c`, `selection_collections_destroy.cpp`, `selection_screen_mode_switch.c`, `selection_set2_dtor.cpp`, `timed_display_controller_dtor.cpp`, `top_bg_panel_dtor.c`, `top_bg_panel_set_all_slots_enabled.cpp`, `top_bg_panel_set_slot_enabled.cpp`, `top_bg_set_pair.c`, `top_bg_set_slot.c`, `top_bg_show_thunk.c`, `ui_item_input_update.c`, `ui_transform_apply_list_item.c`, `visual_owner_activation.c`, `visual_owner_draw_kind1_number.c`, `visual_owner_draw_number.c`, `visual_owner_draw_single_digit.c`, `visual_owner_move_slot.c`, `visual_owner_reset_all.c`, `visual_owner_set_active_thunk.c`, `visual_owner_set_color.c`, `visual_owner_set_pos.c`, `widget_controller_set_enabled_thunk.c`, `widget_group_clear_slots.c`, `widget_group_reset.c`, `windows_widget_show_thunk.c`
- `src/game/dev/` — `dev_stub05_scene_enter.cpp`, `dev_stub20_scene_enter.cpp`
- `src/game/` — `dialog_descriptor_tables_init.cpp`
- `src/game/dictionary/` — `descriptors_dictionary_frames.cpp`, `dictionary_choice_collection.cpp`, `dictionary_control_set_active.c`, `dictionary_control_set_all.c`, `dictionary_control_set_pos.c`, `dictionary_control_set_slot.c`, `dictionary_control_set_state.c`, `dictionary_control_touch_hit.c`, `dictionary_widget_set_active.c`, `idiom_dict_search_and_refresh.c`, `idiom_dict_selection_display.c`, `idiom_dictionary_set_layout.cpp`, `kanji_dict_detail_step.c`
- `src/game/exam/` — `descriptors_new_badge.cpp`, `descriptors_result_icons.cpp`, `exam_action_slot_check.c`, `exam_frame_slots_init.c`, `exam_grade_option_update.c`, `exam_metadata_get_entry.c`, `exam_metadata_queries.c`, `exam_new_badge_apply_state.c`, `exam_new_badge_init.c`, `exam_new_badge_release.c`, `exam_new_badge_set_visible.c`, `exam_new_badge_show.c`, `exam_restore_panel_state.c`, `exam_result_icons_release.c`, `exam_result_icons_tick.c`, `exam_scene_request_new_icon_descriptor_table.cpp`, `exam_selection_clear_bit.c`, `exam_selection_get_id.c`
- `src/game/extra/` — `credits_panel_is_finished.c`, `credits_panel_reset.c`, `descriptors_credits_label.cpp`, `dev_scene_19_slider_clamp.c`, `name_edit_input_update.c`, `name_edit_transition_update.c`, `name_edit_update_cursor.c`, `prompt_manager_release_resources.cpp`, `prompt_manager_request_descriptor_table.cpp`, `prompt_manager_tick_delay.cpp`
- `src/game/menu/` — `descriptors_calendar_days.cpp`, `descriptors_calendar_months.cpp`, `descriptors_top_labels.cpp`, `fixed_display_slots_destroy.cpp`, `main_menu_calendar_prepare.cpp`, `main_menu_settings_apply.c`, `main_menu_settings_transition.c`, `menu_calendar_months_set_anim.c`, `menu_calendar_set_date.c`, `menu_calendar_slot_show_pos.c`, `menu_calendar_view_get_instance.cpp`, `menu_entry_flags_check.c`, `menu_top_label_bar_set_slot.c`, `menu_widget_is_anim_done.c`, `my_kanken_fade_out_start.cpp`, `settings_screen_refresh_controls.c`, `w17_small_collection_release_resources.cpp`, `w17_wide_collection_release_resources.cpp`, `w6_display_collection_release_resources.cpp`
- `src/game/mykanken/` — `mykanken_category_view_update.c`, `mykanken_record_count.c`, `mykanken_scroll_arrows_update.c`, `mykanken_selection_populate.c`
- `src/game/question/` — `choice_panel_select_mode_slot.c`, `descriptors_answer_dialog.cpp`, `descriptors_answer_frames.cpp`, `descriptors_question_ui.cpp`, `descriptors_scrollbar.cpp`, `handwriting_build_hint_boxes.c`, `question_answer_frame_dtor.c`, `question_carousel_tick.c`, `question_carousel_update.c`, `question_choice_answer_playback.c`, `question_choice_binding_flags.c`, `question_choice_compute_page.c`, `question_choice_load_prompt.c`, `question_choice_step.c`, `question_choice_text_controller.c`, `question_enable_control_set.c`, `question_format_alternate_text.c`, `question_format_primary_text.c`, `question_handwriting_configure_input.c`, `question_handwriting_options_apply.c`, `question_handwriting_panel_state.c`, `question_handwriting_refresh_item.c`, `question_handwriting_set_pad_buttons.c`, `question_handwriting_toggle_answer_view.c`, `question_handwriting_toggle_hint.c`, `question_is_second_state_active.c`, `question_list_record_update.c`, `question_prompt_get_by_category.c`, `question_prompt_get_by_group.c`, `question_prompt_header_init.c`, `question_queued_display_position.c`, `question_record_get_answer.c`, `question_record_get_choice_list.c`, `question_record_get_choice_text.c`, `question_record_get_image_index.c`, `question_record_get_kind.c`, `question_record_get_mode.c`, `question_record_get_position_id.c`, `question_record_get_prompt.c`, `question_record_get_target_kanji.c`, `question_record_get_word.c`, `question_result_flag_check.c`, `question_revision_state_update.c`, `question_screen_apply_label_anim.c`, `question_screen_apply_state.c`, `question_screen_clear_selections.c`, `question_screen_hide_all.c`, `question_screen_set_pair_state.c`, `question_screen_set_slot_offset.c`, `question_widget_clear_lock.c`, `question_widget_hide_range.c`
- `src/game/record/` — `category_progress_bars_update.c`, `descriptors_graph_history.cpp`, `descriptors_mountain_progress.cpp`, `descriptors_radar_labels.cpp`, `radar_chart_get_vertex.c`, `radar_chart_set_axis_value.c`, `radar_widget_apply_scale.c`, `radar_widget_draw.c`, `radar_widget_get_chart.c`, `radar_widget_init_buffers.c`, `radar_widget_set_color.c`, `radar_widget_set_scale.c`, `record_category_loader_step.c`, `record_category_numbers_update.c`, `record_category_overlay_update.c`, `record_category_scene_update.c`, `record_category_slot_select.c`, `record_category_summary_update.c`, `record_grade_completion_counts.c`, `record_graph_bind_slot.c`, `record_graph_render_bars.c`, `record_mountain_release.c`, `record_mountain_set_marker.c`, `record_mountain_set_progress.c`, `record_mountain_slot_create.c`, `record_radar_panel_tick.c`, `record_radar_panel_update.c`, `record_statistics_panel_prepare.c`, `w18_wide_display_collection_release_resources.cpp`
- `src/game/scenes/` — `idiom_dictionary_scene_refresh_page.c`, `idiom_dictionary_scene_set_input_mode.c`, `idiom_dictionary_scene_update_options_menu.cpp`, `kanji_dictionary_scene_set_input_mode.c`, `question_handwriting_scene_init_entry_table.cpp`, `scene_00_ctor.cpp`, `scene_00_dtor.cpp`, `scene_00_enter_impl.cpp`, `scene_00_exit_impl.cpp`, `scene_00_update.cpp`, `scene_01_ctor.cpp`, `scene_01_dtor.cpp`, `scene_01_enter_impl.cpp`, `scene_01_exit_impl.cpp`, `scene_01_update.cpp`, `scene_02_ctor.cpp`, `scene_02_dtor.cpp`, `scene_02_enter.cpp`, `scene_02_exit_impl.cpp`, `scene_02_init.cpp`, `scene_03_ctor.cpp`, `scene_03_dtor.cpp`, `scene_03_enter.cpp`, `scene_03_exit_impl.cpp`, `scene_03_init.cpp`, `scene_04_ctor.cpp`, `scene_04_dtor.cpp`, `scene_04_exit_impl.cpp`, `scene_04_init.cpp`, `scene_05_ctor.cpp`, `scene_05_dtor.cpp`, `scene_05_exit_impl.cpp`, `scene_05_update.cpp`, `scene_06_ctor.cpp`, `scene_06_dtor.cpp`, `scene_06_enter.cpp`, `scene_06_exit_impl.cpp`, `scene_06_init.cpp`, `scene_06_update.cpp`, `scene_07_ctor.cpp`, `scene_07_dtor.cpp`, `scene_07_exit_impl.cpp`, `scene_07_init.cpp`, `scene_07_scroll_arrows.cpp`, `scene_07_sub_update.cpp`, `scene_08_ctor.cpp`, `scene_08_dtor.cpp`, `scene_08_exit_impl.cpp`, `scene_08_init.cpp`, `scene_08_sub_update.cpp`, `scene_09_category_update.c`, `scene_09_controller.cpp`, `scene_09_ctor.cpp`, `scene_09_dtor.cpp`, `scene_09_exit_impl.cpp`, `scene_09_init.cpp`, `scene_09_sub_update.cpp`, `scene_10_ctor.cpp`, `scene_10_depart.cpp`, `scene_10_dtor.cpp`, `scene_10_enter.cpp`, `scene_10_exit_impl.cpp`, `scene_10_flow.cpp`, `scene_10_init.cpp`, `scene_10_sub_update.cpp`, `scene_10_update.cpp`, `scene_11_ctor.cpp`, `scene_11_dtor.cpp`, `scene_11_exit_impl.cpp`, `scene_11_lesson_update.cpp`, `scene_11_question_setup.cpp`, `scene_11_sub_update.cpp`, `scene_12_ctor.cpp`, `scene_12_dtor.cpp`, `scene_12_exit_impl.cpp`, `scene_12_init.cpp`, `scene_12_question_setup.cpp`, `scene_12_sub_update.cpp`, `scene_12_update.cpp`, `scene_13_category_refresh.cpp`, `scene_13_ctor.cpp`, `scene_13_dtor.cpp`, `scene_13_exit_impl.cpp`, `scene_13_sub_update.cpp`, `scene_13_update.cpp`, `scene_14_ctor.cpp`, `scene_14_dtor.cpp`, `scene_14_enter.cpp`, `scene_14_exit_impl.cpp`, `scene_14_sub_update.cpp`, `scene_14_update.cpp`, `scene_15_ctor.cpp`, `scene_15_dtor.cpp`, `scene_15_exit_impl.cpp`, `scene_15_init.cpp`, `scene_15_sub_update.cpp`, `scene_16_ctor.cpp`, `scene_16_detail_update.cpp`, `scene_16_dtor.cpp`, `scene_16_exit_impl.cpp`, `scene_16_init.cpp`, `scene_16_sub_update.cpp`, `scene_17_ability_detour_step.c`, `scene_17_ctor.cpp`, `scene_17_dtor.cpp`, `scene_17_enter.cpp`, `scene_17_exit_impl.cpp`, `scene_17_init.cpp`, `scene_17_mode_update.cpp`, `scene_17_sub_update.cpp`, `scene_17_update.cpp`, `scene_18_ctor.cpp`, `scene_18_dtor.cpp`, `scene_18_enter_impl.cpp`, `scene_18_exit_impl.cpp`, `scene_18_update.cpp`, `scene_19_ctor.cpp`, `scene_19_dtor.cpp`, `scene_19_enter.cpp`, `scene_19_exit_impl.cpp`, `scene_19_sub_update.cpp`, `scene_19_update.cpp`, `scene_20_ctor.cpp`, `scene_20_dtor.cpp`, `scene_20_exit_impl.cpp`, `scene_20_update.cpp`, `scene_departure_transition.cpp`, `title_screen_scene_prepare.cpp`, `title_splash_scene_prepare.cpp`, `user_select_create_slot_assets.cpp`, `user_setup_scene_apply_action_list.cpp`
- `src/game/text/` — `tag_flow_digit.cpp`, `tag_processors.cpp`
- `src/game/title/` — `descriptors_bottom_logo.cpp`, `descriptors_top_logo.cpp`, `menu_option_group_create_top_displays.cpp`, `menu_option_group_release_bottom_resources.cpp`, `menu_option_group_release_top_resources.cpp`, `title_bottom_logo_load.c`, `title_bottom_logo_prepare.c`, `title_bottom_logo_select.c`, `title_top_logo_load.c`, `title_top_logo_select.c`, `title_widget_reset.c`
- `src/game/training/` — `descriptors_text_styles.cpp`, `question_handwriting_input_step.c`, `training_fade_out_start.cpp`, `training_item_category_step.c`, `training_options_update.c`, `training_scroll_arrows_update.c`, `training_selection_populate.c`
- `src/game/user/` — `descriptors_grade_badges.cpp`, `descriptors_select_bottom.cpp`, `descriptors_select_top.cpp`, `descriptors_setup_bottom.cpp`, `descriptors_setup_top.cpp`, `user_grade_badge_position.c`, `user_grade_badge_set.c`, `user_grade_badges_load.c`, `user_save_reset_payload.c`, `user_select_bottom_load.c`, `user_select_bottom_release.c`, `user_select_panel_bind.c`, `user_select_top_load.c`, `user_select_top_release.c`, `user_select_top_slot_show_pos.c`, `user_settings_get_flag_01.c`, `user_settings_get_target_grade.c`, `user_setup_bottom_release.c`, `user_setup_name_input_update.c`, `user_setup_top_release.c`, `user_setup_top_set_anim.c`
- `src/hwr/bridge/` — `drawing_input_begin_session.c`, `drawing_input_dtor.c`, `drawing_input_end_session.c`, `drawing_input_get_top_candidate.c`, `drawing_input_hide_and_clear.c`, `drawing_input_init_hwr.cpp`, `drawing_input_is_idle.c`, `drawing_input_release.c`, `drawing_input_request_assets.c`, `drawing_input_set_charset_preset.c`, `drawing_input_set_speed_scale.c`
- `src/hwr/` — `hwr_build_grid_lookup_tables.c`
- `src/models/func_0013f06c/` — `func_0013f06c_unbound.cpp`
- `src/models/func_00168d14/` — `character_panel_minimum.c`, `func_00168d14.c`
- `src/models/func_00171208/` — `scene_index_setter.c`
- `src/models/func_00172e00/` — `transition-C-setter.c`, `transition-qualified-removed.cpp`
- `src/models/func_001a00f8/` — `func_001a00f8.c`, `transition_active.c`
- `src/models/func_001a2814/` — `func_001a2814_tu.cpp`, `tu441_removed_helpers.c`
- `src/models/func_001b8908/` — `func_001b8908_removed.cpp`, `panel_accessors.c`
- `src/models/func_001b9f18/` — `drawing_state.c`, `func_001b9f18.cpp`
- `src/models/func_001bd68c/` — `drawing_state.c`, `func_001bd68c.cpp`
- `src/models/func_001ddde4/` — `func_001ddde4.c`
- `src/models/func_001e0afc/` — `removed_initializers.c`, `training_initialize_grouped_reset.cpp`
- `src/models/func_001ed874/` — `category_initializers.c`, `func_001ed874.cpp`, `handle_panel_initializer.c`, `selector_initializer.c`
- `src/models/object_registration/` — `display_collection.c`, `sound_resource_cache.c`
- `src/models/transition_setters/` — `func_001a8048_value_setter.c`, `transition_active.c`
- `src/models2/training_visibility/` — `func_00169018.c`
- `src/nw4c/font/` — `font_Font_GetCharStrmReader_wchar.cpp`, `font_RectDrawer_SetVertexColor.cpp`, `text_writer_calc_string_rect.cpp`
- `src/nw4c/` — `font_RectDrawer.cpp`, `font_ResFontBase.cpp`, `font_ResFontBase_ctor.cpp`, `gfx_FragmentLight.cpp`, `gfx_GraphicsDevice.cpp`, `gfx_Light.cpp`, `gfx_ParticleShape.cpp`, `gfx_ResFog.cpp`, `gfx_ResFragmentShader.cpp`, `gfx_ResGraphicsFile.cpp`, `gfx_ResLight.cpp`, `gfx_ResMesh.cpp`, `gfx_ResPixelBasedTextureMapper_Cleanup.cpp`, `gfx_SceneNode.cpp`, `gfx_SceneNode__CreateCallbacks.cpp`, `gfx_ShaderProgram.cpp`, `gfx_TransformNode.cpp`, `lyt_Animation__SetResource.cpp`, `lyt_ArcResourceAccessor.cpp`, `lyt_Common.cpp`, `lyt_FontContainer.cpp`, `lyt_Layout__AllocMemory.cpp`, `lyt_Layout__Animate.cpp`, `lyt_Layout__BindAnimation.cpp`, `lyt_Layout__CalculateMtx.cpp`, `lyt_Layout__Layout.cpp`, `lyt_Layout__SetAnimationEnable.cpp`, `lyt_Layout__UnbindAllAnimation.cpp`, `lyt_Layout__UnbindAnimation.cpp`, `lyt_Material__28bb0e7ddc14.cpp`, `lyt_Material__af8d58ddba39.cpp`, `lyt_Pane__Animate.cpp`, `lyt_Pane__BindAnimation.cpp`, `lyt_Pane__FindMaterialByName.cpp`, `lyt_Pane__FindPaneByName.cpp`, `lyt_Pane__GetMaterial.cpp`, `lyt_Pane__GetVtxColor.cpp`, `lyt_Pane__SetAnimationEnable.cpp`, `lyt_Pane__SetColorElement.cpp`, `lyt_Pane__UnbindAnimation.cpp`, `lyt_ResourceAccessor.cpp`, `lyt_TextBox.cpp`, `lyt_Window.cpp`, `snd_BankFile.cpp`, `snd_BankFileReader__BankFileReader.cpp`, `snd_BankFileReader__GetWaveIdTable.cpp`, `snd_BankFileReader__Initialize.cpp`, `snd_BankFileReader__ReadVelocityRegionInfo.cpp`, `snd_BankFile__DEFAULT_ADSHR_CURVE.cpp`, `snd_BankFile__InfoBlockBody_GetInstrumentReferenceTable.cpp`, `snd_BankFile__InfoBlockBody_GetWaveIdTable.cpp`, `snd_BankFile__VelocityRegion_GetAdshrCurve.cpp`, `snd_BankFile__VelocityRegion_GetInterpolationType.cpp`, `snd_BankFile__VelocityRegion_GetKeyGroup.cpp`, `snd_BankFile__VelocityRegion_GetOriginalKey.cpp`, `snd_BankFile__VelocityRegion_GetPan.cpp`, `snd_BankFile__VelocityRegion_GetRegionParameter.cpp`, `snd_BankFile__VelocityRegion_GetVolume.cpp`, `snd_BankFile__VelocityRegion_IsIgnoreNoteOff.cpp`, `snd_BiquadFilterPresets.cpp`, `snd_ExternalSoundPlayer__GetLowestPrioritySound.cpp`, `snd_ExternalSoundPlayer__detail_CanPlaySound.cpp`, `snd_GroupFile.cpp`, `snd_GroupFileReader.cpp`, `snd_InstancePool.cpp`, `snd_MemorySoundArchive.cpp`, `snd_PlayerHeapDataManager__Initialize.cpp`, `snd_PlayerHeapDataManager__PlayerHeapDataManager_Finalize.cpp`, `snd_PlayerHeapDataManager__PlayerHeapDataManager_InvalidateData.cpp`, `snd_PlayerHeapDataManager__PlayerHeapDataManager_PlayerHeapDataManager.cpp`, `snd_SequenceSoundFile.cpp`, `snd_SoundArchiveFileReader__GetFileCount.cpp`, `snd_SoundArchiveFileReader__GetItemFileId.cpp`, `snd_SoundArchiveFileReader__GetItemLabel.cpp`, `snd_SoundArchiveFileReader__GetItemPrefetchFileId.cpp`, `snd_SoundArchiveFileReader__GetPlayerCount.cpp`, `snd_SoundArchiveFileReader__GetSoundType.cpp`, `snd_SoundArchiveFileReader__GetWaveArchiveCount.cpp`, `snd_SoundArchiveFileReader__ReadBankInfo.cpp`, `snd_SoundArchiveFileReader__ReadFileInfo.cpp`, `snd_SoundArchiveFileReader__ReadGroupInfo.cpp`, `snd_SoundArchiveFileReader__ReadPlayerInfo.cpp`, `snd_SoundArchiveFileReader__ReadSequenceSoundInfo.cpp`, `snd_SoundArchiveFileReader__ReadSoundArchivePlayerInfo.cpp`, `snd_SoundArchiveFileReader__ReadSoundGroupInfo.cpp`, `snd_SoundArchiveFileReader__ReadSoundInfo.cpp`, `snd_SoundArchiveFileReader__ReadStreamSoundInfo2.cpp`, `snd_SoundArchiveFileReader__ReadWaveArchiveInfo.cpp`, `snd_SoundArchiveFileReader__ReadWaveSoundInfo.cpp`, `snd_SoundArchiveFile__FileInfo_GetExternalFileInfo.cpp`, `snd_SoundArchiveFile__FileInfo_GetInternalFileInfo.cpp`, `snd_SoundArchiveFile__InfoBlockBody_GetBankInfo.cpp`, `snd_SoundArchiveFile__InfoBlockBody_GetFileInfo.cpp`, `snd_SoundArchiveFile__InfoBlockBody_GetFileInfoReferenceTable.cpp`, `snd_SoundArchiveFile__InfoBlockBody_GetGroupInfo.cpp`, `snd_SoundArchiveFile__InfoBlockBody_GetItemPrefetchFileId.cpp`, `snd_SoundArchiveFile__InfoBlockBody_GetItemStringId.cpp`, `snd_SoundArchiveFile__InfoBlockBody_GetPlayerInfo.cpp`, `snd_SoundArchiveFile__InfoBlockBody_GetPlayerInfoReferenceTable.cpp`, `snd_SoundArchiveFile__InfoBlockBody_GetSoundArchivePlayerInfo.cpp`, `snd_SoundArchiveFile__InfoBlockBody_GetSoundGroupInfo.cpp`, `snd_SoundArchiveFile__InfoBlockBody_GetSoundGroupInfoReferenceTable.cpp`, `snd_SoundArchiveFile__InfoBlockBody_GetSoundInfo.cpp`, `snd_SoundArchiveFile__InfoBlockBody_GetWaveArchiveInfo.cpp`, `snd_SoundArchiveFile__InfoBlockBody_GetWaveArchiveInfoReferenceTable.cpp`, `snd_SoundArchiveFile__LegacyStreamSoundInfo_GetLoopEndFrame.cpp`, `snd_SoundArchiveFile__LegacyStreamSoundInfo_GetLoopStartFrame.cpp`, `snd_SoundArchiveFile__LegacyStreamSoundInfo_GetStreamType.cpp`, `snd_SoundArchiveFile__LegacyStreamSoundInfo_GetTrackInfoTable.cpp`, `snd_SoundArchiveFile__LegacyStreamSoundInfo_IsLoop.cpp`, `snd_SoundArchiveFile__PlayerInfo_GetPlayerHeapSize.cpp`, `snd_SoundArchiveFile__SequenceSoundInfo_GetBankIds.cpp`, `snd_SoundArchiveFile__SequenceSoundInfo_GetChannelPriority.cpp`, `snd_SoundArchiveFile__SequenceSoundInfo_GetStartOffset.cpp`, `snd_SoundArchiveFile__SequenceSoundInfo_IsReleasePriorityFix.cpp`, `snd_SoundArchiveFile__SoundArchiveFile_FileHeader_GetFileBlockOffset.cpp`, `snd_SoundArchiveFile__SoundArchiveFile_FileInfo_GetFileLocationType.cpp`, `snd_SoundArchiveFile__SoundArchiveFile_InfoBlockBody_GetItemFileId.cpp`, `snd_SoundArchiveFile__SoundArchiveFile_SoundInfo_GetSoundType.cpp`, `snd_SoundArchiveFile__SoundInfo_GetActorPlayerId.cpp`, `snd_SoundArchiveFile__SoundInfo_GetLegacyStreamSoundInfo.cpp`, `snd_SoundArchiveFile__SoundInfo_GetPanCurve.cpp`, `snd_SoundArchiveFile__SoundInfo_GetPanMode.cpp`, `snd_SoundArchiveFile__SoundInfo_GetPlayerPriority.cpp`, `snd_SoundArchiveFile__SoundInfo_GetSequenceSoundInfo.cpp`, `snd_SoundArchiveFile__SoundInfo_GetStreamSoundInfo.cpp`, `snd_SoundArchiveFile__SoundInfo_GetWaveSoundInfo.cpp`, `snd_SoundArchiveFile__SoundInfo_IsFrontBypass.cpp`, `snd_SoundArchiveFile__StreamSoundInfo_GetStreamSoundExtension.cpp`, `snd_SoundArchiveFile__StreamSoundInfo_GetTrackInfoTable.cpp`, `snd_SoundArchiveFile__StringBlockBody_GetString.cpp`, `snd_SoundArchiveFile__WaveArchiveInfo_GetWaveCount.cpp`, `snd_SoundArchiveFile__WaveSoundInfo_GetChannelPriority.cpp`, `snd_SoundArchiveFile__WaveSoundInfo_GetIsReleasePriorityFix.cpp`, `snd_SoundArchiveLoader.cpp`, `snd_SoundArchiveLoader__LoadImpl.cpp`, `snd_SoundArchiveLoader__LoadIndividualWave.cpp`, `snd_SoundArchiveLoader__LoadSequenceSound.cpp`, `snd_SoundArchiveLoader__LoadWaveArchiveImpl.cpp`, `snd_SoundArchiveLoader__LoadWaveArchiveTable.cpp`, `snd_SoundArchiveLoader__SetSoundArchive.cpp`, `snd_SoundArchiveLoader__d01f03425073.cpp`, `snd_SoundArchiveLoader__detail_GetFileAddressByItemId.cpp`, `snd_SoundArchive__GetItemFileId.cpp`, `snd_SoundArchive__GetItemLabel.cpp`, `snd_SoundArchive__GetItemPrefetchFileId.cpp`, `snd_SoundArchive__GetPlayerCount.cpp`, `snd_SoundArchive__GetSoundType.cpp`, `snd_SoundArchive__GetWaveArchiveCount.cpp`, `snd_SoundArchive__IsAvailable.cpp`, `snd_SoundArchive__OpenExtStreamImpl.cpp`, `snd_SoundArchive__ReadBankInfo.cpp`, `snd_SoundArchive__ReadPlayerInfo.cpp`, `snd_SoundArchive__ReadSequenceSoundInfo.cpp`, `snd_SoundArchive__ReadSoundArchivePlayerInfo.cpp`, `snd_SoundArchive__ReadSoundInfo.cpp`, `snd_SoundArchive__ReadWaveArchiveInfo.cpp`, `snd_SoundArchive__detail_GetFileCount.cpp`, `snd_SoundArchive__detail_GetWaveArchiveIdTable.cpp`, `snd_SoundArchive__detail_OpenFileStream.cpp`, `snd_SoundArchive__detail_ReadFileInfo.cpp`, `snd_SoundArchive__detail_ReadGroupInfo.cpp`, `snd_SoundArchive__detail_ReadSoundGroupInfo.cpp`, `snd_SoundArchive__detail_ReadStreamSoundInfo.cpp`, `snd_SoundArchive__detail_ReadStreamSoundInfo2.cpp`, `snd_SoundArchive__detail_ReadWaveSoundInfo.cpp`, `snd_SoundDataManager__GetRequiredMemSize.cpp`, `snd_SoundDataManager__SoundDataManager.cpp`, `snd_Util__BitFlag_GetValue.cpp`, `snd_Util__IsLoadedWaveArchive.cpp`, `snd_WaveArchiveFileReader__GetWaveFile.cpp`, `snd_WaveArchiveFileReader__GetWaveFileOffsetFromFileHead.cpp`, `snd_WaveArchiveFileReader__GetWaveFileSize.cpp`, `snd_WaveArchiveFileReader__HasIndividualLoadTable.cpp`, `snd_WaveArchiveFileReader__InitializeFileTable.cpp`, `snd_WaveArchiveFileReader__SetWaveFile.cpp`, `snd_WaveArchiveFile__FileHeader_GetFileBlock.cpp`, `snd_WaveArchiveFile__FileHeader_GetFileBlockOffset.cpp`, `snd_WaveArchiveFile__FileHeader_GetInfoBlock.cpp`, `snd_WaveArchiveFile__FileHeader_GetInfoBlockOffset.cpp`, `snd_WaveFile.cpp`, `snd_WaveSoundFileReader.cpp`, `snd_WaveSoundFileReader__ReadWaveSoundInfo.cpp`, `snd_WaveSoundFileReader__WaveSoundFileReader.cpp`, `snd_WaveSoundFile__DEFAULT_ADSHR_CURVE.cpp`, `snd_WaveSoundFile__FileHeader_GetInfoBlock.cpp`, `snd_WaveSoundFile__InfoBlockBody_GetWaveIdTable.cpp`, `snd_WaveSoundFile__InfoBlockBody_GetWaveSoundData.cpp`, `snd_WaveSoundFile__NoteInfo_GetAdshrCurve.cpp`, `snd_WaveSoundFile__NoteInfo_GetOriginalKey.cpp`, `snd_WaveSoundFile__NoteInfo_GetPan.cpp`, `snd_WaveSoundFile__NoteInfo_GetSurroundPan.cpp`, `snd_WaveSoundFile__NoteInfo_GetVolume.cpp`, `snd_WaveSoundFile__WaveSoundData_GetNoteInfo.cpp`, `snd_WaveSoundFile__WaveSoundData_GetWaveSoundInfo.cpp`, `snd_WaveSoundFile__WaveSoundFile_WaveSoundData_GetNoteInfoReferenceTable.cpp`, `snd_WaveSoundFile__WaveSoundInfo_GetAdshrCurve.cpp`, `snd_WaveSoundFile__WaveSoundInfo_GetBiquadType.cpp`, `snd_WaveSoundFile__WaveSoundInfo_GetBiquadValue.cpp`, `snd_WaveSoundFile__WaveSoundInfo_GetLpfFreq.cpp`, `snd_WaveSoundFile__WaveSoundInfo_GetPan.cpp`, `snd_WaveSoundFile__WaveSoundInfo_GetSendValue.cpp`, `snd_WaveSoundFile__WaveSoundInfo_GetSurroundPan.cpp`, `ut_BinaryFileFormat.cpp`
- `src/nw4c/gfx/` — `gfx_Camera_Initialize.cpp`, `gfx_FragmentLight_Initialize.cpp`, `gfx_LookAtTargetViewUpdater_Create.cpp`, `gfx_LookAtTargetViewUpdater_dtor.cpp`, `gfx_ResCubeTexture_Cleanup.cpp`, `gfx_ResProceduralTexture_Setup.cpp`, `gfx_ResTextureMapper_Setup.cpp`, `gfx_ResTextureMapper_SetupTexture.cpp`, `gfx_ResTexture_Setup.cpp`, `gfx_SceneEnvironment_Reset.cpp`
- `src/nw4c/io/` — `io_FileStream_FilePosition_Seek.cpp`
- `src/nw4c/lyt/` — `lyt_ArcResourceAccessor_GetTexture.cpp`, `lyt_Layout_CreateAnimTransform_buf.cpp`, `lyt_Layout_CreateAnimTransform_res.cpp`, `lyt_Layout_DeleteAnimTransform.cpp`, `lyt_Material_Init.cpp`, `lyt_Material_SetAnimationEnable.cpp`, `lyt_ResourceAccessor_LoadTexture.cpp`, `lyt_ResourceAccessor_ctor.cpp`, `lyt_TextBox__AdjustTextPos.cpp`, `lyt_TextureContainer_FindTextureByName.cpp`, `lyt_Window_GetMaterial.cpp`, `lyt_Window_dtor.cpp`, `lyt_func_001cfd40.c`, `lyt_func_001da358.c`, `lyt_func_00216670.c`, `lyt_text_box_set_font.cpp`, `material_tev_stage_arrays.cpp`, `window_bottom_texcoords.cpp`
- `src/nw4c/snd/` — `snd_ChannelManager_GetInstance.c`, `snd_FxReverb_ctor.cpp`, `snd_SequenceTrack_InitParam.cpp`, `snd_SoundArchivePlayer_SequenceNoteOnCallback_NoteOn.cpp`, `snd_StreamSoundFileLoader_LoadFileHeader.cpp`, `snd_bank_file_get_instrument.cpp`, `snd_fs_file_stream_read.cpp`, `snd_func_00131504.cpp`, `snd_func_00138cb0.c`, `snd_func_00147264.c`, `snd_func_0014d784.c`, `snd_func_00152f10.c`, `snd_func_0016a27c.c`, `snd_func_00181384.c`, `snd_func_0018290c.c`, `snd_func_001855d8.cpp`, `snd_func_001d2b80.c`, `snd_func_001d3d30.c`, `snd_func_001f2f40.c`, `snd_stream_queue_push_locked.cpp`, `snd_stream_sound_player_start.c`, `snd_strm_player_finish.c`, `snd_voice_stop.c`
- `src/nw4c/ut/` — `ut_ResDicPatricia_Get.cpp`, `ut_float_color_to_pica_u32.cpp`
- `src/retries/` — `func_00130f54_operator.cpp`, `func_001475d0.cpp`, `func_001492fc.cpp`, `func_0014b60c.cpp`, `func_0014bd20.cpp`, `func_00183550.cpp`, `func_001d32a0.cpp`, `func_001d8960.cpp`
- `src/sdk/apt/` — `apt_close_session.c`, `apt_close_session_and_unlock.c`, `apt_erreula_init_config.c`
- `src/sdk/fnd/` — `fnd_date_time_convert_days_to_date.c`, `fnd_date_time_get_day.c`, `fnd_date_time_get_day_of_week.c`, `fnd_date_time_get_hour.c`, `fnd_date_time_get_month.c`, `fnd_date_time_get_year.c`
- `src/sdk/font/` — `nnfont_char_strm_read_cp1252.c`, `nnfont_char_strm_read_utf16.c`, `nnfont_res_font_base_char_widths.cpp`
- `src/sdk/gx/` — `gx_gl_buffer_data.c`, `gx_nngx_set_displaybuffer_storage.c`, `gx_nngx_validate_state.c`
- `src/sdk/misc/` — `cam_suspend_for_sleep.c`, `cam_toggle_sleep_state.c`
- `src/sdk/os/` — `os_get_device_memory_address.cpp`, `os_get_device_memory_size.cpp`, `os_translate_device_memory_addr.cpp`, `static_init_mutex_49ee70.cpp`, `static_init_mutex_49eeb8.cpp`, `static_init_mutex_4b4fb4.cpp`
- `src/sdk/snd/` — `dsp_flush_data_cache_thunk.cpp`, `ndsp_voice_impl_set_direction.c`, `ndsp_voice_set_direction.c`
- `src/sdk2/` — `func_00143d74.cpp`, `func_0014b698.cpp`, `func_001c5918.cpp`, `func_001d2cb4.cpp`
- `src/wave10/` — `func_0015f5a4.cpp`, `func_00164ddc.cpp`, `func_00179724.cpp`
- `src/wave11/` — `func_0017a508.cpp`, `func_00186598.c`, `func_001b9ebc.cpp`, `func_001bbbe8.cpp`, `func_001bd630.cpp`
- `src/wave12/` — `func_0010c4f4.cpp`, `func_0016b248.c`, `func_0016e270.cpp`, `func_0017e35c.cpp`, `func_00191144.c`, `func_001c4478.cpp`, `func_001c4484.cpp`, `func_001c456c.cpp`, `func_001c4588.cpp`, `func_001c8984.cpp`, `func_001d018c.cpp`, `func_001d3f08.cpp`, `func_001d9b9c.c`, `func_001efe80.c`, `func_001efe9c.c`, `func_001f1174.c`, `func_001f1184.c`, `func_001f18a8.c`, `func_001f4b2c.cpp`, `func_001f4b48.cpp`, `func_001f4cb4.cpp`, `func_001f4cc4.cpp`
- `src/wave13/` — `func_00143db4.cpp`, `func_0014aaf4.cpp`, `func_0014ab30.cpp`, `func_0014b824.cpp`, `func_0014bd78.cpp`, `func_0017fda4.cpp`, `func_00180510.cpp`, `func_00181100.cpp`, `func_001a73e8.cpp`, `func_001ab4e4.cpp`, `func_001d3150.c`, `func_001d607c.cpp`, `func_001d9090.cpp`, `func_001d9198.cpp`, `func_001d9580.cpp`
- `src/wave14/` — `func_0010e17c.cpp`, `func_00117648.cpp`, `func_0011eec4.cpp`, `func_00130f04.c`, `func_0016637c.cpp`, `func_0017a558.cpp`, `func_001cf6dc.cpp`, `func_001da0e0.cpp`, `func_001da0fc.cpp`, `func_001f014c.cpp`, `func_001f0158.cpp`, `func_001f017c.cpp`, `func_001f0188.cpp`, `func_001f0194.cpp`
- `src/wave15/` — `func_0010264c.c`, `func_001c1590.c`, `func_001d3c58.cpp`, `func_001d9c74.cpp`
- `src/wave16/` — `func_001043b0.c`, `func_00106244.c`, `func_001d0324.cpp`, `func_001d4324.cpp`
- `src/wave17/` — `func_0010604c.c`, `func_00116cb4.cpp`, `func_0016b260.cpp`, `func_001c1068.cpp`, `func_001c1578.cpp`, `func_001c1bc4.cpp`, `func_001c2b84.cpp`, `func_001c2e80.cpp`, `func_001c395c.cpp`, `func_001c43f0.cpp`, `func_001cf67c.cpp`, `func_001cfbcc.cpp`, `func_001cfc7c.cpp`
- `src/wave18/` — `func_00143190.cpp`, `func_0014c2cc.cpp`, `func_00164ba4.cpp`, `func_00164bcc.cpp`, `func_00170da0.cpp`, `func_001819f4.c`, `func_001b6d44.cpp`, `func_001b7f50.cpp`, `func_001c20e8.cpp`, `func_001cbfdc.cpp`, `func_001d5c50.cpp`, `func_001eade0.cpp`
- `src/wave19/` — `func_00166700.cpp`, `func_00167284.c`, `func_001840dc.cpp`, `func_001c8b1c.cpp`, `func_001e716c.cpp`, `func_001e759c.cpp`, `func_001e7cf0.cpp`, `func_001ebe58.cpp`
- `src/wave2/` — `func_00179298.cpp`
- `src/wave20/` — `func_00134190.cpp`, `func_00149270.cpp`, `func_0014b7a0.cpp`, `func_0014d02c.cpp`, `func_0015e634.cpp`, `func_001601bc.c`, `func_0017a690.cpp`, `func_0017a6c8.cpp`, `func_001cf7b0.cpp`, `func_001f004c.cpp`, `func_001f0078.cpp`, `func_001f48f4.cpp`, `func_00216518.cpp`, `func_002175b4.cpp`
- `src/wave3/` — `func_001c8990.cpp`
- `src/wave4/` — `func_0016a994.c`
- `src/wave6/` — `func_001467e4.cpp`, `func_00160298.c`
- `src/wave7/` — `func_00144088.cpp`, `func_0014b58c.cpp`, `func_0014b6c4.cpp`, `func_00180444.cpp`
- `src/wave8/` — `func_00125a5c.cpp`, `func_00164d5c.cpp`, `func_001834a4.cpp`, `func_001cfd94.cpp`, `func_001cfdac.cpp`, `func_001cff50.cpp`, `func_001d3148.cpp`, `func_001d3a08.cpp`, `func_001d4b78.cpp`, `func_001d4b80.cpp`, `func_001d4cf4.cpp`, `func_001d4d54.cpp`, `func_001d99cc.cpp`, `func_001d9b94.cpp`, `func_001f0000.cpp`, `func_001f0164.cpp`, `func_001f01a0.cpp`, `func_001f01a8.cpp`, `func_001f01b0.cpp`

</details>

## Post-review corrections (seq 38 finalize)

Both blind reviews (`claude-c045r2-a`, `claude-c045r2-b`) returned `PASS_WITH_QUALIFICATIONS` with no blocker. Open items, none with a byte effect; the two majors and the minors are fixed in `c046-wave6`, the next functions checkpoint:

- **a-F01 (major):** `func_0015e998` is typed through `DisplayData`/`DisplayPart`, a second model of `BoundDisplayObject`/`DisplayBinding`; its only caller `0x001eb95c` passes the same object to four accepted `BoundDisplayObject *` functions. A version typed on `BoundDisplayObject`/`DisplayBinding` matches (0x44); the accepted sibling `func_0015e96c` moves with it.
- **a-F02 / b-F02 (major):** `func_0016c0f8` still takes the `ScreenActionOwner` partial view of `UserSetupScene`, and r2 added a `top_slots` field duplicating `UserSetupScene::slots19`. Taking `UserSetupScene *` and testing `profile.code & 1` matches (0x58); the view is retired. The statement above that the view must stay until `profile.code` is understood is withdrawn.
- **a-F03 / b-F03:** `0x001177a0`, `0x0015e998`, `0x00170f20`, `0x001e3420` (and per b also `0x00102474`, `0x0013e2b8`, `0x001f5944`) use spellings listed above as output-shaping whose sources carry no comment saying so.
- **b-F01:** `func_0017697c` (`screen_create_masked_slots.c`) still carries the unreachable "label is set up even if func_0017a818 returned null" `ORIGINAL BUG:` claim; withdrawn with the others.
- **a-F04:** `func_00215904` defines the native camera vectors but keeps `CameraViewUpdater::s_TypeInfo` as the game global `data_002437c4` (and the text calls it `typeInfo`); the upstream definition with a name binding at `0x002437c4` matches (0x5c) but touches three accepted RTTI units, so it waits for a type-info checkpoint.
- **b-F04 / notes:** the candidates description says 31 proposed functions (29 is right) and lists the Color8 constructor among drops (`0x0014b438` was never proposed); this document names the parent `d5ee8b23b` (the landed parent is the seq 37 finalize `eae251c62`); `X03PendingCommand` lives in `sound_controller.h`, not `sound_track.h`; the empty procedural-texture hook body is upstream's, not a project choice; `toFaceImages` is an `[INFERENCE]` array name inside a pinned library header.

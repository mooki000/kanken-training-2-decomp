# Status

Current entry on top; older entries are kept as history.

## 2026-12-12 — `c064-text-display-commands` accepted (seq 48 — 3,305 functions / 465.4 KB live)

**Accepted: 465,360 / 1,120,082 code bytes (41.55%); 3,305 / 4,545 functions (72.72%).**
Fourteen functions add 4,916 B across handwriting grading, dictionary search, text
layout, display updates and graphics commands. Eight transfers preserve existing credit.
See the [checkpoint qualifications](known-issues-c064-text-display-commands.md) for
the buffer and indexing assumptions, explicit dispatch and compiler directives.

Both fresh builds reproduced the executable and compressed image. The suite ran 1,396
tests with two skips and no failed modules. Two independent blind reviews covered 111
functions and passed with qualifications. Semantic names cover 1,768 matched functions
and 2,039 of all 4,545 creditable functions. Initialized data remains at 0 / 174,528 bytes.

## 2026-12-12 — `c063-archive-input-r2` accepted (seq 47 — 3,291 functions / 460.4 KB live)

**Accepted: 460,444 / 1,120,082 code bytes (41.11%); 3,291 / 4,545 functions (72.41%).**
Ten functions add 6,192 B across archive handling, handwriting input, display and
statistics panels, and grade storage. Four archive functions changed owners without
adding credit. The [checkpoint qualifications](known-issues-c063-archive-input-r2.md)
include the preserved stale-result path after a failed archive request reuses a slot.

Both fresh builds reproduced the executable and compressed image. The suite ran 1,396
tests with two skips and no failed modules. Two independent blind reviews covered 92
functions and passed with qualifications. Semantic names cover 1,754 matched functions
and 2,028 of all 4,545 creditable functions. Initialized data remains at 0 / 174,528 bytes.

## 2026-12-12 — `c062-record-render` accepted (seq 46 — 3,281 functions / 454.3 KB live)

**Accepted: 454,252 / 1,120,082 code bytes (40.56%); 3,281 / 4,545 functions (72.19%).**
Seven functions add 1,036 B: two study-record operations, two native rendering methods
and three user-page factories. No header, symbol, profile, model or data-credit change.
See the [checkpoint qualifications](known-issues-c062-record-render.md) for the command
cursor's byte and word views and the unchecked allocations.

Both fresh builds reproduced the executable and compressed image. The suite ran 1,396
tests with two skips and no failed modules. Two independent blind reviews passed with
qualifications. Semantic names cover 1,745 matched functions and 2,022 of all 4,545
creditable functions. Initialized data remains at 0 / 174,528 bytes.

## 2026-12-12 — `c061-calendar-bank` accepted (seq 45 — 3,274 functions / 453.2 KB live)

**Accepted: 453,216 / 1,120,082 code bytes (40.46%); 3,274 / 4,545 functions (72.04%).**
The calendar lookup (416 B) and bank pitch accessor (116 B) added 532 B without changing
an existing provider, header, profile or linker model. The calendar retains old flags when
a date is replaced; the pitch accessor assumes a complete option record. See
[checkpoint qualifications](known-issues-c061-calendar-bank.md).

Both fresh builds reproduced the original executable and compressed image. The suite ran
1,396 tests with two skips and no failed modules. Two independent blind reviews passed
with qualifications. Semantic names cover 1,743 matched functions; 2,399 of 3,124 units
are in subsystem folders. No initialized data was credited. The separate source-data
accounting proposal remains under review.

## 2026-12-12 — sequence player, track and channel `c050-snd-sequence-model-r3` accepted (seq 44 — 3,272 functions / 452.7 KB live)

**Accepted:** **3,272 / 4,545 functions (`71.99%`) / 452,684 / 1,120,082 B (`40.42%`)** through seq 44 (`+6` functions / `+1,912 B`, `armlink5-inline-branchnop-v20` + `anonymous-string-records-v1`).
- **What landed:** channel initialization and per-frame modulation, track handling, and sequence player and allocator work. Another 86 functions moved to their native owners and 15 changed in place, with no second credit. Both fresh builds reproduced the program and compressed image.
- **Reviews & known issues:** the two earlier attempts were rejected. `astra-c050r3-a` and `astra-c050r3-b` independently reviewed all 173 required functions and returned `PASS_WITH_QUALIFICATIONS`. Both used GPT-6.3 Astra Max (OpenAI). No blockers or major findings. B’s minor extension-inventory omission is corrected in `docs/known-issues-c050-snd-sequence-model-r3.md`. Native signature and inferred inline-helper qualifications remain.
- **Readability:** 2,397 / 3,122 units in subsystem folders (`76.78%`), descriptive filenames `79.02%`, semantic names 2,022 / 4,545 (`44.49%`).
- **Next:** `c052-fable-wave2`, `c053-salvage`, then the native note, tick and voice changes.

## 2026-12-11 — exam stage controller `c051-exam-controller-r2` accepted (seq 43 — 3,266 functions / 450.8 KB live)

**Accepted:** **3,266 / 4,545 functions (`71.86%`) / 450,772 / 1,120,082 B (`40.24%`)** through seq 43 (`c051-exam-controller-r2`, `+1` brand-new function / `+3,396 B`, `armlink5-inline-branchnop-v20` + `anonymous-string-records-v1`). Matched bytes pass 40%.
- **What landed:** `ExamScene_ApplyStageChange`, the 3,396-byte state machine that switches the exam scene between its stages (category list, statistics, grades, saved selections), found by a Claude Fable search lane; the `SelectionOwner` shadow of the statistics panel retired, its two accessors moved and renamed onto `W19SelectionPanel`; nine headers gain the declarations it needs.
- **Reviews & known issues:** r1 failed one review on missing `ORIGINAL BUG:` labels and unneeded local reuse; `claude-c051r2-a` and `claude-c051r2-b` both `PASS_WITH_QUALIFICATIONS`, 0 blockers, 0 majors. Open, no byte effect: the inherited `PendingSelection` view (`func_001ada88`) is still a second model of the statistics panel; `func_001de2c0` still lacks its `data_0023ecf4` label; `any_saved_selection_pairs` is also an output-shaping helper (`docs/known-issues-c051-exam-controller-r2.md`, post-review corrections).
- **Readability:** rehomed `2,421 / 3,174` units (`76.28%`), descriptive filenames `78.51%`, semantic names `1,979 / 4,545` (`43.54%`).
- **Next:** linker model v23 adoption (gates v1.25), `c050-snd-sequence-model`, `c052-fable-wave2`, `c053-salvage`.

## 2026-12-11 — `c049-wave7` accepted (seq 42 — 3,265 functions / 447.4 KB live); gates v1.24 adopted

**Accepted:** **3,265 / 4,545 functions (`71.84%`) / 447,376 / 1,120,082 B (`39.94%`)** through seq 42 (`c049-wave7`, `+12` brand-new functions / `+1,768 B`, `armlink5-inline-branchnop-v20` + `anonymous-string-records-v1`). Gates **v1.24** adopted `armlink5-inline-branchnop-v22` between seq 41 and seq 42 (T3 witnessed elimination of an unused virtual destructor; per-flag NZCV tracking for removed calls; r3 sealed by two reviewers).
- **What landed:** `nw::ut::FrameHeap::Alloc` and `RecordState` (with three `ut_Inlines.h` templates made non-`inline`, proven necessary by all eight combinations); eight screen-component singleton getters, with five accepted destructor C views moved to native destructors; a text display buffer initializer and the command-capture element constructor; the post-review fixes carried from seq 39 and 40.
- **Reviews & known issues:** `claude-c049-a` and `claude-c049-b` both `PASS_WITH_QUALIFICATIONS`, 0 blockers, 0 majors. Open, no byte effect: `cleanup_registry.h` still declares `FrameHeap::Alloc` as a C function for one accepted caller (a native form matches); a false sentence in the `ut_Inlines.h` notice; stale base text and includer counts (`docs/known-issues-c049-wave7.md`, post-review corrections).
- **Readability:** rehomed `2,420 / 3,173` units (`76.27%`), descriptive filenames `78.51%`, semantic names `1,979 / 4,545` (`43.54%`).
- **Next:** `c051-exam-controller` (the 3,396-byte exam scene stage controller), `c050-snd-sequence-model`.

## 2026-12-10 — `c048-snd-native-views` accepted (seq 41 — 3,253 functions / 445.6 KB live)

**Accepted:** **3,253 / 4,545 functions (`71.57%`) / 445,608 / 1,120,082 B (`39.78%`)** through seq 41 (`c048-snd-native-views`, `+2` brand-new functions / `+484 B`, `armlink5-inline-branchnop-v20` + `anonymous-string-records-v1`).
- **What landed:** `SoundDataManager::InvalidateData` and `SoundArchive::SetExternalFileRoot`; ten accepted sound-archive functions moved off project C views to native `nw::snd` code (the archive file reader's constructor, `Initialize` and `SetInfoBlock`, the file-header block getters, the data manager's file lookups, the wave-sound `Util::IsLoadedWaveArchive`); two functions previously named as game event dispatchers re-identified as `SoundDataManager::GetFileAddressImpl` and its thunk; one stated `ORIGINAL BUG:` rule for the sound family.
- **Reviews & known issues:** `claude-c048-a` and `claude-c048-b` both `PASS_WITH_QUALIFICATIONS`, 0 blockers, 0 majors. Open, no byte effect: the `ORIGINAL BUG:` rule still misses `ReadNoteInfo` and `GetInstrument` and is argued from caller inference at `0x0016a888`; `ResetState001d4850` remains a second model of the archive reader although a native form matches; the `SoundFileManager` destructor slot is `[INFERENCE]` (`docs/known-issues-c048-snd-native-views.md`, post-review corrections).
- **Readability:** rehomed `2,414 / 3,167` units (`76.22%`), descriptive filenames `78.47%`, semantic names `1,974 / 4,545` (`43.43%`).
- **Next:** linker model v22 adoption (gates v1.24), `c049-wave7` (+12 functions), `c050-snd-sequence-model`.

## 2026-12-10 — `c047-fable-wave1` accepted (seq 40 — 3,251 functions / 445.1 KB live)

**Accepted:** **3,251 / 4,545 functions (`71.53%`) / 445,124 / 1,120,082 B (`39.74%`)** through seq 40 (`c047-fable-wave1`, `+10` brand-new functions / `+1,320 B`, `armlink5-inline-branchnop-v20` + `anonymous-string-records-v1`). First checkpoint authored by Claude Fable 5.2 search lanes (one function from an Opus lane), reviewed by Opus.
- **What landed:** eight CTR-SDK lock and event functions on one shared exclusive-access header (the accepted mutex unit now uses it too); `nw::gfx::RenderContext::ActivateFog` with a single shared `nn::math::Clamp`; `nw::gfx::MeshRenderer::RenderSeparateDataShape` with `RenderContext::RenderPrimitive` moved from a C view to native code and `SkeletalModel::s_TypeInfo` defined natively. Every one of the 850 units that include a changed header re-matched.
- **Reviews & known issues:** `claude-c047-a` and `claude-c047-b` both `PASS_WITH_QUALIFICATIONS`, 0 blockers, 0 majors. Open, no byte effect: the SVC 0x22 wrapper is declared under its project label `CTR_SVC_ArbitrateAddress` rather than its address name; two different unit-local helpers share the name `negate_counter`; a stale source path in a comment (`docs/known-issues-c047-fable-wave1.md`, post-review corrections).
- **Readability:** rehomed `2,405 / 3,166` units (`75.96%`), descriptive filenames `78.24%`, semantic names `1,973 / 4,545` (`43.41%`).
- **Next:** `c048-snd-native-views` (+2 functions, ten sound functions moved off C views), linker model v22 r3 under sealed review.

## 2026-12-10 — `c046-wave6` accepted (seq 39 — 3,241 functions / 443.8 KB live)

**Accepted:** **3,241 / 4,545 functions (`71.31%`) / 443,804 / 1,120,082 B (`39.62%`)** through seq 39 (`c046-wave6`, `+9` brand-new functions / `+1,824 B`, `armlink5-inline-branchnop-v20` + `anonymous-string-records-v1`).
- **What landed:** nine functions (GL framebuffer and cube-texture helpers, the APT capture tile, the prompt manager teardown, a Window texture-coordinate helper, the display colour setter, and the selection and character panel constructors, renamed from placeholder resource-group names to the panels they build); `ControlTriplet` retired in favour of one `PointerState` model; the seq 38 post-review fixes (two display setters on `BoundDisplayObject`, `UserSetupScene` instead of the `ScreenActionOwner` view, output-shaping comments, withdrawn `ORIGINAL BUG:`s).
- **Reviews & known issues:** `claude-c046-a` and `claude-c046-b` both `PASS_WITH_QUALIFICATIONS`, 0 blockers, 0 majors. Open, no byte effect: two uncommented output-shaping spellings in `func_00175ab8`, two units missing from the extension list, the byte-cursor alias of the command buffer (a native `unsigned *` form matches once its limit pointer has a bound name), `DisplayData`/`DisplayPart` still used by four accepted units (`docs/known-issues-c046-wave6.md`, post-review corrections).
- **Readability:** rehomed `2,394 / 3,156` units (`75.86%`), descriptive filenames `78.14%`, semantic names `1,965 / 4,545` (`43.23%`).
- **Next:** `c047-fable-wave1` (+10 functions), `c048-snd-native-views` (+2, ten sound functions moved off C views).

## 2026-12-10 — `c045-astra-wave-r2` accepted (seq 38 — 3,232 functions / 442.0 KB live)

**Accepted:** **3,232 / 4,545 functions (`71.11%`) / 441,980 / 1,120,082 B (`39.46%`)** through seq 38 (`c045-astra-wave-r2`, `+29` brand-new functions / `+3,372 B`, `armlink5-inline-branchnop-v20` + `anonymous-string-records-v1`).
- **What landed:** 29 functions (scene setup and teardown, text and layout helpers, graphics resources) and the object models they needed, now native: cube textures through `nw::gfx::ResCubeTexture`, the camera view-updater vectors, `Window` material accessors, the user-select and user-setup slot collections as real owner classes; shared inline members moved into their headers. 69 accepted units revised in place, all re-matched with every includer of the 34 changed headers.
- **Reviews & known issues:** `claude-c045r2-a` and `claude-c045r2-b` both `PASS_WITH_QUALIFICATIONS`, 0 blockers (r1 failed on a cube-texture project class and two binders typing string pointers as floats). Open, no byte effect, fixed in the next functions checkpoint: two remaining second models (`DisplayData`/`DisplayPart` for `0x0015e998`/`0x0015e96c`; the `ScreenActionOwner` view for `0x0016c0f8`), uncommented output-shaping spellings in four units, one unreachable `ORIGINAL BUG:` (`docs/known-issues-c045-astra-wave-r2.md`, post-review corrections).
- **Readability:** rehomed `2,386 / 3,147` units (`75.82%`), descriptive filenames `78.07%`, semantic names `1,965 / 4,545` (`43.23%`).
- **Next:** `c046-wave6` (+9 functions, plus the fixes above), `c047-fable-wave1` (+10).

## 2026-12-10 — native sound-archive readers `c042-snd-native-family-r3` accepted (seq 37 — 3,203 functions / 438.6 KB live)

**Accepted:** **3,203 / 4,545 functions (`70.47%`) / 438,608 / 1,120,082 B (`39.16%`)** through seq 37 (`c042-snd-native-family-r3`, `+12` brand-new functions / `+3,436 B`, `armlink5-inline-branchnop-v20` + `anonymous-string-records-v1`).
- **What landed:** the NintendoWare sound library's archive, bank-file and wave-sound-file readers as native `nw::snd` C++: 12 new functions, 117 accepted functions moved out of project C views into native provider units, 4 revised in place, 63 removed-helper callers re-checked; names `+122 / −8`, 96 of them exact upstream declarations.
- **Reviews & known issues:** `claude-c042r3-a` and `claude-c042r3-b` both `PASS_WITH_QUALIFICATIONS`, 0 blockers (r1 failed on a shadow output struct, r2 on project names for a library constructor). Open, no byte effect: 19 retail-only library members carry labelled project names because no upstream name exists; five more inherited C views of these classes remain to retire; `ORIGINAL BUG:` labels on malformed-file and asserted-index conditions to be made consistent (`docs/known-issues-c042-snd-native-family-r3.md`, post-review corrections).
- **Readability:** rehomed `2,364 / 3,134` units (`75.43%`), descriptive filenames `77.70%`, semantic names `1,949 / 4,545` (`42.88%`).
- **Next:** `c045-astra-wave-r2` (+29 functions), `c046-wave6` (+9).

## 2026-12-10 — names and re-homing `c040-names-rehome-r4` accepted (seq 36 — 3,191 functions / 435.2 KB live)

**Accepted:** seq 36 (`c040-names-rehome-r4`) is a readability checkpoint: no new functions, credit unchanged at **3,191 / 4,545 functions (`70.21%`) / 435,172 / 1,120,082 B (`38.85%`)**.
- **What landed:** 120 accepted units (125 functions, 13,912 B) moved from legacy folders to descriptive `src/{sdk,hwr,engine,game}/<area>/` paths as byte-identical renames; +315 evidence-backed `[INFERENCE]` names and 6 renames of accepted names so each receiver type has one prefix. Across four rounds 59 proposed names were dropped, every one that sat on a NintendoWare or CTR-SDK internal among them; library code keeps address names or exact upstream names only.
- **Reviews & known issues:** `claude-c040r4-a` and `claude-c040r4-b` both `PASS_WITH_QUALIFICATIONS`, 0 blockers; names read against source 203 and 321, error rates 0/203 and 3/321 (prefix inconsistencies only). Open, no byte effect: two synthetic owner views (`SelectionOwner`, `ChoiceGridState`) still give one receiver a second prefix; twin `func_0010264c` unnamed (`docs/known-issues-c040-names-rehome-r4.md`, post-review corrections).
- **Readability:** rehomed `2,317 / 3,122` units (`74.22%`), descriptive filenames `76.52%`, semantic names `1,836 / 4,545` (`40.40%`).
- **Next:** `c042-snd-native-family-r2` (+12 functions), `c045-astra-wave-r2` (+29), `c046-wave6` (+9), all composed on this checkpoint.

## 2026-12-07 — header-drift re-ports `c041-drift-wave` accepted (seq 35 — 3,191 functions / 435.2 KB live)

**Accepted:** **3,191 / 4,545 functions (`70.21%`) / 435,172 / 1,120,082 B (`38.85%`)** through seq 35 (`c041-drift-wave`, `+24` brand-new functions / `+12,704 B`, `armlink5-inline-branchnop-v20` + `anonymous-string-records-v1`).
- **What landed:** 24 functions whose earlier matches only built against older headers, re-ported to today's types: scene setup and teardown steps (QuestionChoice, Kanji and Idiom dictionaries, exam, training), item pages, text formatting and masked screen slots; the retail two-parameter `TextBox::AllocStringBuffer` recorded as a difference from the pinned upstream; QuestionChoiceScene's prompt table, ExamScene's result-icon slots and the optional panel modelled to their proven sizes.
- **Reviews & known issues:** `claude-c041-a` and `claude-c041-b` both `PASS_WITH_QUALIFICATIONS`, 0 blockers. Open (no byte effect): the new text formatter type and the ExamScene icon slots still have other models elsewhere; fixed in the next functions checkpoint (`docs/known-issues-c041-drift-wave.md`, post-review corrections).
- **Readability:** rehomed `2,211 / 3,122` units (`70.82%`), descriptive filenames `73.25%`, semantic names `1,521 / 4,545` (`33.47%`).
- **Next:** `c040-names-rehome-r2` (368 names, 136 re-homes), `c042-snd-native-family`, `c045-astra-wave` (28 functions).

## 2026-12-07 — NintendoWare upstream names `c043-nw4c-names-r3` accepted (seq 34 — 3,167 functions / 422.5 KB live)

**Accepted:** **3,167 / 4,545 functions (`69.68%`) / 422,468 / 1,120,082 B (`37.72%`)** through seq 34 (`c043-nw4c-names-r3`, `+7` brand-new functions / `+656 B`, `armlink5-inline-branchnop-v20` + `anonymous-string-records-v1`).
- **What landed:** seven NintendoWare library functions written from the pinned public NintendoWare4Ctr sources (layout animation transforms, material animation, texture loading, file seeking, scene-environment reset, the sound data manager constructor) and 431 upstream names (388 functions by their exact mangled names, 43 vtables and data), identified from vtable slots, fingerprints of compiled upstream code and call structure, with every evidence line citing the upstream file and line. Named creditable functions rise from 25% to 33%.
- **Reviews & known issues:** r1 and r2 each failed one review on wrong names (two `DrawEnd` overloads in 7-slot retail vtables; a constructor that takes a parameter). r3 adds a full argument-register sweep of every name; `claude-c043r3-a` and `claude-c043r3-b` both `PASS_WITH_QUALIFICATIONS`, 0 wrong of 346 and 365 names checked. The image holds two copies of the font resource classes; the known issues list the older names on the other copy for correction (`docs/known-issues-c043-nw4c-names-r3.md`).
- **Readability:** rehomed `2,187 / 3,098` units (`70.59%`), descriptive filenames `73.05%`, semantic names `1,520 / 4,545` (`33.44%`).
- **Next:** `c041-drift-wave` (24 functions / 12.7 KB), `c040-names-rehome-r2` (368 names, 136 re-homes), `c042-snd-native-family` (the sound archive and bank readers native), `c045-astra-wave`.

## 2026-12-07 — small wave and port-derived names `c039-small-wave-names-r2` accepted (seq 33 — 3,160 functions / 421.8 KB live)

**Accepted:** **3,160 / 4,545 functions (`69.53%`) / 421,812 / 1,120,082 B (`37.66%`)** through seq 33 (`c039-small-wave-names-r2`, `+4` brand-new functions / `+604 B`, `armlink5-inline-branchnop-v20` + `anonymous-string-records-v1`).
- **What landed:** four small matches (an archive table-of-contents boot step, APT sleep disabling, a siken archive request, the dictionary choice collection); 148 function names, 145 of them established while building the native port (IPC command stubs checked against their command words, SVC wrappers, OS primitives, save and question-record accessors, handwriting capture, the answer check) and each re-verified against the image by both reviewers; 21 units re-homed to descriptive subsystem paths; the c038 review comments fixed.
- **Reviews & known issues:** the first round failed one review on the dictionary collection's object size (0x34 modelled, 0x40 used); r2 models the full object. `claude-c039r2-a` and `claude-c039r2-b` both `PASS_WITH_QUALIFICATIONS`, 0 blockers/majors. Open: the dictionary collection and `W11ControlScreen` describe one object twice; unify before its scene callers are credited (`docs/known-issues-c039-small-wave-names-r2.md`, post-review corrections).
- **Readability:** rehomed `2,180 / 3,091` units (`70.53%`), descriptive filenames `72.99%`, semantic names `1,132 / 4,545` (`24.91%`).
- **Next:** `c040-names-rehome` (about 420 more names and 159 re-homes), native adoption of the remaining sound-library and `LinkListImpl` providers, and ports of matches that only build against older headers.

## 2026-12-07 — wave 3 authors `c038-wave3-authors` accepted (seq 32 — 3,156 functions / 421.2 KB live)

**Accepted:** **3,156 / 4,545 functions (`69.44%`) / 421,208 / 1,120,082 B (`37.61%`)** through seq 32 (`c038-wave3-authors`, `+12` brand-new functions / `+3,952 B`, `armlink5-inline-branchnop-v20` + `anonymous-string-records-v1`).
- **What landed:** `UserSetupScene::onEnter` (2,444 B), native `nw::lyt::Pane::SetAnimationEnable`, sine/arctangent table helpers, an orthographic `Matrix44` builder and seven more; the input driver's service-coordinator contract fix; ExamScene's stage arrays and elapsed time modelled as fields; the save worker's read and write names corrected (proven from the file service's open modes and IPC commands); stale labels removed.
- **Reviews & known issues:** `claude-c038-a` and `claude-c038-b` both `PASS_WITH_QUALIFICATIONS`, 0 blockers/majors; their minor comment findings are answered in the "Post-review corrections" section of `docs/known-issues-c038-wave3-authors.md` and fixed in the next checkpoint.
- **Readability:** rehomed `2,172 / 3,087` units (`70.36%`), descriptive filenames `72.79%`, semantic names `1,002 / 4,545` (`22.05%`).
- **Next:** `c039-small-wave-names` (four small matches plus 145 names harvested from the port work and 21 file re-homes).

## 2026-12-07 — native sound providers `c037-snd-native-providers-r2` accepted (seq 31 — 3,144 functions / 417.3 KB live)

**Accepted:** **3,144 / 4,545 functions (`69.17%`) / 417,256 / 1,120,082 B (`37.25%`)** through seq 31 (`c037-snd-native-providers-r2`, `+2` brand-new functions / `+448 B`, `armlink5-inline-branchnop-v20` + `anonymous-string-records-v1`).
- **What landed:** 16 accepted C views of `nw::snd` and `nn::os` providers are now native C++ at subsystem paths (13 derived from the pinned NintendoWare4Ctr sources with dated retail differences, the rest written for the project), retiring 15 C files and three C struct views. This unlocks native sound matches: `ExternalSoundPlayer::GetLowestPrioritySound` and `SoundArchiveLoader::LoadIndividualWave` (released from a held contract).
- **Reviews & known issues:** the first round (`c037-snd-native-providers`) failed one review for citing an upstream file that does not exist; r2 cites only the header declaration. `claude-c037r2-a` and `claude-c037r2-b` both `PASS_WITH_QUALIFICATIONS`, 0 blockers/majors; their minor documentation findings are answered in the "Post-review corrections" section of `docs/known-issues-c037-snd-native-providers-r2.md`.
- **Readability:** rehomed `2,163 / 3,078` units (`70.27%`), descriptive filenames `72.71%`, semantic names `1,001 / 4,545` (`22.02%`).
- **Next:** `c038-wave3-authors` (fresh matches incl. `UserSetupScene::onEnter`, save-worker name corrections, seq 29 minor fixes), then a wave of small near-miss matches and a names checkpoint fed by the port's findings.

## 2026-12-07 — wave 2 authors `c036-wave2-authors` accepted (seq 30 — 3,142 functions / 416.8 KB live)

**Accepted:** **3,142 / 4,545 functions (`69.13%`) / 416,808 / 1,120,082 B (`37.21%`)** through seq 30 (`c036-wave2-authors`, `+8` brand-new functions / `+4,404 B`, `armlink5-inline-branchnop-v20` + `anonymous-string-records-v1`).
- **What landed:** the first functions authored in this Claude-integrator period: `NameEditScene::onEnter` (2,296 B) and `onUpdate`, `TrainingScene::onInit`, the question-handwriting refresh step, native `nw::snd::WaveArchiveFileReader::InitializeFileTable`, the memory-block arena unlink, user-select slot assets, and the AM list-DLC-ticket-infos IPC wrapper.
- **Reviews & known issues:** `claude-c036-a` and `claude-c036-b` both `PASS_WITH_QUALIFICATIONS`, 0 blockers/majors; their minor documentation findings are answered in the "Post-review corrections" section of `docs/known-issues-c036-wave2-authors.md`.
- **Readability:** rehomed `2,157 / 3,075` units (`70.15%`), descriptive filenames `72.62%`, semantic names `985 / 4,545` (`21.67%`).
- **Next:** `c037-snd-native-providers` (12 accepted C `nw::snd`/`nn::os` providers rewritten as native C++, unlocking blocked sound functions) and `c038-wave3-authors` (fresh matches incl. `UserSetupScene::onEnter`, save-worker name corrections, seq 29 minor fixes).

## 2026-12-07 — stockpile wave 1 `c035-stockpile-wave1-r2` accepted (seq 29 — 3,134 functions / 412.4 KB live); gates v1.23 adopted

**Accepted:** **3,134 / 4,545 functions (`68.95%`) / 412,404 / 1,120,082 B (`36.82%`)** through seq 29 (`c035-stockpile-wave1-r2`, `+34` brand-new functions / `+9,880 B`, 2 moves, byte-identical `code.bin` and ExeFS `.code`, `armlink5-inline-branchnop-v20` + `anonymous-string-records-v1`).
- **What landed:** 8 native NW4C lyt/gfx C++ functions (`c033` packet, revised after `claude-c033-a` FAIL on `TextureInfo::m_Format` width: now `u8` + explicit padding), 6 deferred-contract functions (`c034` packet: slot-typed show-pos functions, ECD copy buffer/worker with the two-argument `func_00192c20` decoder, audio loader thread with one typed `ThreadStartOps`/`ThreadStartContext` and new `include/game/thread_start.h`, APT static init with `WaitableHandle`), 20 game/engine functions (`c032` packet), and the review fixes from the failed `c035-stockpile-wave1` round (kernel handles typed `CtrHandle` in `memory_arena.h`, `ExamScene::onSubUpdate` credited as the native virtual member, `func_001f2b04` withdrawn pending native `nw::snd` provider adoption, `W11jVisualNode::scale[2]`, typed `W6DisplayCollection` destructor registration).
- **Reviews & known issues:** `claude-c035r2-a` and `claude-c035r2-b` both `PASS_WITH_QUALIFICATIONS` with 0 blockers/majors (single-family Anthropic review under `docs/rulings/2026-12-07-claude-opus-subagents.md`; the c032/c034 packets were authored by OpenAI-family workers). Known issues: `docs/known-issues-c035-stockpile-wave1-r2.md`. Open minors for a follow-up: ExamScene `stages[7]` spans a second stage array (+0xa0..+0xa8) and a float (+0xac); `nn::math::Clamp` inline placement in `func_0019576c` is output-shaping; one `ORIGINAL BUG:` claim in `func_001bbc50` is unreachable.
- **Gates v1.23 adopted** (`armlink5-inline-branchnop-v21`: frame-proven `BX rN` tail exits and switch-index extensions; sealed PASS by `claude-v21-a`/`claude-v21-b` at r3; Main full suite 1,249 tests / 0 failed modules). It resolves the R1 call-ABI CFG for 260 more catalogue functions; future checkpoints may select it.
- **Readability:** rehomed `2,148 / 3,066` units (`70.06%`), descriptive filenames `72.54%`, semantic names `984 / 4,545` (`21.65%`).
- **Port:** the owner ruled the post-decomp direction (`docs/rulings/2026-12-07-port-static-recomp-surface-api.md`): static recompilation in Rust, Windows/Surface first, single-screen layouts, learning-hub API. The port repository (local) already boots the user's dump in its reference interpreter to the first GSP frame.
- **Next:** `c036-wave2-authors` (8 functions / 4,404 B, packaged on top of seq 29), then the `nw::snd` native provider adoption checkpoint, then fresh author matches.

## 2026-12-07 — Phase 2 wave 4 HWR/SDK/audio `c031-wave4-hwr-misc-r3` accepted (seq 28 — 3,100 functions / 402.5 KB live)

**Accepted:** **3,100 / 4,545 functions (`68.21%`) / 402,524 / 1,120,082 B (`35.94%`)** through seq 28 (`c031-wave4-hwr-misc-r3`, `+7` brand-new functions / `+2,444 B`, byte-identical `code.bin` and ExeFS `.code`, `armlink5-inline-branchnop-v20` + `anonymous-string-records-v1`, Gates v1.22).
- **What landed in seq 28 (`c031-wave4-hwr-misc-r3`):**
  - **PUX HWR 2.0.1 unblock (`+4` fns / `+1,832 B`):** `func_0014db64`, `func_00156f74`, `func_0015c9a4`, `func_0017d214`; retired overlapping `struct HwrContext` completely onto 20 non-overlapping `.data` globals (`0x00243834..0x0024385f`) in `src/hwr/hwr_collect_candidates.c`, retired `src/wave17/func_00156f04.c`, unified `bss_004bfd0c` as `struct HwrPoint[128]`, made `struct HwrStroke` C/C++-uniform (`points[256]`), and updated `g_hwr_context` in `config/names.json`.
  - **APT / OS / Audio (`+3` fns / `+612 B`):** `func_00146590` (`src/sdk/apt/apt_register_callback_node.cpp`), `func_00106f00` (`src/sdk/os/os_setup_device_memory_and_heap.c`), and `func_0012d1d8` (`src/engine/audio/audio_manager_release_tags.c`, unifying `TaskRuntime::tags[64]` in `include/game/task_runtime.h`).
  - **Reviews & known issues:** Both independent blind reviews passed with `0` blockers, `0` majors, and `0` minors (`codex-c031-r3-a` & `codex-c031-r3-b`, `PASS_WITH_QUALIFICATIONS`). Known issues: `docs/known-issues-c031-wave4-hwr-misc-r3.md`.
- **Progress summary for seq 21–27 (since seq 20 at `2,883` fns / `338,704 B` = `30.24%`):**
  - **seq 21 (`c021-pkg2-bound-display-contracts-r5`, 2026-12-06):** `2,883 / 4,545` (`63.43%`), `338,704 B` (`30.24%`) — `BoundDisplayObject` contract unification (`v6 + L1`).
  - **seq 22 (`c022-zero-header-wave1-r3`, 2026-12-06):** `2,932 / 4,545` (`64.51%`), `348,808 B` (`31.14%`) — `+49` fns / `+10,104 B` (`v6 + L1`).
  - **seq 23 (`c023-zero-header-wave2-r5`, 2026-12-06):** `2,943 / 4,545` (`64.75%`), `349,980 B` (`31.25%`) — `+11` fns / `+1,172 B` (`v6 + L1`).
  - **seq 24 (`c025-w4-zero-hdr-r4`, 2026-12-06):** `2,956 / 4,545` (`65.04%`), `352,108 B` (`31.44%`) — `+13` fns / `+2,128 B` (`v6 + L1`).
  - **seq 25 (`c027-atomic-scene-v20-r6`, 2026-12-07):** `2,974 / 4,545` (`65.43%`), `355,740 B` (`31.76%`) — `+18` fns / `+3,632 B`, first live adoption of `armlink5-inline-branchnop-v20` (`21/21` U1 destructors).
  - **seq 26 (`c028-pkg5-scene-controllers-r5`, 2026-12-07):** `3,053 / 4,545` (`67.17%`), `380,652 B` (`33.98%`) — `+79` fns / `+24,912 B` (crossed 3,000 functions live).
  - **seq 27 (`c029-deliv-b-v20-r15`, 2026-12-07):** `3,093 / 4,545` (`68.05%`), `400,080 B` (`35.72%`) — `+40` fns / `+19,428 B` (crossed 400 KB live; retired synthetic `DisplayPaneBase`/`DisplaySurface`/`MaterialVTable`/C `Material`/`RegionHeap`/`PromptGuard`/`ControllerGuard`, unified `DisplayPaneLink::pane` onto `nw::lyt::TextBox *`, `Material` onto `nw::lyt::Material`, and `HeapStorage::heap` onto `nw::ut::FrameHeap *`, adapting `include/nw/lyt/{lyt_Common,lyt_Pane,lyt_TextBox}.h` to NW4C 3.7.5).
  - **Deferred pure-rehome audit (`c030-phase1-rehome`..`r6`):** Retained immutable prepare/review audit trail in `accept/c030-phase1-rehome*`; moves reverted cleanly back to Seq 27 paths before Seq 28 so legacy C-vs-NW4C-C++ shadow-type, partially opaque `*VTable`, and static-destructor contracts can be reconciled in dedicated cleanup passes.
- **Readability metrics (`tools/readability_report.py` at seq 28):**
  - Rehomed into `src/{sdk,nw4c,hwr,engine,game}/`: **2,116 / 3,031 units (`69.81%`)** (`2,179` functions / `328,016 B`).
  - Descriptive filenames: **2,189 / 3,031 units (`72.22%`)**.
  - Semantic names (creditable): **972 / 4,545 (`21.39%`)** (`859 / 3,100` matched = `27.71%`; `15/199` non-C; `190` data/BSS; `config/names.json` = `1,433` entries); `8` subsystem doc pages.
- **Next:** Reconcile and land the remaining unpackaged/deferred Phase 2 stockpile (`103` deduplicated functions / `33,596 B` across `harvest-packager-c022`, `nw4c-gh-rebased`, deferred `c029`/`c031` items, and `fresh-*` workers), continue Phase 2 matching toward 100%, and land legacy C++/NW4C Phase 1 rehoming alongside type/header cleanup.

## 2026-12-06 — Phase 1+2 `r008` descriptors + `func_001f59b8` `c020-parta-r008-f1f59b8-r2` accepted (seq 20)

**Accepted:** **2,883 / 4,545 functions (`63.43%`) / 338,704 / 1,120,082 B (`30.24%`)** through seq 20 (`c020-parta-r008-f1f59b8-r2`, `+2` brand-new functions / `+9,196 B` = `+0.82%` + `47` moves rehoming `116.9 KB`, byte-identical `code.bin` and ExeFS `.code`, `armlink5-inline-branchnop-v6` + `anonymous-string-records-v1`, Gates v1.22).
- **What landed:** **2** newly matched C++ units (`func_001f59b8` `9,156 B` `src/game/dialog_descriptor_tables_init.cpp` + `func_00164b7c` `40 B` `src/engine/layout/resource_descriptor_default_ctor.cpp`), **47** moves (`42` `r008` game descriptor TUs `116,916 B` into `src/game/*/descriptors_*.cpp`, `4` `.c -> .cpp` native constructor/allocator conversions, `1` semantic rehome `src/game/common/list_controller_select.cpp`), **7** revised existing units, **6** revised headers (`item_pages.h`, `property_descriptor.h`, `resource_descriptors.h`, `runtime.h`, `screen.h`, `text_choices.h`), and `-2/+11` net `+9` `[INFERENCE]` entries in `config/names.json` (`1,244` total).
- **Readability metrics (`tools/readability_report.py`):**
  - Rehomed into `src/{sdk,nw4c,hwr,engine,game}/`: **1,829 / 2,806 units (65.18%)** (`1,896` functions / **`260,444 B`**, up from `134,152 B`).
  - Descriptive filenames: **1,902 / 2,806 units (67.78%)**.
  - Semantic names (creditable): **919 / 4,545 (20.22%)** (`738 / 2,883` matched = `25.60%`; `15/199` non-C; `168` data/BSS; `config/names.json` = `1,244` entries).
- **Reviews & known issues:** Both independent cross-family reviewers passed with `0` blockers and `0` majors (`claude-c020-r2` `PASS_WITH_QUALIFICATIONS`, `codex-c020-r2` `PASS_WITH_QUALIFICATIONS` with `0` blockers / `0` majors / `0` minors). Known issues published in `docs/known-issues-c020-parta-r008-f1f59b8-r2.md`.
- **Next:** Land `pkg2`–`pkg5` (`c021`–`c024`, `+97` fns / `+28,544 B` + `63` moves + `21/21` U1 destructors under `v20 + L1` → `32.79%`), followed by zero-header harvest packages (`pkg1_pure_c_big` + `pkg3_clean_cpp` `+7,160 B` → `33.43%`) and Wave-2 harvest packages (`+30+ KB`).

## 2026-12-06 — Phase 2 core unlock `c019-unlock-excluded-core-r6` accepted (seq 19)

**Accepted:** **2,881 / 4,545 functions (`63.39%`) / 329,508 / 1,120,082 B (`29.42%`)** through seq 19 (`c019-unlock-excluded-core-r6`, `+25` brand-new functions / `+14,092 B` = `+1.26%`, byte-identical `code.bin` and ExeFS `.code`, `armlink5-inline-branchnop-v6` + `anonymous-string-records-v1`, Gates v1.22).
- **What landed:** **25** brand-new Phase 2 units (**20 pure-C** `13,036 B`, incl. `6,720 B` `func_0010e888` and `9` unified PUX HWR 2.0.1 units `4,068 B`; **5 C++** `1,056 B`, incl. `nw::snd::FxReverb::FxReverb()` `0x001d2790`), **1** zero-credit companion helper (`src/models/func_001e6df8/item_page_limit.c`), **33** updated existing callers/HWR/R1 units (`30` C, `3` C++), **19** orthogonal headers (`17` modified + `2` new: `sound_base_state.h`, `widget_slots.h`; retiring overlapping HWR globals `bss_004e1dfc`/`bss_004e2e8a`/`bss_004e3004`, retiring `W8EntryList`/`SelectionAction` onto canonical `ItemPageSet`, naming `NotificationGradeSummary`, and typing `GraphicsTransferCommand.final` union + `CfgServiceDescriptor`), **4** added `FxReverb` `[INFERENCE]` names in `config/names.json`, and **4** discharged held-contract residue entries (`func_00141c74`, `func_001f1750`, `func_001f17a8`, `func_0015e5d4`).
- **Readability metrics (`tools/readability_report.py`):**
  - Rehomed into `src/{sdk,nw4c,hwr,engine,game}/`: **1,784 / 2,804 units (63.62%)** (`1,851` functions / `134,152 B`).
  - Descriptive filenames: **1,857 / 2,804 units (66.23%)**.
  - Semantic names (creditable): **916 / 4,545 (20.15%)** (`735 / 2,881` matched = `25.51%`; `15/199` non-C; `165` data/BSS; `config/names.json` = `1,235` entries).
- **Reviews & known issues:** Both independent cross-family reviewers passed with `0` blockers and `0` majors (`claude-c019-r6` `PASS_WITH_QUALIFICATIONS`, `codex-c019-r6` `PASS_WITH_QUALIFICATIONS` with `0` blockers / `0` majors / `0` minors). Known issues published in `docs/known-issues-c019-unlock-excluded-core-r6.md`.
- **Next:** Land Codex-sized `r003` scene/descriptor sequence (`pkg1_partA_plus_f1f59b8` `+9,196 B` + `47` moves → `30.24%`; `pkg2`–`pkg5` `+28,544 B` + `63` moves + `21/21` U1 destructors under `v20 + L1` → `32.79%`), followed by zero-header harvest packages (`pkg1_pure_c_big` + `pkg3_clean_cpp` `+7,160 B` + Wave-2 `+30+ KB`).

## 2026-12-06 — Phase 2 zero-header harvest `c018-zero-header-mega-harvest-r8` accepted (seq 18)

**Accepted:** **2,856 / 4,545 functions (`62.84%`) / 315,416 / 1,120,082 B (`28.16%`)** through seq 18 (`c018-zero-header-mega-harvest-r8`, `+24` brand-new functions / `+4,680 B`, byte-identical `code.bin` and ExeFS `.code`, `armlink5-inline-branchnop-v6` + `anonymous-string-records-v1`, Gates v1.22).
- **What landed:** **24** brand-new Phase 2 units (**19 pure-C** `3,156 B`, **5 C++** `1,524 B`), with **0 revised existing units**, **0 edits to `include/`**, **0 moves**, **1** new R1 caller (`func_001dfcb0`, reusing accepted `r41279_item_category`), **1** added `[INFERENCE]` name (`_ZNK2nw3snd8internal8BankFile13InfoBlockBody13GetInstrumentEi`), and **8** discharged held-contract residue entries (`func_00135f1c`, `func_00140c98`, `func_001472a4`, `func_00170e58`, `func_00183758`, `func_001af258`, `func_001d2f90`, `func_001d9ca0`).
- **Readability metrics (`tools/readability_report.py`):**
  - Rehomed into `src/{sdk,nw4c,hwr,engine,game}/`: **1,759 / 2,778 units (63.32%)** (`1,826` functions / `120,060 B`).
  - Descriptive filenames: **1,831 / 2,778 units (65.91%)**.
  - Semantic names (creditable): **915 / 4,545 (20.13%)** (`728 / 2,856` matched = `25.49%`; `15/199` non-C; `163` data/BSS; `config/names.json` = `1,231` entries).
- **Reviews & known issues:** Both independent cross-family reviewers passed with `0` blockers (`claude-c018-r8` `PASS_WITH_QUALIFICATIONS`, `codex-c018-r8` `PASS_WITH_QUALIFICATIONS` with `0` blockers / `0` majors). Known issues published in `docs/known-issues-c018-zero-header-mega-harvest-r8.md`.
- **Next:** Land Seq 19 (`c019-unlock-excluded-overlay`, `+29` fns / `+15,068 B`), Seq 20 (`r003a-r008-descriptors`, `47` moves + `+1` fn), Seq 21 (`r003b-scenes-native-cpp`, `+97` fns / `+28,544 B` under `v20`), Seq 22 (`c022-zero-header-wave2` from `D7`/`D8`/`D9`/`D10`/`D11`/`D12`/`D13`), and Seq 23 (`r005-nw4c-gpu-heap`).

## 2026-12-05 — Gates v1.22 adopted (`armlink5-inline-branchnop-v20`, between seq 17 and seq 18)

**Adopted:** Gates **v1.22** on top of frozen v1.20, admitting opt-in **`armlink5-inline-branchnop-v20`** between finalized seq 17 (`r002-rehome-c-clean-r4`, `9db0a283f`) and seq 18 (no active in-flight checkpoint changed; historical selections/receipts preserved; `armlink5-inline-branchnop-v19` retired and never adopted; defaults remain `v2`/`none`).
- **Why needed:** Whole-repository `tools/build.py` under `v18` failed on identical unreferenced zero-size DWARF group-member symbols (`__ARM_grp_.debug_frame$__ARM_common_memcpy4_5`, `STB_GLOBAL STT_OBJECT STV_HIDDEN`) emitted by ARMCC 4.1 and ARMCC 5.04 in non-allocated `.debug_frame` members of the `__ARM_common_memcpy4_5` `GRP_COMDAT` group across `src/checkpoint11/func_001c7fa0.cpp` (`game`), `src/nw4c/snd_WaveSoundFileReader.cpp` (`middleware`), and `src/retries/func_001f2700.c` (`sdk`).
- **Seals & verification at `51a18362a`:**
  - `claude-v20-r6` (`anthropic`): **PASS** (`scratch/review/linker-v20-r6/claude/SEAL.json`, 0 blockers / 0 majors / 0 minors).
  - `codex-v20-r6` (`openai`): **PASS_WITH_QUALIFICATIONS** (`scratch/review/linker-v20-r6/codex/SEAL.json`, 0 blockers / 0 majors / 1 minor qualification: read the checklist predicate under the normative G4 named global/weak duplicate scope).
  - Main's integrated full suite on `51a18362a`: **`1,214 tests, 1 skipped, 0 failed modules`** (`tools/test_suite.py`), including fresh uncached ARMCC 4.1 + 5.04 carrier regression and ELF-normalized `build.py` e2e checks.
- **Next:** Stage, prepare, review, finalize, and push Seq 18 (`r003-wave-a-and-r008-r2`, `+101` fns / `+31,404 B`), Seq 19 (`c019-zero-header-mega-harvest`, `+33` fns / `+6,096 B`), Seq 20 (`c020-unlock-excluded-overlay`, `+31` fns / `+15,540 B`), and Seq 21 (`r005-nw4c-gpu-heap`, `+41` fns / `+7,328 B`).

## 2026-12-05 — Readability mega-rehome `r002-rehome-c-clean-r4` accepted (seq 17)

**Accepted:** 2,832 functions / 310,736 B (seq 17: `r002-rehome-c-clean-r4`, pure readability mega-rehome, byte-identical `code.bin` and ExeFS `.code`). Denominator **v16** (history v13): 4,545 creditable functions / 1,120,082 B (`27.74%`).
- **What landed:** Verbatim (`git R100`, 0 source-byte edits, 0 header edits) rehoming of **1,651 pure `.c` units (1,679 functions)** from legacy staging folders into `src/{sdk,nw4c,hwr,engine,game}/` with full base provenance/qualification metadata preserved, plus **673 `[INFERENCE]`-labeled semantic names** in `config/names.json` (`1,230` entries total).
- **Readability metrics (`tools/readability_report.py`):**
  - Rehomed into `src/{sdk,nw4c,hwr,engine,game}/`: **1,735 / 2,754 units (63.00%)** (`1,802` functions / `115,380 B`).
  - Descriptive filenames: **1,807 / 2,754 units (65.61%)**.
  - Semantic names (creditable): **914 / 4,545 (20.11%)** (`724 / 2,832` matched = `25.56%`; `15/199` non-C; `163` data/BSS).
- **Reviews & known issues:** Both independent cross-family reviewers passed with `0` blockers and `0` majors (`claude-r002-c-clean-r4` `PASS_WITH_QUALIFICATIONS`, `codex-r002-c-clean-r4b` `PASS_WITH_QUALIFICATIONS`). Known issues published in `docs/known-issues-r002-rehome-c-clean-r4.md` (124 ARMCC extensions, 14 `inline_nop` callers, 17 counted-loop codegen shapes).
- **Next:** Land combined Phase 1+2 contract remediation & held-function unlock checkpoints (`r003-wave-a-and-r008`, `r004-wave-b-scenes`, `r005-wave-gh-gpu-heap`, `r006-nw4c-cutover`, plus near-miss & `never_matched` sweeps) and rehome remaining C++ / flagged units.

## 2026-12-05 — Readability Phase 1 started; `r001-scene-dispatch-r2` accepted (seq 16)

**Accepted:** 2,832 functions / 310,736 B (seq 16: `r001-scene-dispatch-r2`, pure readability round, byte-identical `code.bin` and ExeFS `.code`). Denominator **v16** (history v13): 4,545 creditable functions / 1,120,082 B (**27.74%**). Gates **v1.20**.

- **Readability infrastructure:** added CI-safe `tools/readability_report.py` (`tests/test_readability.py`), `docs/SUBSYSTEMS.md`, `docs/SUBSYSTEM_CITATIONS.md`, and 8 subsystem pages in `docs/subsystems/`. Parallelized `tools/interfaces.py` and `tools/argcheck.py` C auditing (12–13x speedup, exact output parity verified).
- **`r001-scene-dispatch` → `r001-scene-dispatch-r2`:** added 114 evidence-backed entries to `config/names.json` (total 557; 330/4,545 creditable functions semantically named, 7.26%) and rehomed the 4 core C scene-dispatch helpers (`Scene_Select`, `Scene_ClearDisplayLayers`, `Scene_ResetDisplayLayers`, `Scene_SetScreenSelection`) into `src/engine/scene/`.
- The initial `r001-scene-dispatch` round received `PASS_WITH_QUALIFICATIONS` from `claude-r001` (`anthropic`) and `FAIL` from `codex-r001` (`openai`) citing `F01` (manual-vtable `SceneObject` signature mismatch on the 42 scene lifecycle wrappers) and `F02`–`F05` (pre-existing unchanged R1 callers reopened solely because `include/engine/scene.h` touched `revised_headers`). `r001-scene-dispatch-r2` remediated by withdrawing `include/engine/scene.h` and the 42 `SceneObject` wrappers pending dedicated `SceneBase` / R1 contract remediation; both cross-family reviews passed (`claude-r001-r2` `PASS`, `codex-r001-r2` `PASS_WITH_QUALIFICATIONS`, 0 blocking findings). Known issues: `docs/known-issues-r001.md`.
- **Next:** execute pure file-rehoming readability rounds `r002-nw4c` through `r012` (`revised_headers == []`), then land the `F01`–`F05` / Phase 1 semantic header unification pass, followed by Phase 2 matching toward 100%.

## 2026-10-26 — Final accounting: every creditable function is accounted for

**Denominator v16** (history v13): 4,545 creditable functions / 1,120,082 B. Gates **v1.20**.

| Disposition | Functions | Bytes | Authority |
|---|---:|---:|---|
| Accepted as matching C/C++, finalized checkpoints seq 1–15 | 2,832 | 310,736 | `config/matches.json`, `docs/progress-history.jsonl`, `accept/*/finalize.json` |
| Residue, escalation ladder exhausted, best residual within the 32 B permuter bound (`near_miss_exhausted`) | 440 | 90,632 | `docs/RESIDUE-TABLE.md` |
| Residue, escalation ladder exhausted, never matched (`never_matched_exhausted`) | 803 | 613,892 | `docs/RESIDUE-TABLE.md` |
| Residue by explicit user ruling (`ruled_residue`) | 470 | 104,822 | the rulings below; `docs/RESIDUE-TABLE.md` |
| **Total** | **4,545** | **1,120,082** | |

Non-C code is outside the creditable denominator: library, runtime and assembly functions, and data. It is classified by the reviewed catalogue revisions, the latest being v16 (`docs/catalogue/REVIEW-v16.md`).

- **Escalation ladder.** Every exhausted row records the four steps of the census or its verified supplements:
  1. the retry pool;
  2. a fresh author;
  3. a whole-translation-unit rewrite;
  4. the permuter.

  Step 4 is dispositioned by a completed search, an explicit current-extent adapter refusal, or a best residual above the frozen 32 B bound (sweeps 11–13: 164 rows, no new matches).

  Post-ladder revisits (223 functions) found 5 more exact matches. func_00122680 was accepted in c015. The 4 FixedSizeArray matches were withdrawn in c016-r2 (F01) and are ruled residue.
- **Rulings behind the 470 ruled-residue functions:**
  - `docs/rulings/2026-10-25-thumb-runtime-residue.md` and `.json`: 9 Thumb runtime functions (362 B) that the ARM Compiler 4.1 libraries do not prove.
  - `docs/rulings/2026-10-25-held-contract-residue.md` and `.json`: 461 functions (104,460 B) whose bodies match but whose source contracts cannot be reconciled with the accepted code under the standing rules.
- **Complete per-function table:** `docs/RESIDUE-TABLE.md`. It is generated by `tools/residue.py` revision 17, input manifest sha256 `56785d6d…`, and gives every residue function's class, residual band, blockers and evidence pointers.

### Catalogue unknown bytes and anomaly

There are **98 B in 10 ranges** and **1 anomaly**. Under `docs/rulings/2026-10-25-unresolved-bytes-and-thumb.md`, they are resolved by being documented as irreducible; no bytes are credited or reclassified. The anomaly describes bytes already counted in R07.

| Interval / anomaly | Size (B) | Evidence | Reason |
|---|---:|---|---|
| R01 `[0x00100020, 0x00100024)` | 4 | `research/catalogue_v15_unknowns.json#/intervals/0` | Code-shaped branch to an existing assembly owner. No incoming edge or pointer names the gap, and no section proves its ownership. |
| R02 `[0x0010012e, 0x0010015e)` | 48 | `#/intervals/1` | Two-function candidate from arm_exceptions_mem.o. The initializer's named identity and its allocator contract are unauthenticated. |
| R04 `[0x00100942, 0x00100944)` | 2 | `#/intervals/3` | Possible fill, but the _printf_char.o predecessor keeps its refused weak-import field at +14. |
| R05 `[0x00100b26, 0x00100b28)` | 2 | `#/intervals/4` | Possible fill, but the _printf_wchar.o predecessor keeps its refused weak-import field at +14. |
| R06 `[0x00100d70, 0x00100d74)` | 4 | `#/intervals/5` | Return-shaped fragment with no incoming edge or covering section. It is already aligned, so the padding rule doesn't apply. |
| R07 `[0x0010d3a8, 0x0010d3b0)` | 8 | `#/intervals/6` | Sparse continuation inside owner 0010d2b8, with no incoming edge or matched owning section. |
| R08 `[0x001415b4, 0x001415b8)` | 4 | `#/intervals/7` | Return-shaped fragment. The adjacent complete sections exclude it, and no entry witness exists. |
| R09 `[0x001a00b4, 0x001a00b8)` | 4 | `#/intervals/8` | Candidate rt_ctype_table.o data field. Its getter/context identity is unauthenticated. |
| R10 `[0x001c7748, 0x001c775c)` | 20 | `#/intervals/9` | Code/data candidate. A data word names its start, but there is no proof of entry and extent. |
| R11 `[0x001cd2e6, 0x001cd2e8)` | 2 | `#/intervals/10` | Data/placement tail with no declaration or bounded reference. |
| Anomaly at 0x0010d2b8: unexplained_function_bytes (overlaps R07) | 8 | `#/anomalies/0` | The same sparse continuation as R07, retained exactly. |

Each interval is detailed further in `docs/catalogue/REPORT-v15.md` (lines 85–96), carried unchanged into v16.

## 2026-10-26 (morning) — c016-r2 accepted (+5 functions)

**Accepted:** 2,832 functions / 310,736 B (seq 15: … c015, c016-r2). Denominator **v16** (history v13):
4,545 creditable functions / 1,120,082 B (**27.74%**). Gates **v1.20**.

- **c016-r2** adds 5 functions / 1,008 B:
  - ActivateContext (`func_001305c0`), with the FixedSizeArray inline buffer restored to 32-byte
    cache-line alignment; this corrects the SceneEnvironment/RenderContext layout and keeps every
    accepted user byte-identical;
  - the archive and polling contracts (`func_00117ad8`, `func_0011ef60`);
  - two receive/framebuffer functions (`func_001233d0`, `func_00190450`) on the exact `func_00191e18`
    ABI, proved from all six original call sites.

  Ten accepted units are revised byte-identically.
- The first round FAILED one review (F01): one cursor object had two type models. r2 withdrew the
  move and held 5 functions rather than reopen accepted union-punning bodies. Both r2 reviews pass
  with no findings. Known issues: `docs/known-issues-c016.md`.
- **Permuter sweeps 11, 12 and 13 are complete:** 164 rows, no new matches. Every creditable
  function's escalation ladder is now dispositioned.
- **Next:** final residue accounting under the user's rulings, then this file's residue section.

## 2026-10-26 — c015 accepted (+31 functions); held-contract residue ruling

**Accepted:** 2,827 functions / 309,728 B (seq 14: … c012-r6, c015). Denominator **v16** (history v13):
4,545 creditable functions / 1,120,082 B (**27.65%**). Gates **v1.20**.

- **c015** adds 31 functions / 4,720 B. Their sources:
  - 19 harvested author matches with canonical headers;
  - 7 from reconciled contract families;
  - 4 from small independent families;
  - 1 post-ladder revisit match.

  6 accepted units are revised byte-identically. Both reviews are PASS_WITH_QUALIFICATIONS with no findings.
  Known issues: `docs/known-issues-c015.md`.
- **User ruling** (`docs/rulings/2026-10-25-held-contract-residue.md`): functions whose bodies match but whose
  source contracts cannot be reconciled with the accepted code under the standing rules are
  **documented residue**.
  - At residue draft r15 that is 458 functions / 103,548 B.
  - 389 of them lack evidence (owner identities, ABIs, key-function owners) that no ruling could
    supply.
  - The offered relaxations were declined: equivalent callback casts, punning waivers, and a VFE
    null-vtable-cell linker model.
- **Reconciliation attempted before the ruling:**
  - contract waves W1 and W3 landed in c016; W2's ownership gate failed;
  - surveys of native classes and of the c012 holds;
  - scene/menu and font native-class migrations.
  - Real C++ member pointers and native font classes match in function code. The migrations stopped
    on unrecoverable key-function owners and null vtable cells, so they earned no new credit.
- **Residue table generator:** `ruled_residue` comes only from machine-readable ruling companions;
  review r4 failed on prose grants and r5 passed. Permuter sweeps 12 and 13 are ingested.
- **Post-ladder revisits:** FixedSizeArray alignment 4/37; blind 1/96; destructor-tail 0/36; new
  contracts 0/54. This confirms the exhausted classifications.
- **In progress:**
  - c016: about 10 new functions (FixedSizeArray alignment fix, waves W1 and W3, held fixes);
  - the last 17 permuter rows;
  - the final STATUS residue table.

## 2026-10-25 (late evening) — catalogue v16 adopted (`_ZdaPv`); 16 subagents

**Accepted:** 2,796 functions / 305,008 B (seq 13, unchanged). Denominator **v16** (history v13):
4,545 creditable functions / 1,120,082 B (**27.23%**). Gates **v1.20**.

- **Catalogue v16** classifies `func_0019e08c` (ARM, 12 B) as the C++ runtime library function
  `_ZdaPv` (operator delete[]).
  - Source: the ARM Compiler 4.1 b791 member `cpprt_4.l(array_del.o)`, byte-identical in b894.
  - Two native callers name it independently.
  - It is the one strict identity the 4.1 library sweep proved. The other 4.1 leads stay refused;
    see `scratch/integrator/library-sweep-41/REPORT-41.md`, which is private.
  - Review: `docs/catalogue/REVIEW-v16.md`, PASS_WITH_QUALIFICATIONS, no findings. Suite: 1,181
    tests, 1 skipped, 0 failed modules.
- **Concurrency raised to 16 subagents** (user, 2026-10-25).
- **W3 applet/request candidate:** `config/candidates/wave-w3.json` records 2 new functions /
  348 B and 3 revised accepted units, with no accepted-function moves. The original six-callsite
  receive ABI proves optional outputs, an aligned 64-bit timeout and full event results including
  `-1`; the accepted applet caller and its byte-storage sink retain their complete original bytes.
  All five new/revised units MATCH. Scoped interfaces exits 0 (one C++ unit remains explicitly
  unchecked by the mechanical type audit); whole-ledger interfaces is deferred to c016 integration
  in Main's heavy slot. These are branch-candidate results, not additional acceptance credit.
- **Scene dispatch unblocked without a ruling.** Genuine C++ virtual classes and member pointers
  match the scene dispatch code under the game profile: the generic consumer `func_001b7dac`
  matches 84/84 and two registrars match 180/180 and 192/192.
  - The 87 scene and dispatch functions become a native-class migration.
  - The explicit-table ruling remains the fallback.
- **Small held-contract families:** 3 of 25 were reconciled (4 functions), and they go into c015.
  The other 22 are held on unproven native class protocols, each with evidence; a survey is
  testing native class models for them.
- **Post-ladder revisit:** re-attempts of near misses within 16 B, using the new contracts. So far
  1 match (`func_00122680`) from 48 functions.
- **Open user question:** 9 Thumb runtime functions (362 B) that match no 4.1 library exactly.

## 2026-10-25 (evening) — catalogue v15 adopted; residue table generator landed

**Accepted:** 2,796 functions / 305,008 B (seq 13, unchanged). Denominator **v15** (history v12):
4,546 creditable functions / 1,120,094 B (**27.23%**, unchanged). Gates **v1.20**.

- **Catalogue v15** identifies the unknown range R03 (`001005fa`–`0010060a`, 16 B) as the Thumb
  library function `_snputc`, the callee of the image's `snprintf`.
  - Unresolved bytes fall from 114 B in 11 ranges to 98 B in 10.
  - The anomaly at `0x0010d2b8` stays documented.
  - Creditable totals are unchanged.
  - Review: `docs/catalogue/REVIEW-v15.md`, PASS_WITH_QUALIFICATIONS, no findings.
- **Residue table generator:** `tools/residue.py`, tested by `tests/test_residue.py`. Landed after
  three review rounds; r1 and r2 failed, r3 passed.
  - It puts every creditable function that is not accepted into exactly one evidence-backed
    residue class.
  - The final table goes in this file after the remaining checkpoints land.
- Full suite on the merged state: 1,164 tests, 1 skipped, 0 failed modules.

## 2026-10-25 — c012-r6 accepted (+26 functions); 4.1 libraries; three user rulings

**Accepted:** 2,796 functions / 305,008 B (seq 13: … c011-r11, c012-r6). Denominator **v14**:
4,546 creditable functions / 1,120,094 B (**27.23%**). Gates **v1.20**.

- **c012-r6** combines ctypes1 r4 (63 revised accepted units, typed callback providers) with
  c012 r4 (new functions and 31 accepted moves). It adds 26 functions / 3,988 B.
  - r5 failed both reviews: two scene member-callback initialisers and a native font reader
    called through mismatched provider types, and the merge deleted 43 unrelated evidence files.
    r6 holds those 3 functions and restores the files. Both reviews PASS_WITH_QUALIFICATIONS
    with no findings.
  - Before prepare, Main moved two caller declarations into shared headers, and an
    adjudication agent fixed one genuine pointer/value contract defect (`func_001543b8`).
- **User rulings** (docs/rulings/):
  - explicit typed dispatch tables are allowed, under conditions;
  - unresolved catalogue bytes are resolved by documenting them as residue;
  - the Thumb library candidates waited for the ARM Compiler 4.1 libraries;
  - the linker model will be extended to Thumb branch-to-NOP through a gate revision.
- **ARM Compiler 4.1 libraries** (builds 791 and 894, MD5-verified downloads from Arm) are now
  local. The strict sweep proves `_ZdaPv` (`func_0019e08c`).
  - Two printf helpers wait for the Thumb linker model (weak-undefined call resolution).
  - `snprintf` waits for catalogue v15, which proves its callee `_snputc`.
- **In progress:**
  - c015 (19+ new functions, plus held-contract reconciliation);
  - catalogue v15, in review (suite passes);
  - the linker v19 implementation (Thumb weak-undefined calls);
  - a migration design for the scene and menu dispatch tables (87 functions unlocked by the
    ruling, less 7 PMF functions that stay blocked);
  - the residue table generator, which passed review and lands next;
  - permuter sweeps 11 and 12.

## 2026-10-23 (night) — denominator v14 adopted; resumed with 2 subagents

**Accepted:** 2,770 functions / 301,020 B (seq 12, unchanged). Denominator **v14** (history v11):
4,546 creditable functions / 1,120,094 B (**26.88%**). Gates **v1.20**.

- **Catalogue v14** classifies 25 functions as non-C, so the creditable count drops by
  25 functions / 1,580 B. Their extents, entries and every accepted record are unchanged.
  - Vendor library, proven against the ARM Compiler 5.04/5.06 runtime archives: `_snputwc`,
    `strcat`, `wcsncpy`, `__cxa_guard_acquire` and `wcslen`.
  - Handwritten assembly: the 20-member NW4C `FastWordCopyAsm_*` family. Each member's operation
    trace matches the public macro expansion.
  - Review: r1 FAIL on one finding (tests pinned totals). r2 PASS_WITH_QUALIFICATIONS with no
    open findings, including a fresh regeneration byte-identical to the proposal
    (`docs/catalogue/REVIEW-v14-r1.md`, `REVIEW-v14-r2.md`). Full suite: 1,109 tests passing on
    the adopted tree.
  - Unknown bytes (114 B in 11 intervals) and the single anomaly are unchanged.
- **Resumed** at the user's request with a cap of **2 concurrent subagents**.
  - c012-r5 combines ctypes1 r4 and c012 r4, merged onto main with their conflicts resolved.
    About 29 new functions / 4.8 KB and 31 moves; closure re-proof in progress.
  - The residue generator (`residue-table` branch) now reads permuter sweep-11. The draft table
    `RESIDUE-r4` lists 115 functions still missing step 4, down from 162.

## 2026-10-23 (evening) — c011-r11 accepted (+88 functions); pipeline paused

**Accepted:** 2,770 functions / 301,020 B (seq 12: … c010-r8, c011-r11). Denominator **v13-r2**:
4,571 creditable functions / 1,121,674 B (**26.84%**). Gates **v1.20**.

- **c011-r11** adds 88 functions / 12,440 B, folding in the c013 and c014 intakes, with explicit
  linker v6 plus literal L1, 9 accepted moves and 32 revised accepted units. Review history:
  - r8 failed Main's whole-ledger interfaces gate: a `ChoiceController` ODR clash and 8 inline
    declaration items. r9 fixed them.
  - r10: both reviews FAIL despite exact bytes. The findings were a memcpy prefix overlay, a
    one-past-end table cast, a cast of byte storage to a typed workspace, and two overlapping
    externs modelling one packet.
  - r11 fixed the first three compliantly, migrating the accepted initializer `0014db18` to the
    canonical typed root, and held `001ce05c` (276 B). Both reviews PASS_WITH_QUALIFICATIONS
    with no findings.
  - Each r11 reviewer carried 149 of 157 rows forward from its own sealed r10 review, after
    re-proving the matches and confirming the sources and include closures were byte-identical.
    This cut review time about 45%.
  - 117 functions stay held and uncredited (`docs/known-issues-c011.md`).
- **Pipeline paused at the user's request** after this checkpoint. The concurrency cap was 4
  subagents, to conserve usage.
- **Ready next, in order** (detail in `docs/RESUME.md`):
  1. **Catalogue v14:** reclassifies 5 vendor-library functions (`_snputwc`, `strcat`, `wcsncpy`,
     `__cxa_guard_acquire`, `wcslen`) and the 20-function NW4C `FastWordCopyAsm_*` assembly family
     as non-C. That is −25 creditable functions / −1,580 B, with accepted records unchanged.
     The full suite passes (1,104 tests). The r1 review FAILed on one major finding: its new
     tests pin aggregate totals instead of testing behaviour. Its accounting, protection and
     metadata checks all pass, and its fresh assembly-trace and regeneration replay is still
     incomplete. Revision v14-r2 and a second review come next.
  2. **Combined checkpoint c012-r5:** ctypes1 r4 (pre-review PASS) plus c012 r4 (29 new functions
     / 4,856 B and 30 moves, with cmodels2 folded in). ctypes1 merges cleanly; c012 r4 conflicts
     in about 70 files and needs a merge pass.
  3. **c015:** about 57 harvested author matches.
- **Blocked on the user:**
  - The remaining Thumb C-library family (about 50 functions) does not match the local ARM
    Compiler 5.04/5.06 libraries. It needs the 4.1 runtime libraries or a ruling.
  - CM2-F01/F03 (scene vtable and member-callback contracts in accepted code) need a ruling on
    the vtable key-function pattern.

## 2026-10-23 (later) — c010-r8 accepted (+413 functions); gates v1.20 adopted

**Accepted:** 2,682 functions / 288,580 B (seq 11: … c009-r6, c010-r8). Denominator **v13-r2**:
4,571 creditable functions / 1,121,674 B (**25.73%**). Gates **v1.20** (adopted 5ea97031,
between checkpoints).

- **c010-r8** adds 413 functions / 39,208 B with explicit linker v6 plus literal L1. It took three
  review rounds:
  - r6: both reviews FAIL. Array-runtime callbacks, envelope object identity, a BasicSound slot,
    a base-wrapper downcast, a C call into a native member, and a non-adopting provider.
  - r7: one review FAIL. Three more array-runtime callbacks.
  - r8: closed the class with an exhaustive runtime-callback table (array runtime, atexit, thread
    entries, native-member slots). Both reviews PASS_WITH_QUALIFICATIONS with no findings.
  - 94 functions / 8,404 B stay deferred and uncredited (`docs/known-issues-c010.md`).
- **Inherited attention:** the table also found 48 definite callback type/role mismatches, 7 custom-family
  rows and 26 unmodeled rows on providers accepted in c001–c009. ctypes1 r2 fixes 32 of them
  exactly; the rest are held with reasons.
- **Gates v1.20 adopted (exact reviewed text):** linker model `armlink5-inline-branchnop-v18` adds U1,
  removal of an unused deleting destructor from a single directly compiled object, with complete
  COMDAT/section-group closure.
  - The implementation passed review after v11–v17 each failed one round. The exact gate text
    passed on its second round.
  - GATES.md is byte-identical to the approved text. LINKER.md is the approved text plus main's
    disjoint catalogue sections (`scratch/integrator/gates-v1.20-adoption-evidence.json`, private).
  - Integrated suite: 1,092 tests, 0 failed modules; `accept.py verify` binds all 11 checkpoints.
  - This unblocks cmodels2 and the native MenuScene destructor family. Each needs explicit v18
    selection and reopens its affected R1 callers.
- **Ready for gates, in order:**
  - c011-r8: 79 functions / 11,080 B, with c013's intake folded in. Pre-review running.
  - ctypes1 r2: 55 units and 18 headers revised, 1 new function. Pre-review running.
  - c014 intake: step-5c matches. Being integrated.
  - c012: 71 functions, needs re-derivation.
- **Escalation:**
  - Permuter sweep-10 finished: 1,000 attempts. Its one match used steering and was later
    re-found naturally.
  - New step 5c, a third author pass on the 615 unaccepted functions within 64 bytes, has
    154 batches. The first ~50 produced about 20 matches; many residuals are 1–6 bytes of
    register-role or scheduling difference.
  - 184 author matches remain uncollected because of contract holds. They feed the residue table.

## 2026-10-23 — c009-r6 accepted (+648 functions); denominator v13-r2 adopted

**Accepted:** 2,269 functions / 249,372 B (seq 10: … cmodels, c009-r6). Denominator **v13-r2**
(history v10): 4,571 creditable functions / 1,121,674 B (**22.23%**). Gates **v1.19**.

- **c009-r6** adds 648 functions / 53,464 B (waves 15–20, retries, solos) with explicit linker v6
  plus literal L1. It took six rounds: each independent review that failed found cross-unit callable
  contracts that disagreed with the original program. These were callback type erasure,
  resource-dispatch tables, scene vtables, a completed font table typing an existing static table,
  converter slots that needed `float(float)`, a queue callback that drops its cursor argument, and
  an unauthorized DisplayTarget vtable. Each was fixed where an exact fix existed; otherwise only
  the new function was deferred. 28 functions / 3,588 B stay deferred and uncredited. Both r6
  reviews PASS_WITH_QUALIFICATIONS with no findings (`docs/known-issues-c009-r2.md`).
- **Ready for gates, in order:**
  - c010-r6: 424 functions / 40,480 B. Pre-review fixes applied; a targeted re-check is running.
  - ctypes1 (composed type models): 190 revised functions and 2 new. Interfaces clean; pre-review
    running.
  - c011-r4: pre-review findings resolved by deferral.
  - c012: 71 new functions / 12,472 B.
- **Blocked:**
  - cmodels2: two accepted scene/PMF contract findings need the native scene family.
  - The native MenuScene destructor family needs linker model U1, now at v14 after four review
    rounds that each found one major issue and no blockers.
- **Denominator v13-r2** adopted after c009-r6 finalized:
  - 90 owners reclassified as vendor runtime library, plus 6 more assembly owners.
  - Unknown bytes 4,408 → 114; anomalies 37 → 1.
  - All 2,269 accepted functions keep identical extents.
  - v13 failed its first review (two fail-closed gaps in the generator's inputs); v13-r2 passed
    with no findings.
  - Details: `docs/catalogue/REPORT-v13-r2.md`, `REVIEW-v13-r1.md`, `REVIEW-v13-r2.md`.
- **Escalation:** the step-5b second pass continues, with 108 batches queued. The permuter sweep
  (≤32-byte residuals) has 127 rows left and has found one match, which needs a natural
  rewrite because the permuter's version uses steering.

## 2026-10-18 (later) — cmodels accepted (linker v6 + L1); linker model v8 adopted

**Accepted:** 1,621 functions / 195,908 B (seq 9: … c008-r3, cmodels). Denominator **v9-r2**:
4,624 creditable functions / 1,131,454 B (17.31%). Gates **v1.19**. CI green.

- **cmodels** (20 functions + 3 revised accepted units, 16 helper-only units): the first
  checkpoint selecting opt-in models, `armlink5-inline-branchnop-v6` plus L1 string-record
  placement. Both reviews PASS_WITH_QUALIFICATIONS, no findings (`docs/known-issues-cmodels.md`).
- **Linker models:** v4 (bounded switch tables, GATES v1.17) and v6 (entry aliases, v1.18) were
  adopted; v8 (v6 plus removal of a removed helper's own exception-index entry with its complete
  COMDAT group, v1.19) was adopted after v7 failed review. Default stays v2/none.
- **Escalation step 5 (near-miss finishing):** a fresh author diagnoses each unmatched function
  within a few bytes of the original and makes the smallest natural change; so far roughly one in
  six such functions matches. A residual-family study found validated idioms (typed storage
  accessors, genuine same-TU callee visibility, helper argument order) and precise negatives
  (VFP load writeback, exclusive-store status register).
- **Next:** c009 (~678 functions), c010 (~548), c011 and a v8-selected model checkpoint;
  catalogue v10-r4 (raw-SVC repair plus 12 more runtime-library owners) is in review.

## 2026-10-18 — c008-r3 accepted; denominator v9-r2; runtime libraries identified

**Accepted:** 1,601 functions / 185,952 B (seq 8: … c007, c008-r3). Denominator **v9-r2**: 4,624
creditable functions / 1,131,454 B (16.43%). Gates **v1.16**. CI green.

- **c008-r3** (waves 12–14, retries r302–r343, solos, idivmod: 434 functions + 29 revised units):
  c008 and c008-r2 each failed review on cross-unit callback/header contracts; r3 corrected the
  original service callback slots, the auxiliary audio callback and the notification list from the
  original consumers and passed both reviews with qualifications (`docs/known-issues-c008-r3.md`).
- **Denominator v9-r2:** reviewed boundary/initializer/veneer recovery and shared UTF-16 bounds;
  unknown bytes 7,724 → 4,408, anomalies 70 → 37 (`docs/catalogue/REPORT-v9-r2.md`). The v10
  revision (unknown 360 B, 10 anomalies) is in its third review round.
- **Runtime libraries:** the game's own toolchain build (Arm Compiler 5.04 update 2, build 82) was
  obtained under the user's license (local only). Whole-body relocation-masked comparison
  authenticates 36 of the 54 Thumb functions and 68 more owners as vendor runtime code, plus 87
  helper names; the classification goes through the next reviewed catalogue revision.
- **Next:** adopt the reviewed linker models v4 (bounded switch tables) and v6 (zero-size D2
  destructor aliases; v5 retired); c009 (679 functions) and c010 (438) are integrating, c011 has
  started; a dedicated checkpoint will credit model-qualified rows; the escalation ladder (fresh
  author → whole-TU rewrite → permuter) continues over ~1,550 unmatched functions.

## 2026-10-17 (late night) — c007 accepted: wave 11, SDK/middleware, NW4C library imports

**Accepted:** 1,167 functions / 73,388 B (seq 7: … c006-r3, c007). Denominator **v8**: 4,544
creditable functions / 1,129,400 B (6.50%). Gates **v1.13**. CI green.

- **c007** (297 functions + 33 revised accepted functions): wave 11, large batches L004–L012,
  CTR-SDK IPC wrappers (natural address-taking marshalling), ARMCC 4.1 `sdk`/`middleware`
  recoveries, and NintendoWare4Ctr library code adapted from the GPL-3.0 public decompilation
  (`THIRD_PARTY.md`). First prepare passed; both reviews PASS_WITH_QUALIFICATIONS
  (`docs/known-issues-c007.md`).
- **Next:** gate revisions v1.14–v1.16 (string-record placement L1, removed-inlined-callee linker
  model R1, accepted-function rehoming; each independently reviewed) land before c008; c008
  (waves 12–14 + retries, ~440 functions) is integrating; escalation batches (best attempt + diff)
  are re-authoring ~600 near misses; denominator v9 (runtime/library classification, boundary
  fixes, unknown bytes/anomalies) is being built.

## 2026-10-17 (night) — c006-r3 accepted; denominator v8; every function attempted

**Accepted:** 870 functions / 50,012 B (seq 6: … c005-r2, c006-r3). Denominator **v8**: 4,544
creditable functions / 1,129,400 B (4.43%). Gates **v1.13**. CI green.

- **c006-r3** (waves 8–10, L001–L003, SDK batches x01–x11: 381 functions + 10 revised units):
  c006 failed prepare on a broken test fixture; c006-r2 failed one review (one unit used private
  sound types that conflict with the canonical `AudioChannel`/`AudioSlot`); r3 fixed it, swept all
  88 C++ units against their canonical headers, and passed both reviews with qualifications
  (`docs/known-issues-c006-r3.md`).
- **Denominator v8:** compiler-runtime/kernel-stub classification under a stated evidence standard,
  recovered leading instructions, two more tail-call splits; first review failed (R01–R06),
  re-review passed with qualifications (`docs/catalogue/REPORT-v8.md`, `REVIEW-v8*.md`).
- **Bindings:** `__aeabi_ldivmod` and `__aeabi_idivmod` proven by whole-function matches.
- **Harness (opt-in, not yet gates):** removed-inlined-callee linker model (three reviews; last
  PASS_WITH_QUALIFICATIONS), anonymous string-record placement (review PASS_WITH_QUALIFICATIONS),
  accepted-function rehoming (in review); permuter fixes; full-suite rule before every prepare.
- **Authoring:** every creditable function has now had at least one attempt or is in flight.
  ~965 further author matches (~152 KB) await checkpoints c007 (320 functions, ready) and c008
  (integrating); ~850 mismatches enter the escalation steps (census in private scratch).
- **Rulings:** subagent fallback to Sonnet 5.5 on a Codex usage limit
  (`docs/rulings/2026-10-17-subagent-model-fallback.md`).

## 2026-10-17 (evening) — c005-r2 accepted; SDK/middleware compiler found; library reuse

**Accepted:** 489 functions / 19,288 B (seq 5: … c004-r3, c005-r2). Denominator **v7**: 4,557
creditable functions / 1,129,946 B (1.71%). Gates **v1.13**. CI green.

- **c005-r2** (waves 5–7, 190 functions + 34 revised units): c005 failed both reviews on three
  dropped caller-evidenced arguments; r2 fixed them, rejected one finding with caller evidence that
  both reviewers re-derived, and swept 351 contracts (`docs/known-issues-c005-r2.md`).
- **Compiler:** CTR-SDK and middleware were built with ARMCC 4.1; frozen profiles `sdk` (-O2) and
  `middleware` (-O3) on build 791 (`docs/COMPILER.md`), from a 352k-compile study.
- **Reuse (GPL-3.0, `LICENSE`, `THIRD_PARTY.md`):** public NW4C decompilation adapted with
  `tools/fingerprint.py` (115 functions confirmed so far, pending checkpoints).
- **Harness:** caller-contract audit `tools/argcheck.py` (review step 7), Ghidra author aid
  `tools/decompile.py`, G3 fixes (standard headers, CP15 registers, const provenance,
  namespace-aware C++ identity), runtime/C-library bindings, case-insensitive dependency paths.
- **In flight (private):** c006 (waves 8–10 + SDK batches, ~380 functions) and c007 (wave 11,
  large functions, SDK/IPC template, NW4C) integrating; ~60 parallel authors including 16–45 KB
  static-initializer functions (two already match: 0x1f7d7c 44,844 B, 0x209ec8 16,752 B);
  denominator v8 under revision after a failed review.

## 2026-10-17 — WSL desktop: c004-r3 accepted; harness widened for parallel authoring

**Accepted:** 299 functions / 7,620 B (seq 4: c001-pilot-r4, c002-wave1-r3, c003-wave2-r3,
c004-r3). Denominator **v7**: 4,557 creditable functions / 1,129,946 B (0.674%). Gates **v1.10**.
Linker model `armlink5-inline-branchnop-v2`. CI's ledger check is green again.

- **c004-r3** (waves 3+4, 196 functions + 6 revised units): c004-r2 was prepared on WSL (first
  Linux-x86_64 prepare; both fresh builds byte-identical) and FAILed `review-c004-second`
  (func_001f4fac dropped two caller-evidenced arguments). r3 swept all 240 empty/wrapper/callee
  contracts against 3,270 call sites and 214 pointer uses (12 changed) and passed both reviews
  without findings (`docs/known-issues-c004-r3.md`).
- **Rulings (user):** all subagents incl. both reviewers run one model family
  (`docs/rulings/2026-10-17-reviewer-model-family.md`); documented ARMCC extensions — `__svc`,
  CP15 named registers, intrinsics — count as C (`docs/rulings/2026-10-17-armcc-extensions.md`,
  gates v1.9/v1.10; shared declarations in `include/ctr/svc.h`, `include/ctr/cp15.h`).
- **Denominator v7:** 8 more armlink tail-call boundaries (VFP pass-through tails, restored-frame
  setters), independently reviewed (`docs/catalogue/REPORT-v7.md`, `REVIEW-v7.md`).
- **Harness:** packet/match display bounded by catalogue code ranges; wibo `Z:/` dependency paths
  (system headers crashed the object cache on Linux); odd data literals no longer shown as Thumb
  pointers; `match.py --names` proposed bindings; runtime-helper and C-library bindings in
  `config/names.json`, each proven by a whole-function match (`__aeabi_uidivmod`,
  `__aeabi_memcpy/memcpy4`, `__aeabi_memclr/memclr4`, `__aeabi_memset`, `strlen`,
  `__aeabi_vec_ctor_nocookie_nodtor`); G3 audits standard headers and CP15 named registers and
  refuses leftover `INTEGRATOR:` markers; source permuter `tools/permute.py` (`docs/PERMUTER.md`).
- **In flight (private, not accepted):** c005 = wave 5 (37) + waves 6/7 being unified in a
  worktree; waves 8–10, large-function and ARMCC-extension batches authored by ~20 parallel
  agents (≈300 further candidate matches so far); middleware/library ownership census.

## 2026-10-16 (night) — Mac session ends; c004-r2 ready to prepare on the desktop

**Accepted:** 103 functions / 5,056 B (seq 3). Denominator **v6**: 4,549 creditable functions /
1,129,946 B (0.445%). Restart steps: `docs/RESUME.md` top entry.

- **c004** (waves 3+4, 196 functions + 6 revised units): prepare PASS; `review-c004-openai`
  PASS_WITH_QUALIFICATIONS (F01 minor: undisclosed preserved null dereferences);
  `review-c004-second` FAIL (five wrapper/callee interface types inferred too weakly). All six
  findings are fixed on `main` (all functions still MATCH; `docs/known-issues-c004-r2.md`); the
  successor `c004-r2` needs prepare + two fresh reviews. Until it finalizes, CI's ledger check is
  red by design (accepted units revised by c004's interface unification).
- **Wave 5:** 37/80 matched, collected on branch `c005-wave5` with its interface to-do list
  (`docs/wip/c005-INTEGRATION.md`).
- **Catalogue v6:** all 270 armlink tail-call NOP sites classified; 129 merged boundaries split
  (e.g. 0x112c80 | 0x112c98); every v5 start/entry preserved; accepted/c004/c005 unchanged.
- Session totals since the first accepted checkpoint: 5 author waves (≈340 functions attempted,
  ≈340 claimed matches incl. wrappers; 336 now in accepted + c004 + c005), armlink emulation,
  catalogue v3→v6, gates v1.2→v1.8. Review rounds found real defects every time (ODR, type
  collisions, gate bugs, weak signatures); each became a mechanical check where possible.

## 2026-10-16 (evening) — c003 accepted; armlink emulation; catalogue v5; c004 integrating

**Accepted:** c001 (17) + c002 (38) + c003 (48 new, 13 revised) = **103 functions / 5,056 B**
(0.455% of denominator v5: 4,350 creditable functions / 1,111,934 B). History seq 3.

- **armlink link-time rewrites emulated** (`docs/LINKER.md`, model `armlink5-inline-branchnop-v2`):
  calls to return-only functions → `mov r0, r0` (505 sites), calls to some one-instruction
  functions → the instruction, tail branches to the next function → `mov r0, r0` (270 sites); the
  compiler's own `nop` words are a separate population. Found from an author's mismatch report;
  implemented by an Opus agent, reviewed independently (v1 FAIL: same-object callee bypass; v2
  PASS_WITH_QUALIFICATIONS). Gates v1.8 record the model and every rewrite.
- **Catalogue v4/v5:** the "NOP entries" are C tail-call wrappers (86) — now ordinary functions;
  pointer-only empty functions and a pointer-tail gap recovered; every v3 start/entry preserved.
- **Gates v1.6–v1.8** from c003's reviews: revision-aware finalize, C++ local redeclaration
  refusal, header class names one namespace for C++ (header ODR + forward-declaration collisions),
  linker model binding.
- **Throughput:** wave 3 66/80 claimed; wave 4 130/155 (94 wrappers/empties + 36 bodies) under
  the new model. Integration (unifying declarations across independent authors) is now the
  bottleneck: c004 needs 29 interface fixes before prepare.
- **Process slips (both corrected):** a chained `;` produced a false "ACCEPTED" commit message
  (3ab0516); a `suite | tail && push` pushed a merge whose suite had one failing test module
  (fixed within minutes in the next commit). Rule now: capture exit codes, never pipe a gate.

In flight: c004 interface unification (agent, worktree `c004-unify`); wave 5 (4 authors × 20).

Open policy question for the user (unchanged): `__svc(N)` and named-register CP15 variables as C.

## 2026-10-16 (afternoon) — c002 accepted; wave 2 under review; wave 3 authoring

**Accepted:** c001-pilot-r4 (17) + c002-wave1-r3 (38) = **55 functions / 2,680 B (0.242%)** of the
v3 denominator (4,231 creditable functions / 1,108,426 B). History seq 2.

- **Catalogue v3 adopted** (denominator v3): in-section string literals, 114 multi-entry routines
  classified non-C with recorded entries; unknown bytes 39,338 → 8,836. Remaining modelling
  issues: `docs/catalogue/V4-BACKLOG.md` (NOP entries).
- **Throughput:** H11 pilot 4/10 (`docs/pilot-h11.md`); wave 1 35/60 (re-derived 34 + 4 pilot);
  wave 2 48/80 claimed and re-derived. Ordinary game C matches in 1–5 attempts; misses are SDK
  svc/CP15 wrappers (policy pending), C runtime, catalogue gaps and register-allocation near misses.
- **Gates v1.3–v1.5** (`docs/GATES.md`), each from a real defect: headers bound like sources
  (c002 F02); C++ class definitions must agree across units (ODR, c002 F01); revised accepted
  units are re-reviewed; reviews bind exactly the prepared files.
- **Integration tools:** `tools/collect.py` (re-derives author matches at their destination),
  `tools/triage.py --avoid svc,thumb,exclusive`, shared declarations in `include/game/`.
- **Correction:** commit `3ab0516` says "c002-wave1-r2 ACCEPTED" but finalize had refused it (a
  review was bound to a header tree containing wave-2 headers created during the review); the
  commit only added the review records. Fixed by gates v1.5 and successor r3. Cause of the wrong
  message: commit chained after finalize with `;` instead of `&&`.

In flight: c003-wave2 (48 new + 3 revised functions) under two reviews; wave 3 (80 functions,
three authors).

Open policy question for the user (unchanged): `__svc(N)` and named-register CP15 variables as C.

## 2026-10-16 — decompiling on the Mac: first accepted checkpoint (c001-pilot-r4)

**Accepted:** 17 functions / 1,096 B (0.096% of 1,136,354 code bytes; denominator v2, 4,437
creditable functions). History: `docs/progress-history.jsonl` seq 1; record `accept/c001-pilot-r4/`;
known issues `docs/known-issues-c001-pilot-r4.md`. Two independent reviews (OpenAI family and a
separate reviewer agent) each re-derived 17/17 MATCH.

Since the laptop harness entry:
- Compiler frozen (H5): profile `game` = ARMCC 5.04 `-O3 -Otime` ARM (`docs/COMPILER.md`).
- Catalogue v2 adopted (denominator v2): 61 mid-function-pool / branch-into-body merges, noreturn
  inference; 4,443 starts, 197 anomalies (`docs/catalogue/REPORT-v2.md`).
- Oracle hardening: every global definition bound to its address (unbound globals refused,
  cross-unit duplicates refused); ARMCC `__switch$$` labels; fixed-placement mismatches reported as
  bytes; compid fails closed per source; packet negative PC literal fix.
- Gates v1.2 (`docs/GATES.md`): G0 clean tree + commit binding, interface check (G3), two fresh
  builds, sharded suite, structured review records, single finalize, CI ledger binding.
- Speed (Shiren lessons 15–22): parallel compile, exact-input object cache, sharded suite
  (~50 s, 178 tests), detached jobs (`tools/jobs.py`), triage + batches (`tools/triage.py`).
- Process record: c001-pilot (record defect), c001-pilot-r2 (review FAIL: int vs config pointer),
  c001-pilot-r3 (suite against another agent's in-progress edit) — all kept, never finalized.

In flight: H11 agent pilot (10 stratified functions; AuthorPilotB 3/5 MATCH), wave 1 (3 authors ×
15 functions), catalogue v3 (in-section string literals, NOP entries, multi-entry routines,
missing tail-branch targets).

Open policy question for the user: may ARMCC `__svc(N)` declarations and named-register
variables (`__asm("cp15:...")` bindings) count as C? They are needed for CTR-SDK-style wrappers
and some inlined game code (e.g. 0x106afc). Until ruled, nothing using them is credited.

## 2026-10-15 (final laptop entry) — oracle review PASS_WITH_QUALIFICATIONS; ready to decompile

- Four review rounds by `astra-reviewer` (records in `docs/reviews/`): round 1 FAIL (11 findings),
  round 2 FAIL (5), round 3 FAIL (1: COMDAT identity), round 4 **PASS_WITH_QUALIFICATIONS** with
  no remaining findings. Every finding has a regression test; suite **66 tests OK**.
- Qualifications carried forward (D-gate scope): `config/matches.json` is trusted as the accepted
  ledger (bind units to accepted receipts in an acceptance tool); receipts do not bind transitive
  headers; `.ARM.exidx`/unwind and a full original-armlink image are unproven; RomFS lower IVFC
  levels are not traversed (whole-CCI pin covers the supplied dump).
- Process deviation: the integrator re-ran one round-3 probe in place, rewriting one sealed result
  file (disclosed in the r3 record; round 4 re-derived the case in fresh directories).
- Next: `docs/RESUME.md` on the Windows desktop.

## 2026-10-15 (late) — independent oracle review: FAIL → all findings fixed

- `astra-reviewer` found two false-PASS blockers (aliased data sections across/within units;
  overlapping catalogue extents concealing a wrong function) and nine major/minor relocation,
  naming, eligibility and robustness issues. All fixed with regression tests; the reviewer's
  reproducers now fail closed. Record and dispositions: `docs/reviews/2026-10-15-harness-oracle-review.md`.
- Post-fix receipts PASS: `build/2026-10-15-laptop-baseline-zero-c-r2`,
  `build/2026-10-15-laptop-pilot-candidate-r2` (10 functions / 280 B). Suite: 60 tests OK.
- C denominator now excludes classified kinds (6 veneers): 4,498 functions / 1,136,318 B.
- Round-2 review of the fixes requested; its verdict goes to the same review file when sealed.

## 2026-10-15 (late) — harness ready for decompilation; moving to the Windows desktop

Harness gates (`docs/ACCEPTANCE.md`):

| Gate | State | Evidence |
|---|---|---|
| H1 input identity | done | `config/title.json`; `rom.py` refuses unknown dumps (test) |
| H2 extraction | done | 51 files, hash chain verified; encrypted+boot9 and decrypted inputs give identical trees |
| H3 zero-C baseline | done | `build/2026-10-15-laptop-baseline-zero-c/receipt.json` PASS (`code.bin` + `.code` exact) |
| H4 denominator | done (v1) | `config/catalogue.json` 4,504 functions / 1,136,366 B; `docs/denominator-history.jsonl` v1; 39,470 unknown text bytes and 350 boundary anomalies recorded for revision |
| H5 compiler | partial | ARMCC 5.04 `-Otime` leading; 10 probe functions match; `-O2`/`-O3` and C++/library flags open (`docs/COMPILER.md`) |
| H6 match loop | done | `match.py`, `compid.py`, `packet.py`; strict `inplace.py` with tests; independent review PASS_WITH_QUALIFICATIONS (round 4) |
| H7 integration | done (candidate) | `build/2026-10-15-laptop-pilot-candidate/receipt.json` PASS: 10 functions / 280 B from C |
| H8 progress | done (stub) | `ci/progress_report.py` + workflow; ByteMatch needs a public repo |
| H9 tests | done | 66 tests (`python -m unittest discover -s tests -t .`) |
| H10 docs | done | README, AGENTS, ACCEPTANCE, COMPILER, BYTEMATCH, RESUME |
| H11 pilot | open | agent pilot of ~10 stratified functions on the desktop |

Accepted progress: none (0 functions). The 10 pilot functions are candidates in
`scratch/pilot/` (private) until reviewed and adopted.

## 2026-10-15 — harness bootstrap (H-gates in progress)

- Inputs: encrypted cartridge dump (sha256 `23ba7aaf…`) and a decrypted copy (`5874c3af…`) both
  import to identical outputs. Decryption uses pyctr 0.7.6 with the user's own `boot9.bin`; every
  byte is checked against the NCCH hash chain (exheader hash, ExeFS superblock and per-file hashes,
  RomFS superblock hash).
- `code.bin`: 1,327,104 B (`a367b5dc…`); text 0x1175F4 B @ 0x100000, rodata 0x1E0B8 B @ 0x218000,
  data 0xC908 B @ 0x237000, BSS 0x29F9E4 B. No CROs. RomFS: 46 files, 115.8 MB (archives
  `arcApp*Dat.bin`, `arcJitenPrmDat.bin`, `arcSikenPrmDat.bin`, fonts, audio, shaders).
- **ExeFS `.code` recompression is byte-exact:** our backward-LZ77 encoder (3dstool's greedy policy)
  turns `code.bin` back into the stored `.code` byte for byte.
- SDK tags from the plaintext NCCH plain region: CTR-SDK 11.5.2, NW4C 3.7.5, PUX HWR 2.0.1.
- Code is mostly ARM with heavy VFP use; Thumb is rare. No assert strings or source paths survive.

# Known Issues — `c033-stockpile-nw4c`

## Scope & Summary

`c033-stockpile-nw4c` is prepared on top of finalized **Seq 28 (`c031-wave4-hwr-misc-r3`, `571d54855`)**
plus the docs-only commits through `0f61a0b71`, under the unchanged live models
**`armlink5-inline-branchnop-v20` + `anonymous-string-records-v1`**. It lands **`8`** brand-new Phase 2
functions, **`+764 B`** (sizes from `config/catalogue.json`), all as native C++ selections from the pinned
NintendoWare4Ctr sources against the canonical `include/nw/` headers. If this checkpoint is finalized as
prepared, progress would move from `3,100 / 4,545` functions and `402,524 / 1,120,082 B` to
`3,108 / 4,545` functions and `403,288 / 1,120,082 B` (projection before prepare/finalize, not a recorded
total).

| Function | Native identity (`[INFERENCE]` binding, see `config/names.json`) | Size | Profile | Source |
|---|---|---:|---|---|
| `func_00143318` | `nw::lyt::ResourceAccessor::ResourceAccessor()` (base constructor `C2`) | 16 B | `game` | `src/nw4c/lyt/lyt_ResourceAccessor_ctor.cpp` |
| `func_001ce8f4` | `nw::lyt::Layout::CreateAnimTransform(const AnimResource&, ResourceAccessor*)` | 76 B | `game` | `src/nw4c/lyt/lyt_Layout_CreateAnimTransform_res.cpp` |
| `func_001cc444` | `nw::lyt::TextureContainer::FindTextureByName(const char*)` | 136 B | `game` | `src/nw4c/lyt/lyt_TextureContainer_FindTextureByName.cpp` |
| `func_001cceb8` | `nw::lyt::ArcResourceAccessor::GetTexture(const char*)` | 104 B | `game` | `src/nw4c/lyt/lyt_ArcResourceAccessor_GetTexture.cpp` |
| `func_001f1610` | `nw::lyt::Material::GetTevStageAry() const` | 76 B | `middleware` | `src/nw4c/lyt/lyt_Material_GetTevStageAry.cpp` |
| `func_001c7760` | file-static `SetupTexture` helper of `gfx_ResTextureMapper.cpp`, address-named as declared in `include/game/texture_mapper.h` | 200 B | `game` | `src/nw4c/gfx/gfx_ResTextureMapper_SetupTexture.cpp` |
| `func_001c5e4c` | `nw::gfx::FragmentLight::Initialize(nw::os::IAllocator*)` | 84 B | `game` | `src/nw4c/gfx/gfx_FragmentLight_Initialize.cpp` |
| `func_001c93c8` | `nw::gfx::Camera::Initialize(nw::os::IAllocator*)` | 72 B | `game` | `src/nw4c/gfx/gfx_Camera_Initialize.cpp` |
| **Total** | | **764 B** | | **8 units / 8 functions** |

Every unit carries the SPDX, pinned-commit and dated modification notice required by `THIRD_PARTY.md`;
each is one selected upstream definition (plus, for `func_001f1610`, the file-local offset helpers it
uses), algorithm unchanged. Review footprint: these `8` functions only (`0` revised existing units, `0`
moves, `0` reopened R1/L1/U1 callers).

## Type and Interface Audit (HANDOFF §4)

- **No C shadow of a native class.** All eight bodies use only `nw::lyt::*`, `nw::gfx::*` and
  `nw::os::IAllocator` from `include/nw/`. No synthetic struct, no `void *` receiver, no explicit
  `*VTable` struct, no storage punning, no overlapping global, no local `extern "C"` redeclaration of a
  shared symbol (`func_001c7760` and `func_001c74e8` come from `include/game/texture_mapper.h` and
  `include/game/texture_resource.h`, the declarations the accepted caller `func_001c8a40` already uses).
- **Vtable identities (`[INFERENCE]`, recorded as `config/names.json` evidence):**
  - `func_001ce8f4`: Layout vtable `_ZTVN2nw3lyt6LayoutE` (address point `0x0022421c`), the cell after
    `CreateAnimTransform(const void*, ResourceAccessor*)`, in `include/nw/lyt/lyt_Layout.h` order.
  - `func_001cceb8`: ArcResourceAccessor vtable `_ZTVN2nw3lyt19ArcResourceAccessorE` (address point
    `0x00224128`), GetTexture cell between the bound GetFont and the inherited LoadTexture cells.
  - `func_001c5e4c`: FragmentLight vtable (address point `0x00223e3c`), Initialize cell (`+0x24`); its
    next cell `0x001c5ea0` is the accepted native `nw::gfx::FragmentLight` provider
    `src/checkpoint10/func_001c5ea0_inherit.cpp`.
  - `func_001c93c8`: vtable at address point `0x00224068`, Initialize cell (`+0x24`), same cell as the
    bound `TransformNode::Initialize` (`0x001c65ac`) in the TransformNode table; the body is the upstream
    `Camera::Initialize` shape (TransformNode::Initialize, failure return, two unconditional calls).
  - `func_00143318` stores the address point `0x002240dc` of the newly bound external
    `_ZTVN2nw3lyt16ResourceAccessorE` (`0x002240d4`), whose LoadTexture/LoadFont cells are
    `0x001cc24c`/bound `_ZN2nw3lyt16ResourceAccessor8LoadFontEPKc`; the constructor TU emits no vtable.
- **Callee contracts.** Accepted native callees are called through their native declarations
  (`TransformNode::Initialize`, `res::GetReferenceTextureTarget`, the `ResourceAccessor` base constructor
  from the accepted `ArcResourceAccessor` constructor). Uncredited callees are bound by name only:
  `TextureContainer::RegistTexture` (`0x001cc39c`), `FragmentLight::CreateOriginalValue` (`0x001c5f70`),
  `Light::CreateAnimGroup` (`0x001c8e10`), `Camera::StoreOriginal` (`0x001c9410`),
  `Camera::CreateAnimGroup` (`0x001c96c4`), `strcmp`, `func_001c74e8`. Virtual calls go through the
  native classes: `Layout::CreateAnimTransform()` (cell provider `0x001ce940`, uncredited),
  `AnimTransform::SetResource`, `ResourceAccessor::LoadTexture` (`0x001cc24c`, uncredited). None of these
  addresses has an accepted address-named C provider, and no accepted source refers to any of the new
  native addresses by its `func_` name (`rg` over `src/` and `include/`).
- **Inherited, untouched:** the sibling const Material accessors `func_001f15fc`
  (`src/nw4c/lyt/lyt_func_001f15fc.c`) and `func_001f16c4` (`src/nw4c/lyt/lyt_func_001f16c4.c`) remain
  legacy C views; `func_001f1610` neither calls nor is called by them (its callers `0x0017aa90` and
  `0x001ce2b4` are uncredited), and it follows the native pattern of the accepted
  `GetBlendModePtr() const` (`src/checkpoint10/collect-r2/func_001f165c_native_offset_chain.cpp`). The
  FragmentLight/Camera vtables also hold accepted RuntimeTypeInfo slot providers with legacy receiver views
  (`func_001f014c`, `func_001f0164`, `func_001f017c`); the new units do not call them.

## Header Revision (reopened scope)

- **`include/nw/lyt/lyt_Types.h`** (dated GPL-3.0 §5(a) notice added): `nw::lyt::TextureInfo::m_Format`
  is `u32` instead of upstream `u8`. Evidence: the target copies the whole 20-byte record with a 5-word
  `ldm`/`stm` in `func_001cc444` and `func_001cceb8`; with the `u8` member ARMCC copies 17 bytes through a
  `memcpy` call and `func_001cc444` mismatches. `sizeof(TextureInfo)` stays `20` and every member offset is
  unchanged; `GetFormat()` still returns `TexFormat(m_Format)`.
  - The only accepted unit that names `nw::lyt::TextureInfo` is `src/wave18/func_001cbfdc.cpp`
    (`nw::lyt::DeleteTexture(const TextureInfo&)`, which reads `GetTextureObject()` only). Every accepted
    unit including the header is rebuilt by the full candidate build (`pk-c033-stockpile-nw4c-try1`),
    which reproduces `code.bin`.
- **`config/names.json`**: `+12` entries, `0` removals or renames — 6 native names for credited
  functions (`func_001ce8f4`, `func_001cc444`, `func_001cceb8`, `func_001f1610`, `func_001c5e4c`,
  `func_001c93c8`; `func_00143318` was already bound as `_ZN2nw3lyt16ResourceAccessorC2Ev`), 1 external
  vtable (`_ZTVN2nw3lyt16ResourceAccessorE`) and 5 uncredited direct callees listed above.
- **Removed path:** `src/checkpoint10/func_001c7760.cpp`, a never-ledgered earlier draft of the same
  function carrying an `INTEGRATOR:` marker (noted in `claude-r002a-r4 F06` and `codex-c022-r2 F05`). It is
  superseded by `src/nw4c/gfx/gfx_ResTextureMapper_SetupTexture.cpp`; no credited unit changes.

## Explicit Dispatch-Table Qualification (`docs/rulings/2026-10-25-explicit-dispatch-tables.md`)

No new or revised unit installs or calls through an explicit dispatch table; no R1 caller (and so not
`func_0015f890`) is reopened.

## Documented ARMCC Compiler Extensions (`docs/rulings/2026-10-17-armcc-extensions.md`)

- **Header-inlined `__forceinline` (`1` function):** `func_001f1610`
  (`src/nw4c/lyt/lyt_Material_GetTevStageAry.cpp`) uses `nw::lyt::internal::ConvertOffsToPtr`, declared
  `NW_FORCE_INLINE` (`__forceinline`, `include/nw/types.h`) in `include/nw/lyt/lyt_Types.h`. Requires a
  `QUALIFIED` review row.
- No unit uses `__svc`, CP15 named registers, intrinsics, `__inline`, `__attribute__((used))`,
  `__current_pc`, `__weak`, `__asm` or `__packed`. No reopened unchanged R1 caller exists.

## Linker & Literal Model Scope

- **New functions (`8`):** `0` `branchnop`, `0` `inline_nop`, `0` `inline_insn`, `0` `R1`, `0` `L1`,
  `0` `U1`; no literal rebinding.
- `src/nw4c/gfx/gfx_ResTextureMapper_SetupTexture.cpp` also emits the ARMCC common-code group
  `__ARM_common_memcpy4_5` (not credited); its `.debug_frame` group-member symbol is handled by the v20
  COMDAT deduplication (`docs/LINKER.md`).
- **VFE metadata:** `lyt_Layout_CreateAnimTransform_res.cpp` and `lyt_ArcResourceAccessor_GetTexture.cpp`
  carry non-allocated `.arm_vfe_vcallinfo*` sections with weak undefined `_ZTIN2nw3lyt6LayoutE`,
  `_ZTIN2nw3lyt13AnimTransformE` and `_ZTIN2nw3lyt16ResourceAccessorE` for their genuine virtual calls. No
  unit defines `_ZTV`/`_ZTI`/`_ZTS` or has an allocated `_ZTI` relocation.
- Unchanged full-ledger model uses outside this scope are as recorded for Seq 28.

## Caller-Contract Audit Note (`tools/argcheck.py`)

- Whole-ledger `tools/argcheck.py` on the composed ledger exits `2` solely for inherited outside-scope
  findings: `57` flagged functions / `99` issue records (the Seq 28 counts), none of them a required
  function. All eight required functions are C++ and therefore unparsed by the tool; adjudicated by hand:
  - `func_00143318`: both constructor sites (`0x00140560` in the accepted `ArcResourceAccessor`
    constructor, `0x001405a8`) pass the object in `r0` and read the returned `this` from `r0`.
  - `func_001cc444`: sites `0x001cced0`/`0x001cd020` pass the hidden `TextureInfo` result address in `r0`,
    the container in `r1` and the name in `r2`.
  - `func_001c7760`: site `0x001c8a68` passes `allocator`, the `ResTexture` word and the forwarded
    `ResGraphicsFile` word in `r0`-`r2`; the accepted caller reads the `Result` word from `r0`.
  - `func_001f1610`: sites `0x0017aae4`/`0x001ce360` pass the material in `r0` and read the pointer from
    `r0`.
  - `func_001ce8f4`, `func_001cceb8`, `func_001c5e4c`, `func_001c93c8`: vtable cells only; their
    signatures are the native virtual declarations.

## Preserved `ORIGINAL BUG:` Comments

None required: no credited body dereferences an unchecked pointer, indexes out of range, relies on integer
or shift UB, or loops without bound (`func_001f1610` only forms an address from `m_pMem`; the lookups
return a default `TextureInfo` on a miss).

## Targets Not Packaged (from `scratch/claude-int/pk2_targets.json`, `51` functions)

Each prior `MATCH` claim was re-run at this base; all units below were dropped rather than extend a legacy
C shadow or a shared contract this checkpoint cannot reconcile:

- **Font families (FONT-SLOTS, held residue):** `func_0010cc94`, `func_00110838`, `func_001db3ec`,
  `func_001db404`, `func_001efcec`, `func_001efd80`, `func_001efeac`, `func_001f4920`, `func_001f4994`,
  `func_001f4a2c`, `func_001f4b58` — two ResFontBase vtable families are bound to one native class while
  accepted providers/callers use the C `FontResource` view (`codex-c023-r4-a F01`, `codex-c023-r2-b F09`);
  `func_00110838` (TextWriterBase constructor) is also bound to the unrelated `_ZN13ExtendedStateC1Ev/C2Ev`.
- **`nw::ut::LinkListImpl` mutations bound to accepted C `PoolList` providers** (`func_00191154`,
  `func_0018d868`, `func_00191178`; `codex-c023-r2-b F10`): `func_001cc1d4`, `func_001ce940`,
  `func_001ce998`, `func_001cc4cc`, `func_001cddec`, `func_001551a0`, `func_001ce9e8` (also
  `IsValidBinaryFile`/`Pane::AppendChild` C providers, F06/F07).
- **Other unreconciled accepted C/legacy contracts:** `func_001cbf34` (`func_001813a0` C provider),
  `func_00182818` (`func_001405f4` takes `SceneNode`), `func_001cde44` (WideTextWriter/DispStringBuffer
  reinterpretations, `func_0017a558` `LayoutParameterBase`), `func_001163ac` (non-tail call needs a weak
  COMDAT identity; accepted `func_00191c94` is a strong C function), `func_001308a0`
  (`__cb_current_command_buffer` vs `unsigned char *data_00242fc8`, `codex-c023-r4-b F01`),
  `func_001d4078` (lock at `+0x184` would overlap the accepted
  `FileSoundController001d40a8::index` if typed as the 12-byte `StreamMutex` the accepted lock declares;
  `codex-c023-r3-b F01`), `func_001911f0` (opcode-0x39 payload overlaps `StreamEvent::object`; union
  punning, `codex-c022 F06`), `func_00216284`/`func_002162e8` (receivers already modeled as
  `RenderTertiaryLifetime`/`RenderSecondaryLifetime` in `include/game/render_binding.h`).
- **Legacy sound C shadows / overlays (`ObjectManager`, `SoundArchive`, `AudioVoice`, `CurveAdshr`,
  `AnimationTrack`, `BankFile`/`WaveFile` readers, padded loader/task views, partially opaque vtables):**
  `func_00131330`, `func_0014385c`, `func_00147124`, `func_0014b8d8`, `func_0016a708`, `func_001d01dc`,
  `func_001d3e90`, `func_001d5694`, `func_001d5864`, `func_001d6954`, `func_001d8398`, `func_001d8714`,
  `func_001d8d7c`, `func_001d90c8`, `func_001d96e8`, `func_001f1b64`, `func_001f1cf0`, `func_001f30ec`.
- **Static initialisers with `__aeabi_atexit` callback casts:** `func_002108b0`, `func_00212b20`,
  `func_00215120`.
- **Vtable emission / destructor ownership:** `func_001ceca8` (Layout `D0` needs the uncredited `D1`
  key-function TU), `func_001cf104` (Window `D1`, U1 and private `Window::Frame`).
- **Class absent from the pinned headers:** `func_001cd008` (`MultiArcResourceAccessor::GetTexture`;
  would need a new inferred `MultiArcResourceAccessor` declaration in `include/nw/lyt/`).

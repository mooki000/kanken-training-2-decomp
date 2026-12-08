# Graphics, shaders & layout UI

Covers PICA200/GLES2 rendering setup, shader binaries, `DisplayObject` / `nw::lyt` layout wrappers, font/glyph rendering, and the global layout descriptor tables. Citations: [`docs/SUBSYSTEM_CITATIONS.md`](../SUBSYSTEM_CITATIONS.md#graphics-and-layout).

## Shaders & system overlays

- `rom:/shader.shbin` (`0x10471C`, referenced at `0x1044A0`).
- Six middleware shaders under `orig/romfs/shader/` (`0x22991C`–`0x229A54`):
  - `nnfont_RectDrawerShader.shbin`, `nnfont_TextWriterShader.shbin`
  - `nwfont_RectDrawerShader.shbin`, `nwfont_TextWriterShader.shbin`
  - `nwlyt_PaneShader.shbin`, `nwlyt_ConstColorShader.shbin`
- System overlay asset `HomeNixSign_NW4C.bclim` (`0x240038`) and layout bindings `"HomeNixSign"` / `"HomeNixSign_InOut"` initialized during `AppBootInit` (`0x141CD8`).

## Core engine display & layout wrappers (accepted)

| Address | Current file | Behavior (`[INFERENCE]` where unnamed) |
|---|---|---|
| `0x1826FC` | `src/engine/layout/display_set_pane_visible.c` | Sets `pane->flags` bit 0 (pane visibility) on `BoundDisplayObject` (called from `AppMainUpdate` curtains & 27+ units) |
| `0x18271C` | accepted / curtain alpha | Sets pane alpha byte (0–255) on fade curtains in `AppMainUpdate` (`0x13DB7C`) |
| `0x195A08` | `src/engine/layout/display_update_slot_flag.c` | Clears (`0`), sets (`1`), or toggles (`2`) flag bit 1 on `FlagDisplayObject` slot (24+ units) |
| `0x17A9A0` | `src/wave2/func_0017a9a0.c` | Reads `DisplayObject::types[index]` (33+ units) |
| `0x17A968` | `src/wave2/func_0017a968.c` | Looks up `NameTable::names[index]` (`kind == 1`) and invokes `func_00195900` (22+ units) |
| `0x15E948` | `src/engine/layout/display_set_link_active.c` | Propagates active flag along linked `BoundDisplayObject` (`func_0015e954`, 23+ units) |
| `0x181520` | `0x181520` | Resolves archive entry via `func_001971a0` and binds layout/animation groups via `func_00196e14` |
| `0x145928`, `0x1458B8`, `0x181AAC` | `src/checkpoint10/`, `src/wave9/` | Load and select the shared font texture sheets from `arcAppCmnDat.bin` (`bss_002d3d60`) |

## Layout descriptor tables (`[0x202CA8, 0x215AC4)`)

Static initializers in `[0x202CA8, 0x215AC4)` populate global descriptor arrays holding **1,944** ASCII pane/layout names prefixed by game mode (`Cmn_`: 442, `Krn_`: 398, `Qst_`: 276, `Knt_`: 251, `Mnu_`: 163, `Rec_`: 104, `Abi_`: 75, `Usr_`: 68, `Myk_`: 48, `Jtn_`: 36, `Rnk_`: 30, `Ttl_`: 29, `Fnc_`: 24). Individual scenes reference these descriptors by integer index rather than duplicating strings.

## Target source folders

- `src/nw4c/{gfx,lyt,font,anim}/` for NintendoWare classes;
- `src/engine/graphics/` for render context, framebuffer, shader, texture, and material wrappers;
- `src/engine/layout/` for `DisplayObject`, pane/widget binding, font/glyph, and text rendering helpers.

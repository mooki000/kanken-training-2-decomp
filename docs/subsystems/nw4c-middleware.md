# NintendoWare for CTR 3.7.5 (NW4C)

Covers the embedded NintendoWare for CTR 3.7.5 middleware libraries (`nw::ut`, `nw::os`, `nw::io`, `nw::math`, `nw::gfx`, `nw::lyt`, `nw::font`, `nw::snd`, `nw::anim`). Citations: [`docs/SUBSYSTEM_CITATIONS.md`](../SUBSYSTEM_CITATIONS.md#nw4c).

## SDK tags & provenance

`config/title.json` records `[SDK+NINTENDO:NW4C_3_7_5_lyt1]`, `[SDK+NINTENDO:NW4C_3_7_5_snd]`, and `[SDK+NINTENDO:NW4C_3_7_5_fnt1]`. Matched NW4C C++ sources and headers reuse GPL-3.0-only public decompilation work from `ctrdecomp/NintendoWare4Ctr` where license permits, documented in [`THIRD_PARTY.md`](../../THIRD_PARTY.md) and `src/nw4c/FACTS-*.json`.

## Modules and existing coverage

| Module | Named symbols in `config/names.json` | Headers (`include/nw/`) | Representative anchors |
|---|---:|---|---|
| `nw::snd` | 80 | 88 headers (`include/nw/snd/`) | `SoundArchiveLoader` (`0x125460`), `GroupFileReader` (`0x130FA0`), `CurveAdshr`, `FxDelay`/`FxReverb` (`0x1D0000`+), `MemorySoundArchive` (`0x2247B4`) |
| `nw::lyt` | 56 | 26 headers (`include/nw/lyt/`) | `Pane` (`0x224190`), `Window` (`0x224288`), `Picture`/`Bounding` (`0x224310`, `0x224418`), `TextBox` (`0x224390`), `Layout` (`0x22421C`, `0x224E48`), `ArcResourceAccessor` (`0x22412C`) |
| `nw::gfx` | 31 | 116 headers (`include/nw/gfx/`, `res/`) | `FragmentLight` (`0x1162FC`), `ShaderProgram` (`0x116774`), `GraphicsDevice` (`0x1244E8`), `RenderContext::ActivateContext` (`0x1305C0`), `ParticleShape`, `ResGraphicsFile` |
| `nw::font` | 25 | 16 headers (`include/nw/font/`) | `ResFontBase` (`0x113E78`, `0x1DAE08`, vtables `0x223D34`/`0x223DF4`), `RectDrawer` (`0x116D18`, `0x224C00`), `CharStrmReader` (`0x1DAF50`+) |
| `nw::ut` / `nw::os` / `nw::io` | 14 | 34 headers (`include/nw/{ut,os,io,math}/`) | `HeapBase`, `FrameHeap` (`0x13F06C`), `LinkListImpl` (`0x191154`), `ResDicPatricia::Get`, `RuntimeTypeInfo` root (`data_00243814`, `0x20E344`) |
| `nw::anim` | 1 | 9 headers (`include/nw/anim/`) | `ResAnim::Cleanup` (`0x184148`) |

## Readability priorities

1. Unify existing `src/nw4c/*.cpp` and scattered NW4C units from `src/wave*` / `src/checkpoint*` into `src/nw4c/{ut,gfx,lyt,font,snd,anim}/`.
2. Complete naming of every virtual slot across the observed NW4C vtables (`0x223D34`–`0x224E70`) and every `RuntimeTypeInfo` node in `[0x2052F0, 0x215AC4)`.
3. Replace anonymous `W11*` / `Layout*` facade names with canonical `nw::` class definitions where proven by vtable/RTTI/call-site contracts.

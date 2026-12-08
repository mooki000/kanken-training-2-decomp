# Archive manager & RomFS

Covers the 17-archive RomFS package table (`0x23FD84`), the async archive load queue (`0x1900AC`), entry offset/cache lookup (`0x18269C` / `0x1851F0` / `0x1971A0`), the embedded `.data` `darc` (`0x23FDE8`), and Imagineer `ECD` kanji-image decompression (`0x176C6C`). Citations: [`docs/SUBSYSTEM_CITATIONS.md`](../SUBSYSTEM_CITATIONS.md#archive-and-romfs).

## 17-archive RomFS table (`data_0023fd84`)

The pointer table at `0x23FD84` indexes all 17 `rom:/arc*Dat.bin` archives in enum order `0..16`:

| ID | `.rodata` string | Path | Role (`[INFERENCE]` from prefix & callers) |
|---:|---|---|---|
| 0 | `0x22975C` | `rom:/arcSysMemDat.bin` | System memory / core resident data |
| 1 | `0x2297E8` | `rom:/arcAppCmnDat.bin` | Common UI layouts, shared fonts (`func_00145928`/`func_001458b8`), `HomeNixSign` |
| 2 | `0x229730` | `rom:/arcAppTtlDat.bin` | Title screen (`Ttl_*`) |
| 3 | `0x22986C` | `rom:/arcAppUsrDat.bin` | User profile & save selection (`Usr_*`) |
| 4 | `0x2298F0` | `rom:/arcAppMnuDat.bin` | Main menu (`Mnu_*`) |
| 5 | `0x229898` | `rom:/arcAppKntDat.bin` | Kentei / mock exam (`Knt_*`, 検定) |
| 6 | `0x229814` | `rom:/arcAppKrnDat.bin` | Kunren / kanji training (`Krn_*`, 訓練) |
| 7 | `0x229704` | `rom:/arcAppMykDat.bin` | My Kanken / bookmarks (`Myk_*`, マイ漢検) |
| 8 | `0x229624` | `rom:/arcAppRecDat.bin` | Study records & radar chart (`Rec_*`, 記録) |
| 9 | `0x2296D8` | `rom:/arcAppRnkDat.bin` | Rank / grade overview (`Rnk_*`) |
| 10 | `0x2296AC` | `rom:/arcAppAbiDat.bin` | Ability diagnostic (`Abi_*`, 実力診断) |
| 11 | `0x229650` | `rom:/arcAppFncDat.bin` | Extra functions / tools (`Fnc_*`) |
| 12 | `0x2298C4` | `rom:/arcAppQstDat.bin` | Question presentation assets (`Qst_*`) |
| 13 | `0x229788` | `rom:/arcSikenPrmDat.bin` | Exam parameter tables (試験) |
| 14 | `0x22967C` | `rom:/arcFontImgDat.bin` | Kanji stroke/glyph images (`ECD` compressed, `func_00176c6c`) |
| 15 | `0x2297B8` | `rom:/arcJitenPrmDat.bin` | Dictionary parameter tables (辞典; loaded by `func_001772dc`/`func_001774e0`) |
| 16 | `0x229840` | `rom:/arcAppJtnDat.bin` | Kanji dictionary UI (`Jtn_*`) |

Immediately preceding the table, `0x23FD80` points to an embedded `darc` archive in `.data` at `0x23FDE8` (referenced by accepted `func_001971a0` and `0x1050D8`).

## Async request pipeline

- **`func_00181a4c(archive_id, first, last, heap_id, align)` (`[INFERENCE] Archive_RequestLoadRange`):** enqueues an archive range read onto the async queue.
- **`0x1900AC` (`[INFERENCE] Archive_ProcessQueue`):** services 4 request kinds:
  - `1`: direct file read via `0x1974C0`;
  - `2`: archive offset-table (TOC) load from `data_0023fd84[archive_id]` into `data_0024225c`;
  - `3`: cached slice load `[offset(first), offset(last + 1))` looked up via `func_0018269c`, stored in `data_00242264` via `func_001851f0` with reference counting;
  - `4`: fence / completion marker.
- **`func_001971a0` (`src/engine/archive/archive_get_entry_data.c`):** resolves cached archive data pointers for consumers (`func_00181520` layout binding, `func_00181aac` font sheets, `func_00176c6c` `ECD` kanji images).

## `ECD` kanji image loader (`0x176C6C`)

Reads an entry from archive `14` (`arcFontImgDat.bin`), checks the 3-byte `'E','C','D'` header (raw copy via `0x15D704` when header byte 3 is `0`, otherwise decompressed via `0x192C20`), uploads the resulting texture, releases the archive slice via `0x19D95C`, and binds it to the active scene.

## Target source folder

`src/engine/archive/` (RomFS archive manager, async load queue, `darc`/`ECD` decoders, file/save stream wrappers).

# CTR-SDK 11.5.2

Covers Nintendo 3DS system libraries (`nn::os`, `nn::svc`, `nn::ipc`, `nn::fs`, `nn::gx`/GLES2, `nn::hid`, `nn::ndsp`/`nn::snd`, `nn::apt`, `nn::fnd`, `nn::srv`, `nn::math`, `nn::nstd`) plus ARMCC C/C++ runtime helpers. Citations: [`docs/SUBSYSTEM_CITATIONS.md`](../SUBSYSTEM_CITATIONS.md#ctr-sdk).

## SDK tags & current layout

- `config/title.json` records `[SDK+NINTENDO:CTR_SDK-11_5_2_200_none]` and `[SDK+NINTENDO:Firmware-02_52_00]`.
- Accepted units compiled with the `sdk` profile total `192` (`67` in `src/sdk/`, `75` in `src/sdk2/`, `50` scattered across intake waves). `165` accepted units include `include/nn/*`, `include/ctr/{svc,ipc,cp15}.h`, or `include/GLES2/*`.
- Non-C runtime/library catalogue entries (`97` `library`, `22` `runtime`, `37` `assembly`, `18` `veneer`) are excluded from the creditable C denominator (`docs/catalogue/REVIEW-v16.md`).

## Identified CTR-SDK areas

| Area | Representative anchors & headers |
|---|---|
| `svc` / `ipc` / `cp15` | `include/ctr/svc.h` (69 units), `include/ctr/ipc.h` (90 units), `include/ctr/cp15.h` (48 units); TLS-checked recursive mutex `func_00192bd8` (`[INFERENCE] nn::os::Mutex::Lock`) + `func_00136630` |
| `os` / `srv` / `apt` | `include/game/service_*.h`, `include/game/applet.h`, `include/game/synchronization.h`, `include/game/waitable_handle.h`, `include/game/kernel_owners.h` |
| `fnd` | `include/game/exp_heap.h` (50 units), `func_00193a6c` (`ExpHeap` free) |
| `fs` | `include/game/filesystem*.h`, `include/game/rom_filesystem.h`, `include/game/file_*.h` |
| `gx` / `GLES2` | `include/nn/gx/CTR/*`, `include/GLES2/*` (DMP PICA200 extensions, `nngxUpdateBuffer`, `glDeleteTextures`) |
| `hid` | `include/game/input*.h` (buttons, circle pad, touchscreen sampling) |
| `ndsp` / `snd` | `include/nn/snd/CTR/Common/snd_Adpcm.h`, `include/game/audio_dsp.h`, DSP lock/sync helpers |
| `math` / `nstd` | `include/nn/math/*` (`nn::math::MTX34Copy` at `0x195334`), `nn::nstd::ARMv6::MemCpy` (`0x18E764`) |
| `crt` / ARM runtime | `__dso_handle` (`0x100000`), `__aeabi_atexit` (`0x164EBC`), `__aeabi_memcpy`, `__aeabi_vec_ctor_nocookie_nodtor`, `__ARM_common_mem*` |

## Target source folder

Consolidate `src/sdk/`, `src/sdk2/`, and scattered `sdk`-profile units into `src/sdk/{os,svc,ipc,fs,gx,hid,snd,apt,fnd,math,nstd,crt}/`, applying evidence-backed `nn::` / `ctr` names in `config/names.json`.

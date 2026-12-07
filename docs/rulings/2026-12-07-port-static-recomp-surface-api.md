# Ruling 2026-12-07 — port as a static recompilation in Rust; Surface first; single screen; learning-hub API

**Decision (user, 2026-12-07).** Refines item 4 of `2026-10-26-readability-then-100-and-port-direction.md`
(port later, Rust, Windows/Surface first, the owner's ToeJam & Earl port as the read-only reference).

1. **Static recompilation, not a source port.** A Rust runtime recompiles the user's own `code.bin` at
   first launch (ARM11 front end → Cranelift, cached locally), guided by this decomp's function
   catalogue, names and types; Rust overrides replace chosen functions by address. Nothing generated
   from the game, and no game bytes, assets or keys, is committed or distributed. This mirrors the
   ToeJam & Earl port's first-launch engine. The port does not wait for 100% matching; matching and
   readability continue and feed it names, types and subsystem knowledge.
2. **Targets.** Windows first, on the owner's Microsoft Surface (pen and touch); Linux later (developer
   PC); no web build for now. This supersedes the "iPad input" item of the P level in
   `docs/ACCEPTANCE.md`.
3. **Single-screen UI**, in tiers: compositor presets of the two 3DS screens first (portrait stacked by
   default; landscape focus with a large writing pad, and side by side, as toggles; switched per scene),
   then per-scene layout reflow, and a native UI only if reflow hits limits.
4. **Input.** The pen is the primary writing input (palm rejection on); finger touch drives buttons and
   is the fallback for writing. Strokes reach the handwriting recogniser normalised to the original
   touch-pad space and point density.
5. **Learning-hub API (long term).** Three layers: a content export from the user's dump, headless
   engine services (handwriting recognition, answer grading, dictionary lookup), and a live session
   (events, learner records, drill commands); versioned JSON over HTTP with schemas generated from the
   Rust types. First consumer: the owner's Japanese plugin for LearnHarness (fork
   `https://github.com/mooki000/learnharness`, branch `local/provider-models-fast`, commit
   `2fb3206a1e873aaf0b7eb4671504424994db31a8`; the plugin itself is private). Game content stays on the
   user's machines.

**Where:** the port lives in its own GPL-3.0-only repository (`kanken-training-2-port`), local for now.
Its `docs/PLAN.md` holds the milestones; `docs/POST_DECOMP.md` here links the two.

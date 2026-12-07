# Ruling 2026-12-07 — port: owner answers to the open questions

**Decision (user, 2026-12-07)**, completing `2026-12-07-port-static-recomp-surface-api.md`:

1. **Target hardware:** the Microsoft Surface is **Windows x64**. Windows x86-64 is the first build
   target; AArch64 support in the recompiler stays but is not a priority.
2. **System shared font:** the 3DS system font is Rodin NTLG (Fontworks). The owner may have a copy;
2. **System shared font:** the 3DS system font is Rodin NTLG (Fontworks). The owner supplied a copy of
   FOT-Rodin Pro DB (same kanji design, standard Rodin kana); the port uses it locally as the default
   font file for its runtime shared-font block. The open fallback (Noto Sans CJK) stays documented for
   users without a copy. No font file is committed.
   reference emulator (and, if found, public save files are used for testing only, never committed).
4. **Learning-hub prompts:** LearnHarness may put game content (questions, dictionary text) into its
   prompts, including prompts to remote model providers. Game content is still never committed to
   or distributed with either repository.
5. **Reference emulator:** the integrator may obtain whatever 3DS emulator is needed (e.g. Azahar),
   run the owner's dump in it with scripted (TAS) input, compare frames/audio/state with the port, and
   create save data for testing. Emulator binaries, dumps, saves and captures stay outside the
   repositories.

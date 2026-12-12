# FoMT Decompilation Handoff (vanisroyle/fomt `main` @ `c6c9ef6`)

Last merged commit on `main`: `c6c9ef611a2221bfbc18b5c58bcb24b382eb46a3` (https://github.com/vanisroyle/fomt/pull/289).
All active work has stopped to preserve quota.

## Summary

- **Original assembly functions at start:** 2,626
- **Remaining assembly functions in `asm/*.s` on `main`:** 616 (~76.5% of original assembly functions moved to C++).
- **Readable `NONMATCHING=1` C++:** Several of the remaining 616 assembly routines (including all 20 remaining `code_linkonce.s` routines, C1 `GameStateMapScene_Draw`, and F2 routines) already have readable C++ behind `#if defined(NONMATCHING) && NONMATCHING != 0` while keeping the original assembly for the byte-identical default build.
- **Verification on `main`:** Confirmed after merging PR #289 (`c6c9ef6`): `make compare` passes (`fomt.gba: OK`) and `make NONMATCHING=1` links cleanly.

---

## Done (Merged to `main`)

### 1. Translation & Modding Tooling (Ready to Use)
- **Editable dialogue text:** All 1,328 RIFF scripts extract to UTF-8 text files and rebuild into the ROM, with overflow placement for longer translations (https://github.com/vanisroyle/fomt/pull/13).
- **Vietnamese font support:** 134 accented Vietnamese glyphs (including stacked accents) added using reclaimed kanji glyph slots and verified in mGBA. Build flag: `VIETNAMESE_FONT=1`.
- **Editable event scripts:** All 1,328 scripts convert to readable `.evt` bytecode files with labels and `STR_n` references, reassembling byte-identically and verified in mGBA (https://github.com/vanisroyle/fomt/pull/147).
- **Editable non-script text tables:** ~3,337 strings covering item names, menus, character names, and books (https://github.com/vanisroyle/fomt/pull/182).
- **Editable graphics & world maps:** Indexed PNG export/import with game compression and relocation; 353 of 356 compressed streams editable (world maps added in https://github.com/vanisroyle/fomt/pull/210).
- **Editable audio:** M4A songs and DirectSound samples editable and rebuildable (https://github.com/vanisroyle/fomt/pull/115).

### 2. Decompilation Ranges Completed or Nearly Complete
- **A (Boot / system):** Nearly complete; only 5 small/stub routines remain across `hardware.s`, `main.s`, `more_items.s`, `sram_proxy_2.s`.
- **B (Intro & new game):** 57 of 62 matched; 5 routines remain in `asm/intro_scene.s` (2) and `asm/new_game.s` (3). Obsolete duplicate PR #141 closed.
- **C1 (`game_state` part 1):** All 211 functions decompiled (matching + readable `NONMATCHING` C++, finished in https://github.com/vanisroyle/fomt/pull/289). Only `GameStateMapScene_Draw` stays in `asm/game_state.s` for default matching.
- **C2 (`game_state` part 2):** Substantially decompiled, plus callback/switch-table relocations (https://github.com/vanisroyle/fomt/pull/329).
- **D1 (Entities part 1):** 95 of 98 matched; 3 large routines parked in `asm/code_entities_part1.s` (near-miss notes in memory under `files/fomt-decomp/d1_near_miss.md`).
- **D2 (Entities part 2):** Substantially decompiled; 7 routines remain in `asm/code_entities.s` (farmer update near-miss notes in `files/fomt-decomp/d2_f0ec_notes.md`).
- **D3 (NPC entity code):** Fully decompiled and merged (final routine in https://github.com/vanisroyle/fomt/pull/319).
- **E (Script area & actor leftovers):** Fully decompiled (`code_0803A8A4.s` and `code_actor_0809BFE8.s` removed).
- **F2 (Message, dialogue, festival, frisbee):** All functions now have matching or readable `NONMATCHING` C++ (finished in https://github.com/vanisroyle/fomt/pull/320).
- **F3 (Horse race, medal exchange, childhood memory):** Substantially decompiled and named.
- **G1 (`code_809E804` NPC/map):** 131 of 146 matched; 14 functions remain in `asm/g1_npc.s` (parked notes in `files/fomt-decomp/g1_parked.md`).
- **G2 & G3 (`code_809E804` map/festivals):** Substantially decompiled; remaining routines are in `asm/code_809E804.s`.
- **G5 (Memory / `malloc` / `free` / Joybus):** Convertible C++ complete; `Unpack` and custom-ABI helpers stay in `asm/code_080D102C.s` and `asm/code_080D0C68.s`.
- **H1 & H2 (`code_linkonce.s` templates/inlines):** All 434 routines either matched to C++ or given readable `NONMATCHING` C++ (final pair merged in https://github.com/vanisroyle/fomt/pull/333).

### 3. Readable Build (`make NONMATCHING=1`)
- Links cleanly (https://github.com/vanisroyle/fomt/pull/316) and boots in mGBA through the title screen, new-game setup (name, birthday, farm, dog), and Thomas's first farm dialogue with legible text and working A-button advance (boot and relocation fixes merged in PRs #322–#324, #326–#327, #329–#332).

---

## To-Do (Next Steps on the Cheaper Plan)

### 1. Scope: core gameplay only (user direction 2026-12-11)
The user has scoped the remaining work: ONLY core gameplay code needs decompiling — farming, relationships, events, scenes, entities, menus. Low-level routines do NOT need decompilation: libc/syscall glue, DMA/IRQ/interrupt wrappers, SRAM proxies, `Unpack` custom-ABI helpers in `asm/code_080D102C.s`, `asm/code_lib_*.s`, `asm/interrupt.s`, `asm/hardware.s` (pure hw), and `asm/code_linkonce.s` template glue may remain in assembly permanently.

Core files in scope: `asm/code_0803EE94.s` (F1 event script dispatchers + menu/scene routines), `asm/code_809E804.s` (farming/field), `asm/g1_npc.s` (NPC relations), `asm/code_entities*.s` (farmer entity), `asm/game_scene.s`, `asm/game_state.s`, `asm/new_game.s`, `asm/intro_scene.s` (core scenes), `asm/more_items.s`.

### 1a. Remaining Assembly Files on PR #334 branch (139 labeled functions total)
| File | Remaining Asm Funcs | Notes |
|---|---:|---|
| `asm/code_0803EE94.s` | 88 | F1 script dispatchers plus F3-F9 menu/scene routines; all are 650+ bytes now (small ones done) |
| `asm/code_809E804.s` | 27 | G4 plus remaining G2/G3 routines; includes giant func_080C608C (2,572 insn lines) |
| `asm/g1_npc.s` | 7 | Remaining G1 functions (near-miss notes in `files/fomt-decomp/g1_parked.md`) |
| `asm/code_linkonce.s` | 5 | 5 large template/inlined routines (1.2K-8.9K bytes each); readable NONMATCHING C++ merged |
| `asm/code_entities.s` | 1 | func_0802F0EC (notes in `files/fomt-decomp/d2_f0ec_notes.md`) |
| `asm/code_entities_part1.s` | 1 | 1 parked large D1 routine (seeds in `files/fomt-decomp/d1_seeds/`) |
| `asm/intro_scene.s` | 2 | 2 remaining piece B routines |
| `asm/new_game.s` | 2 | 2 remaining piece B routines |
| `asm/code_080D102C.s` | 6 | `Unpack` custom-ABI helpers (intentionally kept in asm) |

Progress on PR #334 so far: 380+ routines decompiled with byte-exact matching (`make compare` -> `fomt.gba: OK`, `NONMATCHING=1` links). Recent exact-match techniques are documented in the session memory notes: gcc2 literal-pool placement is control-flow-driven (pools dump at barriers after unconditional jumps), malloc/free null-check elimination requires inline asm, and straight-line constructors hit register-allocation noise walls.

### 1b. Nonmatching fast-path integration (validated 2026-12-11, commits faeb5d1/abcf525)
Byte-exact matching of the big remaining routines dies on gcc2 register-allocation noise (proven plateaus at 62-65% mnemonic match after days of permutation). The productive path: transcribe to clean readable C++ and integrate as NONMATCHING — wrap the asm body in `.ifndef NONMATCHING`/`.endif` inside `asm/*.s`, write the C++ under `#if defined(NONMATCHING) && NONMATCHING != 0` in a src file with `SECTION(".text.g1_<addr>")`-style placement plus explicit `src/<file>.o(.text...)` lines in `fomt.lds` (empty sections in matching mode = no layout change). Verify `make compare` -> `fomt.gba: OK` AND `make NONMATCHING=1` links. Permutation-mangled champions in ~/permutations are NOT the right source — write clean C++ from the structure analysis, dropping all register pins and asm hacks. Template: `src/g1_calendar_scene.cc` (func_080A25B0 runner + func_080A220C constructor). Transcription correctness notes: in gcc2 output `negs`-produced masks like -4/-0x7d are `~3`/`~0x7c` bitfield clears; cmp-cascades where all cases store the same value collapse to unconditional stores.

### 2. Parallel workflow status
- Organization ACU quota exhausted (HTTP 403 on child-session creation since wave 5). Parallel waves resume when quota is replenished; wave 5 has 13 suspended sessions plus wave 6 units ready to recreate. Manual decompilation continues meanwhile on PR #334.

### 2. One Open PR Left on GitHub
- PR #158 merged. Current work: PR #334 (open, do not merge yet) accumulates byte-exact decompilation.

### 3. Readable Build (`NONMATCHING=1`) Runtime Polish
- Fix corrupted farm and dialogue-window backgrounds in the `NONMATCHING=1` build (stale absolute graphics/tile/palette pointers in mGBA).
- Verify the frisbee minigame in mGBA (via debug entry if normal gameplay does not reach it).
- Double-check the horse-race cancel value in PR #333 on `main` (Devin Review flagged a carried-over finding id on the final head).

### 4. Known Asset / Modding Limitations (Optional Polish)
- Two map tiles remain read-only because their palette owner is not yet identified (definition 11 tile 399, definition 15 tile 647).
- About 50 of 280 world-map compressed streams cannot grow past their original compressed size due to unknown pointer-shaped words (in-place edits that fit still work).

---

## Quick Resume Reference

- **Repo:** `vanisroyle/fomt` (default branch `main`)
- **ROM:** Place US `baserom.gba` (SHA-1 `a2fc3574f0a65a4fcf7682fb274b9d7eebdef963`) in repo root (gitignored; never commit).
- **Default matching build:** `make compare` -> must output `fomt.gba: OK`.
- **Readable build:** `make NONMATCHING=1` -> outputs `fomt-nonmatching.gba`.
- **Vietnamese font build:** `make VIETNAMESE_FONT=1`.
- **Recommended next decomp order:**
  1. Continue exact-match decompilation on PR #334 (parallel waves when quota returns, manual otherwise).
  2. Fix `NONMATCHING=1` background corruption in mGBA.
  3. CORE gameplay routines to prioritize (user request: farming, relations, events):
     - func_080A0B18 (g1_npc, ~5.8K): NPC interaction — friendship/love/gifting — relationships core
     - func_080A6660 (code_809E804, ~3.6K): ApplyFieldPlotToMap — farming core
     - func_0802F0EC / func_080204CC (entities): farmer item/collection events and movement
     - func_080A220C (g1_npc, 932b): proposal-candidate scene constructor
     - func_080A25B0 (g1_npc, 912b): calendar scene state machine (jump-table switch, key input)
     - func_08045638 (code_0803EE94, 724b): bachelorette rival-event calendar scheduling
     - F1 script-command dispatchers (giant switches in code_0803EE94): the event system's content
  4. Validated exact-match techniques in session memory notes (division idiom for signed rounding, switch-case source ordering, pool-fold defeat via base-then-+=, asm("memcpy") aliasing).

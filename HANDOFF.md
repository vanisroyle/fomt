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

### 1. Remaining Assembly Files on `main` (616 functions total)
| File | Remaining Asm Funcs | Lines | Notes |
|---|---:|---:|---|
| `asm/code_0803EE94.s` | 425 | 132,211 | Largest remaining block: F1 script dispatchers (8 giant switch routines) and untouched ranges F4–F8 |
| `asm/code_809E804.s` | 91 | 57,423 | Mostly untouched range G4 (~54 funcs) plus remaining G2/G3 routines |
| `asm/code_linkonce.s` | 20 | 18,209 | Readable `NONMATCHING` C++ already merged (#328, #333); asm kept only for byte-matching |
| `asm/code_080D102C.s` | 20 | 703 | `Unpack` custom-ABI helpers (best kept in asm) |
| `asm/g1_npc.s` | 14 | 7,809 | Remaining G1 functions (near-miss notes in `files/fomt-decomp/g1_parked.md`) |
| `asm/code_entities.s` | 7 | 6,020 | Remaining D2 routines (near-miss notes in `files/fomt-decomp/d2_f0ec_notes.md`) |
| `asm/code_libc_string.s` | 7 | 371 | Standard libc stubs (usually relinked from agbcc libc) |
| `asm/code_lib_syscall.s` | 6 | 43 | GBA BIOS syscall stubs (keep as asm) |
| `asm/code_lib_sram.s` | 6 | 223 | SRAM library stubs |
| `asm/code_080D0C68.s` | 6 | 428 | Low-level G5/rand helpers |
| `asm/new_game.s` | 3 | 2,086 | 3 remaining piece B routines |
| `asm/code_entities_part1.s` | 3 | 5,293 | 3 parked large D1 routines (dog update, sliding, farmer update; seeds in `files/fomt-decomp/d1_seeds/`) |
| `asm/intro_scene.s` | 2 | 3,359 | 2 remaining piece B routines |
| `asm/hardware.s` | 2 | 645 | 2 remaining boot/hardware routines |
| `asm/game_state.s` | 1 | 2,175 | `GameStateMapScene_Draw` (readable `NONMATCHING` C++ already merged in #289) |
| `asm/sram_proxy_2.s` | 1 | 49 | 1 boot/system stub |
| `asm/more_items.s` | 1 | 34 | 1 boot/system stub |
| `asm/main.s` | 1 | 78 | 1 boot/system stub |

### 2. One Open PR Left on GitHub
- https://github.com/vanisroyle/fomt/pull/158 (`Decompile G2 batch 24: RunChickenFeedingScene`, `0x080AE4E4`): Byte-matching G2 routine with clean Devin Review, but its branch (`devin/1795098451-g2-batch28`) has merge conflicts with `main`. Rebase onto `main`, re-run `make compare`, and merge.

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
  1. Rebase and merge https://github.com/vanisroyle/fomt/pull/158.
  2. Fix `NONMATCHING=1` background corruption in mGBA.
  3. Tackle untouched ranges in `asm/code_0803EE94.s` (F4–F8, then F1 script dispatchers) and `asm/code_809E804.s` (G4).

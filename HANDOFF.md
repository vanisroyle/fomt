# FoMT Decompilation Handoff (vanisroyle/fomt `main` @ `da726ce`)

Last merged commit on `main`: `da726ce` — merge of [PR #334](https://github.com/vanisroyle/fomt/pull/334) (344 commits), which completed the decompilation of **all core gameplay logic**.

## Verification state on `main`

- `make compare` → `fomt.gba: OK` (byte-identical default build)
- `make NONMATCHING=1` → links cleanly, producing `fomt-nonmatching.gba`
- Required baserom: US `baserom.gba` SHA-1 `a2fc3574f0a65a4fcf7682fb274b9d7eebdef963` (gitignored, never commit)

## Campaign result

- **Original assembly functions at start:** 2,626
- **`src/*.cc` now:** 422 files, ~217k lines of C++
- **Every gameplay-logic function in the game is decompiled**: farming (fields, crops, animals, barn/coop, upgrades), relationships (NPC friendship, bachelorette love, rival events, gifting), the entire event/script system, festivals, minigames, all menus/shops/inventory/storage, entities (farmer, dog, horse, NPCs), fishing, mining, and the calendar/scene machinery.

### The script system core (finished in PR #334)

The game's event/relation heart is a pair of stack-based bytecode VMs plus their property resolver, now readable C++ behind `NONMATCHING`:

- `func_0803F8DC` — 327-opcode interaction script VM (`src/g1_script_vm_0803F8DC.cc`): NPC friendship/love opcodes, dialogue system, inventory/tool operations, animal and livestock operations, harvest sprite tasks, farmhouse upgrades, scene variant queueing.
- `func_08048FFC` — 562-entry GameScript command interpreter (`src/g1_script_commands_08048FFC.cc`): events, farm animal handling, barn/coop bushels, actor relocation, festival state. Nearly every opcode is a thin parameterized stub forwarding operation sub-id/type constants to shared implementation tails.
- `func_0804590C` — 590-entry script property resolver (`src/g1_script_property_resolver_0804590C.cc`): farmhouse upgrade levels, kitchen utensil ownership, save-progress flags, barn/coop state, animal affection, NPC schedule context.

These were transcribed **mechanically**: parse the jump table, extract per-case `bl` call sequences and immediate constants, generate the switch. Recipe preserved in memory notes for any future interpreter-style function.

### Decompilation method used throughout PR #334

Most functions are integrated as **readable nonmatching C++**: the original assembly stays in `asm/` (wrapped in `.ifndef NONMATCHING` / `.endif`) for the byte-identical default build, while the decompiled C++ compiles only into the `NONMATCHING=1` build. Transcriptions are compressed-faithful: structure and operation order faithful to the original, gcc2 vector-reallocation noise folded into simple loops, compression documented per-file in header comments.

Integration recipe per function:
1. Transcribe into `src/<name>.cc` inside `#if defined(NONMATCHING) && NONMATCHING != 0` with `SECTION(".text.<key>")` on the function.
2. Wrap the original asm body in `.ifndef NONMATCHING` / `.endif` — end the wrap at the next `thumb_func_start` (NOT `.section`), or interior fragments get swallowed and the nonmatching link breaks.
3. Add `src/<file>.o(.text.<key>);` to `fomt.lds` after the asm anchor covering the function's address (entities files use wildcard sorting, no lds edit needed).
4. Verify BOTH `make compare` → `fomt.gba: OK` AND `make NONMATCHING=1` → `grep -c 'Error'` = 0 before committing.

## What remains in assembly (and why)

**14 real functions** plus interior fragments and intentional low-level routines:

### Render machinery (deliberately descoped as low-level)
- `func_0806A1F4` — display/DMA setup (8.8 KB)
- `func_0807628C` — sprite/OAM render loop (3.1 KB)
- `func_080962F0` — inventory screen force-blank init (2.2 KB)
- `func_080983E8` — OAM-entry attribute construction (1.5 KB)
- `func_08099ACC` — resource slot render helper (2.8 KB)
- `func_080019D8`, `func_080024E0` — intro cinematic visuals (graphics upload + OAM animation; the intro's *logic* is in the decompiled script system)

### Intentionally permanent assembly
- BIOS syscall wrappers: `ArcTan2`, `CpuFastSet`, `CpuSet`, `IntrWait`, `SoftReset`, `Sqrt` (`asm/code_lib_syscall.s`)
- libc: `memcmp`, `memcpy`, `memmove`, `memset`, `strcat`, `strcpy` (`asm/code_libc_string.s`), `__udivsi3`, `__umodsi3`, `Unpack`, `Font_DecodeGlyph`, 6 small helpers in `asm/code_080D102C.s`

### Special cases
- `GameStateMapScene_Draw` — encoded as raw `.byte` blobs (not decoded instructions) in `asm/game_state.s`; transcribing requires manually decoding the bytes first.
- ~28 `sub_*` labels — interior epilogue/tail fragments of decompiled functions, not independent functions; they remain because they're still referenced by neighboring assembly in the matching build.

## Translation & modding tooling (unchanged, ready to use)

- Editable dialogue text: all 1,328 RIFF scripts extract/rebuild with overflow placement (PR #13)
- Vietnamese font support: `VIETNAMESE_FONT=1` build flag
- Editable event scripts: `.evt` bytecode files (PR #147)
- Editable text tables: ~3,337 strings (PR #182)
- Editable graphics/world maps: indexed PNG export/import (PR #210)
- Editable audio: M4A songs + DirectSound samples (PR #115)

## If continuing

The only remaining work is optional polish: the render machinery and intro visuals above (multi-hour each, no gameplay value), or decoding `GameStateMapScene_Draw`'s byte blobs. Everything a player or modder touches is already C++.

# How the source gives the original's machine code

| | |
|---|---|
| `src/c/` | the files that were written in C, with their data. The names have at most 8 letters, because DOS allows no more. `game.h` has the types, variables and functions of the game, `library.h` those of the C library |
| `src/asm/` | the parts that were written in assembly, with their data, and the four sound drivers |
| `src/centurio.lnk` | the order of the files for the linker |
| `config/files.txt` | where the code, the data and the empty variables of every C file begin in the original |
| `config/functions.csv` | all functions: address in the original, name and file |
| `config/variables.txt`, `symbols.txt`, `drivers.txt` | where the variables and the other names are in the original |
| `config/compilers.txt`, `game_files.txt` | the files of the original toolset and of the game that are needed, with their SHA-256 |

This file is about the wordings. How the whole program is put together is in `rebuild.md`.

An address like `2:ccac` means overlay 2, offset `ccac`. Overlay 0 is the part that is always in memory.

## The tools

    tools/.venv/Scripts/python.exe -I tools/unpack.py             finds the compilers in your folders and copies them to work/compilers
    tools/.venv/Scripts/python.exe tools/build.py                 builds the whole game, and compares it with the original
    tools/.venv/Scripts/python.exe tools/drivers.py               the same for the four sound drivers
    tools/.venv/Scripts/python.exe tools/whole.py                 compares every C file on its own, code and data
    tools/.venv/Scripts/python.exe tools/whole.py turn --show     only one file, with the differences side by side

The compilers run in DOSBox without a window.

## What counts as the same

Every byte, including all addresses, of whole files as the compiler makes them.

**Neighbours.** When two values are added or compared, the compiler loads the one first whose declaration has the higher place in a small table in its memory. The table starts again after 16 or 17 declarations, so what was declared before a function can swap two loads in it. This also holds for the local variables of the functions before it. The headers of the original are lost; the order at the top of each file is one that is right for all its functions. While you work on a wording, always check the whole file: a right one can look wrong with the wrong neighbours.

## The compiler

The options are `/c /W0 /Gs /Gc /Os /Oelg`: small code, Pascal calling order, no stack checks, variables in registers, loops, and repeated expressions over a whole function.

The compiler is the first Microsoft C 6.0, with files from 8 March 1990 [proven]. The disk images it came from are in the format of the old copy program HD-COPY, which `unpack.py` can read. Nearly all other sets that are called "6.0" are 6.0a of September 1990, which is younger than the game (29 May 1990) and makes slightly different code: other places on the stack, another order of loads, bytes that take a detour through `al`. With 6.0, all of these come out right without any tricks. C 5.1, which the credits also name, is not needed for any function.

## Wordings that matter

- Repeated expressions are written out in full, `battle_units[unit].side`, without pointers or helper variables. The compiler finds them itself and may keep them on the stack.
- Loops over tables have an index. The compiler turns it into a pointer.
- The order and the names of local variables do not matter. Their places on the stack follow the order in which they first appear in the statements: the first one gets the deepest place. So a wrong place shows which variable the programmer used again for something else.
- The order of the declarations of global variables does matter: of two that are added or compared, the one declared later is loaded first. In the original that is mostly the one with the higher address.
- `int` or `WORD` shows in the code even where it makes no difference to the result: a constant stays in a register only if the next one has the same type.
- A text that is used in several places is one named array, like `no_dos_memory_text`. The compiler never shares equal texts.
- `jb`, `mul` and `shr` mean unsigned, `jl`, `imul` and `sar` signed.
- `x = x > 280 ? 280 : x;` and `if (x > 280) x = 280;` give different code, and so do `v = a; if (c) v = b;` and `v = c ? b : a;`.
- `a = b = 0;` stores `b` first. So the order in such a chain shows in the code.
- A calculation in steps, `x = a * b; x += c;`, stays in one register from the start. `x = a * b + c;` is made in `ax` and copied at the end.
- A point can be a `Point` or two plain numbers, `smoke_x` and `smoke_y`. The compiler places them on the stack in different ways.
- `if (c) strcat(s, a); else strcat(s, b);` and `strcat(s, c ? a : b);` differ: in the first, both ways push the text themselves and only the rest of the call is shared.
- The same few lines at the end of two `case`s, written out twice, become one piece of code with a jump to it. A `break` out of one shared `case` does not give the same jumps.
- A signed index in one place, `table[(int)n]`, keeps the compiler from sharing the expression with the other places. This can change the order of two loads.
- The programmer often used a variable again for something else: in `enemy_fleet_lose_ships`, `ships` later counts the cavalry and `sunk` the men, and in `fleets_rebuild_foreign` the counter of a loop then holds the type of the fleet. Each variable has its own place, so this shows in the code. If the frame is too large, try to merge two variables.
- The other way round, one more variable can be right: `men = min(...)` before two uses, or `roman_y` for one half of a sum. `table[n].sprites = sprites = sprites_load(...); if (sprites == 0)` made `battle_pictures_load` the same: without the variable, the pointer into the table starts at another field. `sprites = ship_sprites[ship]; sprite_draw(&sprites[heading], x, y);` solved `ship_draw`; `sprites + heading` instead of `&sprites[heading]` gives different code.
- After copying a structure, `horses = chariot_positions[3];`, the programmer may still read the original: `place.x = chariot_positions[3].x + 9;` made `medics_play` the same.
- `if (a) f(5); else if (b) f(30); else f(15);` and `f(a ? 5 : b ? 30 : 15);` differ, because the calls share only their end.
- `result |= 2;` and `result = 2;` differ even where the old value is 0. With `=`, a new value begins, and the compiler may put it into another register, or into one at all. This solved `naval_battle_run`.
- `x = y = 0; for (n = 0; ...)` and `for (x = y = n = 0; ...)` differ in the registers.
- What comes after a loop shapes the loop. The same last statement written out in both branches, or `result = -1; break;` in the `case` itself, puts the test of the loop at its end.
- `facing = orders[0] >> 6; orders[0] = facing << 6;` loads, masks and stores. `orders[0] &= 0xc0;` changes the byte in place.
- `for (item = 0; (item = menu_choose(&menu, item)) == 0xff; item = 0) ;` keeps the variable in memory, `do ... while` puts it into a register.
- `&table[n]` and `table + n` differ, in both directions: `game_prepare` needs the first.
- An unused place on the stack, or a variable in a better place than it seems to need, is a trace of something that the compiler removed. Think of the plain way to write it first: separate steps instead of one long condition, one value for each case even if two are equal, a small record. `rebuild.md` has the list.
- The same expression assigned a second time leaves such a place too: `battle_unit_turn` works out `wanted` again in the branch that turns the unit.
- Two variables can have the same place on the stack if the first is no longer needed: `place` and `result` in `race_result_show`. What looks like one variable may be two.
- `x->size = size;` and then `x->size` keeps the number in its register; with `size` it is loaded again, if the address of `size` was given away before (`load_pixels`).
- The comparison with a second variable that is 0, `if (legion == other)`, leaves a store that `if (legion == 0)` does not have. This solved `event_happen`.
- `least = cohort_minimum[...]; if (cohort < least) cohort = least;` and the same without `least` differ in the order of the code. This solved `battle_armies_create`.
- If nothing but places on the stack is left, look for a key, a counter or a flag with a variable of its own. In `battle_orders_change`, the key that was pressed must not share one with the unit under the mouse.

## The linker

The game was linked with Plink86plus, version 2.24 of 7 December 1987, as Phoenix sold it. These were tried:

| Linker | What it is | Result |
|---|---|---|
| Plink86plus | version 2.24 of 1987, Phoenix's own edition | links the whole game, byte for byte the same as the original [proven] |
| PLINK86 | version 1.30 of 1984 | links plain programs; for overlays it needs an overlay library of its own, which is missing |
| Plink86plus for Clipper | version 2.24 of 1987, two builds of the edition that came with Nantucket Clipper | "Modules are not Nantucket format, can't link": it takes only modules made by Clipper |

The machine code and data of the modules `OVLYV` and `OVUSERM` in its `OVERLAY.LIB` are the same as in the game, apart from addresses that a linker fills in [proven].

## What linking shows

About the original [proven, since the result is the same]:

- The command for the data is a last `SECTION INTO OVL0` behind `END`. All sections are in `OVL0`.
- Without `NODEFLIB`, the linker asks for the library that the compiler names in every module, and waits for an answer.
- Modules begin at even addresses. A filling byte shows the end of one; there are more ends that cannot be seen.
- The linker takes modules out of the library in the order in which it meets their names, and makes the nine ways into the overlays in that order too.
- The variables from `ac60` on had no start value and were known to all modules ("communal"). The linker gives them their places in the order in which it meets their names.
- The table `mark_by_display` belongs to the module of `mark.asm`. If another module has it, the linker thinks that the overlay is called from there and makes a tenth way in.

What only linking can find, and the comparison of single functions cannot:

- `offset NAME` in assembly has to be `offset DGROUP:NAME` for data, or it counts from the wrong place.
- An address written as a plain number is right only as long as nothing moves.

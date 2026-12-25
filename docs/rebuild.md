# The build, and what it shows about the original

`tools/build.py` compiles and assembles the 79 files of `src/` once each, and Plink86plus 2.24 links the objects as they are. LZEXE 0.90 packs the program at the end:

| | the same |
|---|---|
| `CENTURIO.EXE`, packed | 32,429 of 32,429 bytes: the whole file |
| the program in it, unpacked | 45,328 of 45,328 bytes, and all 56 places to relocate |
| `OVL0.OVL` | 96,272 of 96,272 bytes: the whole file |
| the four sound drivers (`tools/drivers.py`), unpacked | 730, 2,426, 884 and 1,711 bytes: all |
| the same, packed | 687, 2,108, 813 and 1,426 bytes: all |

The original is only read to compare. The library SLIBCE of Microsoft C 6.0 and the overlay loader of Plink86plus are linked in, as in the original.

In the game the drivers are packed inside `CENT.DAT`, together with the pictures; that file is not built. The original packer is not known. `tools/lzss.py` is our own and gives the same bytes: classic LZSS with a window of 4,096 blanks, start at FEE, matches of 3 to 18 bytes, searched in binary trees, where the first of the longest matches wins [proven].

## How the files are compared

`tools/whole.py` compiles every C file once and compares the object as it is. All its code in one piece, its data with start values and its empty variables have to be the same at the addresses in `config/files.txt`.

## What the compiler does with data [proven with test files]

- For each function it writes first its texts, together with the texts in the start values of the variables defined since the function before; then those variables, in the order of their definitions. So the texts of the first function of a file come before the variables at its head.
- The data of the original has the same order as its code. So the borders of the files show in the data, and filling bytes in the code confirm them.
- Empty `static` variables lie in the order of a number made from the name: the sum of its letters as capitals, modulo 256. With the same number, the one defined last comes first. Our names have to be chosen so that the order is right.
- Empty variables that are not `static` keep the order of their definitions in the object. The linker places them ("communal").
- Texts are packed without filling bytes. Arrays, structures and words begin at even addresses, single bytes anywhere.

## What the order of the declarations does [proven with test files]

- Every declaration takes a place in the compiler's symbol table: variables, prototypes and their named parameters, types, local variables. Macros do not.
- Of two values that are added or compared, the compiler loads the one first whose place has the higher class (place modulo about 17). So the order of declarations shows in the code.
- The names in an object follow the table too. The linker goes by them: for the order of the modules out of a library, of the ways into the overlays, and of the empty variables that are not `static`. That gave more evidence of the original order.
- The headers of the original are lost. Each file declares only what it uses, in an order that fits all this evidence; others may fit as well. A parameter without a name takes no place in the table. That is why some prototypes name their parameters and others only give the types: the choice was made so that the places fit, and it is not evidence of how the original wrote them. The names of variables and files are ours.

## Linking

- The graphics files came out of a library: only then do their code and data lie where they do in the original. `build.py` makes it, the list is in `src/centurio.lnk`.
- Data in assembly needs `assume ds:DGROUP` before it. Without that, MASM leaves out the group, and the linker is 40h off.
- The packed file shows that nothing was changed between linking and packing: the header that Plink86plus writes goes through LZEXE as it is.
- The drivers are linked with Microsoft's LINK 5.10. Plink86plus fills them up to 16 bytes.

## What leaves traces without code [proven with test files]

- Equal branches are merged, and then the condition is removed, but it still counts as a use of its variables. So `a ? 24 : 24` or three separate `swap = -1` give other registers and other places on the stack than one condition would.
- An ordinary number leaves no empty place on the stack in code without branches, even if it is set and never read. An array, a record, or a variable whose address was used does, also when its value is used.
- Variables that are not needed at the same time share a place.
- A `long` that is used in one branch and then cut to a word leaves a place too.

Functions where this shows:

| Function | What the source has |
|---|---|
| `load_pixels` (archive) | the size of the planes is a `long` |
| `drivers_decide` (chariots) | the two stretches of the track are separate steps, `if ... else if`, for `before` and for `curve` |
| `race_result_show` (ceremony) | time, distance and coin toss are separate steps, each sets `swap` |
| `cursor_reserve_background` (cursor) | the size is chosen for each kind of graphics, and two kinds have the same: `? 24 : 24`. Some condition stood there; that it was this one is a guess |
| `ship_update_bounds` (shots) | the height goes through a small record. That it is a record of two bytes shows in the code; what kind does not, so ours, with a `width` that is not used, is a guess |

## Open: matches with workaround

- `legion_fit_aboard` (legions) adds up ships, and nobody uses the sum. Without it the code differs. The machine code loads every number for a second use, and the same loop stands in `legion_embark`, where the sum is needed. So the original probably had it too, but that is not proven. About 650 other versions were tried, none is the same.

## Odd, but so in the original

- `battle_unit_turn` (battlese) works out the same value twice: the machine code does it.
- `drivers_decide` (chariots) gives `farthest` no first value, and `random_below(1)` in `race_result_show` is always 0.
- `unused_text` (turn), `unused_bytes` (screen), `unused_byte` (battledr) and a few variables with `unused` in their names are memory that the original reserves and no code uses.

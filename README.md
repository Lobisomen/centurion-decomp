# Centurion: Defender of Rome, matching decompilation

This is a reconstruction of the source code of *Centurion: Defender of Rome*, the strategy game for DOS by Bits of Magic, published by Electronic Arts in 1990. A clean build with the original toolset gives `CENTURIO.EXE` and `OVL0.OVL` again, byte for byte the same as the original files.

It was worked out from the machine code of version 1.00B (29 May 1990). About three quarters of the functions were written in C, for Microsoft C 6.0, the others in assembly, for MASM 5.1. The linker is Plink86plus, and LZEXE 0.90 packs the program at the end.

**No files of the game are in here.** The source does contain the texts and tables that are part of the program. For the comparison, and to play, you need your own copy.

## Status

| | The same as in the original |
|---|---|
| `CENTURIO.EXE`, packed as it was sold | 32,429 of 32,429 bytes: the whole file |
| `OVL0.OVL` (five overlays and the data) | 96,272 of 96,272 bytes: the whole file |
| The sound drivers for PC speaker, AdLib, Roland MT-32 and Tandy | all four, packed and unpacked |

Everything in the two files is compiled, assembled and linked from `src/`: code, texts, tables, start values and empty variables. Nothing is taken from the original, it is only read to compare. The C library and the overlay loader come from the compiler and the linker, as they did in 1990.

The drivers are built and compared on their own. The game loads them from `CENT.DAT`, which also holds the pictures; that file is not built here.

### What is open

One function, `legion_fit_aboard`, matches with a workaround: it needs a sum that nobody uses. In two others, `cursor_reserve_background` and `ship_update_bounds`, the machine code shows what kind of thing the original had, but our wording is a guess. `docs/rebuild.md` has the details.

The machine code does not hold names, comments or the names of the files, so all of these are new. The borders of the files are read from the original, and so is the order of the variables. The code is one that gives the same bytes. It is probably close to what was written in 1990, but nobody can know for sure. The same file lists the places where the original does something odd.

## Requirements

- Windows. It has not been tried on other systems.
- Your own copy of the game, version 1.00B, on two disks. `config/game_files.txt` lists the files with their SHA-256.
- [Python](https://www.python.org/), tested with 3.10.
- [DOSBox](https://www.dosbox.com/) 0.74-3. The original compilers run in it, without a window.
- The original toolset. These programs are not free software and are not included. Use exactly these versions; Microsoft C 6.0a, for example, gives different bytes for some functions:
  - Microsoft C 6.0, the first release with files of 8 March 1990, **not** 6.0a
  - Microsoft Macro Assembler (MASM) 5.1
  - Plink86plus 2.24 of 1987, the edition of Phoenix itself
  - LZEXE 0.90 of 1989

## Building

The commands are for PowerShell, in the folder of the project.

1. Make a Python environment with the one package that is needed:

   ```powershell
   python -m venv tools\.venv
   ```

   ```powershell
   tools\.venv\Scripts\python.exe -m pip install -r requirements.txt
   ```

2. Make a folder `original` and copy all files of both game disks into it.

3. Copy `settings.example.ini` to `settings.ini`, and write into it where DOSBox and the original compilers are.

4. Get the original compilers ready. This looks through your folders, also inside of disk images (`.img`). The names do not matter, the right files are known by their content:

   ```powershell
   tools\.venv\Scripts\python.exe -I tools\unpack.py
   ```

5. See whether something is missing:

   ```powershell
   tools\.venv\Scripts\python.exe tools\ready.py
   ```

6. Build the game, and compare it with yours:

   ```powershell
   tools\.venv\Scripts\python.exe tools\build.py
   ```

The last line should be "The build is identical to the original." It takes about ten seconds. The two new files are in `work\build`. `work\build\GAME` has them together with the pictures and sounds of your copy, and runs in DOSBox.

The sound drivers are built and compared with:

```powershell
tools\.venv\Scripts\python.exe tools\drivers.py
```

If you change something in `src`, this shows which files differ, and with `--show` where:

```powershell
tools\.venv\Scripts\python.exe tools\whole.py
```

## Folders

| | |
|---|---|
| `src/c/`, `src/asm/` | the source |
| `src/centurio.lnk` | the instructions for the linker |
| `config/` | files, functions, variables and other names with their addresses in the original, only used to compare; the compilers and game files that are needed |
| `tools/` | the scripts that build and compare, see below |
| `docs/rebuild.md` | how the build works, what it shows about the original, and what is odd there |
| `docs/matching.md` | how the compiler and the linker behave, and which wordings give which code |

## Tools

| Tool | Purpose |
|---|---|
| `tools/unpack.py` | finds the original compilers in your folders and disk images, and copies them to `work/compilers` |
| `tools/ready.py` | says what is there, what is missing, and whether the game can be built |
| `tools/build.py` | compiles, links and packs the whole game, and compares it with the original |
| `tools/drivers.py` | the same for the four sound drivers |
| `tools/whole.py` | compares every file of the source on its own; `--show` prints the differences |
| `tools/check.py` | runs the original toolset in DOSBox, and compares machine code |
| `tools/lzss.py` | packs the sound drivers like the original |
| `tools/settings.py` | reads the folders from `settings.ini` |
| `tools/functions.py`, `tools/funcmap.py` | find all functions in the original |
| `tools/names.py` | names and addresses, from the lists in `config/` |
| `tools/centimage.py`, `tools/assets.py` | unpack the original program and its archives |
| `tools/omf.py` | reads the object files that the compilers write |

The first five are the ones to run. The others are used by them.

## How it was made

All of it comes from reading and testing one copy of the game. No leaked source code, source port or other decompilation of the game was used. The analysis and the code were written with the help of an AI, Claude by Anthropic.

These programs helped. Of the four, only Capstone is needed for building; step 1 installs it.

| Program | Used for |
|---|---|
| [Ghidra](https://github.com/NationalSecurityAgency/ghidra) | the first overview of the program, and first drafts of what the functions do |
| [Capstone](https://www.capstone-engine.org/) | reading the machine code: finding all functions, and showing where ours differs from the original |
| [Unicorn](https://www.unicorn-engine.org/) | running functions of the original in an emulated processor, to see what they really do |
| [decomp-permuter](https://github.com/simonlindholm/decomp-permuter) | trying out many wordings in C for some stubborn functions, until the machine code was the same |

## Legal

This is an unofficial project for preservation and study. It has no connection to Electronic Arts, Bits of Magic or anyone else who made or owns the game. *Centurion: Defender of Rome* and its parts belong to their owners.

No pictures, music, data files or programs of the game are in the repository, and none of the original compilers. The source does contain the texts and tables that are part of the program.

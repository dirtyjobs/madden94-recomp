# Madden NFL '94 — static recompilation

<p align="center">
  <img src="assets/boxart.png" alt="Madden NFL '94" width="300">
</p>

A native port of the 1993 Sega Genesis / Mega Drive game **Madden NFL '94**
(Electronic Arts / EA Sports, 1993; USA/Europe, `GM T-50676 -00`), built on the
[Genesis Recomp](https://github.com/mstan/segagenesisrecomp) framework. The game's own 68000 code is
translated to C at build time and compiled, so it runs without an emulator.

**Status: playable.** Boots through the opening credits and the setup menus, and plays exhibition
games: team select, the studio (scouting report, team matchups and the audibles screen included),
the coin toss, kickoff, play-calling, the snap and the play itself, turnovers, punting and field
goals, the quarter change, against a second player or the computer. On the tested routes 100 % of
the 68000's instructions execute as compiled native code (0 interpreted, 0 dispatch misses, 0
floor runs). The Z80 sound CPU is statically recompiled as well (`game/z80.json`, the two RAM
programs the cartridge uploads at boot): 99.99 % of its steps run as compiled code, the rest being
the boot upload's 7,821 interpreter steps. Music, the kick and the hits have been checked by ear in
play.

Not affiliated with the rights holders. No game files are included.

## Play

Download the AppImage from [Releases](https://github.com/dirtyjobs/madden94-recomp/releases):

```sh
chmod +x MNFL94Recomp-linux-x86_64-v0.1.0.AppImage
./MNFL94Recomp-linux-x86_64-v0.1.0.AppImage
```

The launcher asks for your own cartridge dump on first run (USA/Europe `.bin`/`.gen`, 2 MB) and
remembers it; you can also pass it directly:
`./MNFL94Recomp-linux-x86_64-v0.1.0.AppImage /path/to/mnfl94.bin`.

Runs on Ubuntu 22.04+, Debian 12+, Fedora 36+, Mint 21+ (glibc 2.35 or newer).

Controllers are detected automatically. Keyboard player 1: arrows for the d-pad, `Z` A, `X` B,
`C` C, `A` X, `S` Y, `D` Z, `Return` start, `Backspace` mode. `Esc` quits, `F11` or `Alt+Enter`
toggles fullscreen, `Shift+F1`–`F9` saves a state, hold `F1`–`F9` to load one, `F12` takes a
screenshot.

In game menus the d-pad moves and `C` (or `Return`) confirms.

Two players on one machine: player 2 is off by default. Edit `settings.ini` next to the binary (it
is written on first run) and set

```ini
[input.p1]
device = 1        ; 0 none, 1 keyboard, 2 gamepad, 3 both
[input.p2]
device = 2
```

Player 2's keyboard is `I`/`K`/`J`/`L` for the d-pad, `N` A, `M` B, `,` C, `Right Shift` start. A
gamepad assigned to player 2 is used for player 2 only, so player 1 can stay on the keyboard. The
coin toss and every play call need the player whose team is choosing to press, so 2P needs both
`device` rows set before starting a game. With only player 1's device set the game is a normal
one-player game: player 1 calls the plays and the computer picks and plays the other team.

## Screenshots

<p align="center">
  <img src="assets/shot-title.png" alt="Title screen" width="48%">
  <img src="assets/shot-team-select.png" alt="Team select" width="48%">
</p>
<p align="center">
  <img src="assets/shot-studio.png" alt="Studio menu" width="48%">
  <img src="assets/shot-coin-toss.png" alt="Coin toss" width="48%">
</p>
<p align="center">
  <img src="assets/shot-play-call.png" alt="Play calling" width="48%">
  <img src="assets/shot-in-game.png" alt="Run play result" width="48%">
</p>
<p align="center">
  <img src="assets/shot-field-goal.png" alt="Field goal result" width="48%">
  <img src="assets/shot-punt.png" alt="Punt" width="48%">
</p>

## What is and isn't included

The download contains the recompiled game code and the runtime. It does not contain the cartridge —
the game data is read from your own dump. That is why you need the game, and why no ROM, generated C
or assets extracted from the ROM live in this repository.

The port is matched to this exact dump:

| Field | Value |
|---|---|
| Header name | `Madden NFL '94` |
| Serial | `GM T-50676 -00` |
| Copyright / region | `(C)T-50 1993.AUG`, region `UEJ` (NTSC) |
| Size | 2097152 bytes (2 MB) |
| SHA-1 | `856d68d3e8589df3452096434feef823684d11eb` |
| SHA-256 | `a3174723796af6ab624d539cdcf2c1b395144bc95e100796193cd62b5200674a` |
| MD5 | `9ca0c88961d110eaef383a0d8e3f22f6` |
| CRC32 | `D14B811B` |

The cartridge's header checksum field does not match the word sum in the original dump; SHA-1, MD5
and CRC32 match the No-Intro release.

## Known issues

- Only exhibition games have been played end to end: one full quarter naturally plus a second
  quarter's worth of snaps, in two-player mode, and a scripted one-player drive against the computer.
  A complete four-quarter game, a season in progress and the playoffs have not been scripted (the
  season setup screen opens and reaches the season schedule, but no season game was played in a
  route).
- A field goal has been kicked and a punt returned, but a *made* field goal has not been reached yet:
  the one attempt captured was a 73-yard miss.
- The game has no widescreen mode; it runs at its original 320×224 (window 640×448).

## Repository layout

- `game/` — the title's config for the recompiler: `game.toml`, the function discovery list
  (`mnfl94.discovery.toml`), the Z80 sound-CPU recipe (`z80.json`) and two small title-side C shims
  (`mnfl94_spec.c` GameSpec, `mnfl94_runtime.c`).
- `patches/` — six numbered framework patches this title needs (see below).
- `tests/` — scripted controller routes (`--input-script`) used as regression tests: boot and menus,
  team select, coin toss, the studio menus (scouting report, team matchups, audibles), kickoff,
  snapped plays, a first down, a turnover on downs, field goal, punt, quarter change, a natural
  quarter end and a one-player drive.
- `assets/` — cover art, screenshots and launcher art. `boxart.tga` is also the cover `title.json`
  points at.

## Building

Only needed to modify the project or reproduce the release. You need your own dump at
`game/mnfl94.bin`.

```sh
git clone --recurse-submodules <this repo>
cd madden94-recomp

# 1. apply the six framework patches to the pinned framework submodule
for p in 0001 0002 0003 0004 0006; do
  git -C segagenesisrecomp apply "$PWD/patches/${p}-"*.patch
done
git -C segagenesisrecomp/external/m68k-recomp-core apply "$PWD/patches/0005-"*.patch

# 2. build the recompiler once
cmake -S segagenesisrecomp/recompiler -B build/recompiler -G Ninja -DCMAKE_BUILD_TYPE=Release
cmake --build build/recompiler --parallel

# 3. generate the title's native C from your own dump (inspect it)
build/recompiler/GenesisRecomp game/mnfl94.bin \
  --game game/game.toml --output-dir generated

# 4. build the runner (needs SDL2 development files; the generated C is
#    regenerated inside the build tree, nothing is copied into the source tree)
cmake -S . -B build/mnfl94 -G Ninja -DCMAKE_BUILD_TYPE=Release \
  -DGENESIS_BUILD_ROM_mnfl94="$PWD/game/mnfl94.bin" \
  -DCMAKE_PREFIX_PATH=<sdl2-prefix> -DSDL2_DIR=<sdl2-prefix>/lib64/cmake/SDL2
cmake --build build/mnfl94 --parallel

# 5. run it
build/mnfl94/bin/MNFL94Recomp game/mnfl94.bin
```

On a distro without SDL2 development packages, the framework's own `external/SDL2` submodule can be
built into a local prefix and passed with `-DCMAKE_PREFIX_PATH` / `-DSDL2_DIR` (drop the two `SDL`
flags if system SDL2 is installed).

Generated C is written to `generated/` and the build tree, both ignored by git. It is never
hand-edited — fix the analysis or the runtime and regenerate.

Headless run of one regression route (no display needed):

```sh
cd build/mnfl94/bin
GENESIS_NO_LAUNCHER=1 SDL_VIDEODRIVER=offscreen SDL_RENDER_DRIVER=software \
SDL_AUDIODRIVER=dummy ./MNFL94Recomp ../../../game/mnfl94.bin --no-launcher \
  --input-script ../../../tests/play-drive.input --benchmark 31000
```

It ends with `[NATIVE-SHARE] processor=M68000 ... native_percent=100.000000`.

## Local framework patches

The pinned `segagenesisrecomp` submodule is upstream at `78c70e3` (and its
`external/m68k-recomp-core` submodule at the commit that pin records); the title's framework changes
live as numbered patches in `patches/` and are applied before building:

- `0001-vdp-vsram-address-mask.patch` — VSRAM word index is masked to 6 bits (the VDP decodes only
  A6..A1). This cartridge writes VSRAM through a command address above `$6000`; without the mask
  those writes are dropped and the screen renders 8 rows low.
- `0002-glue-push-return-and-guest-stack-mode.patch` — `recomp_push_return` canonicalizes a
  sign-extended A7 to 24 bits before its initial-SSP clamp (a coroutine stack in the `$FFxxxx` RAM
  mirror is otherwise mistaken for a runaway stack), and `g_guest_stack_mode` is declared and
  forced off whenever an interrupt handler returns.
- `0003-game-config-stack-and-tail-sites.patch` — new `[game]` keys and their accessors:
  `guest_stack_rts`, `guest_stack_region`, `guest_stack_clear`, `guest_stack_on`,
  `pushed_return_tail`, `rts_trampoline` and `follow_rewritten_return`.
- `0004-genesis-runtime-guest-stack-mode.patch` — the `g_guest_stack_mode` runtime declaration
  used by the generated code.
- `0005-codegen-stack-and-tail-sites.patch` — the code generator side: switched-stack RTS sites,
  the flat guest-stack region, `pea`-pushed tail branches, RTS tail-call trampolines, and after a
  direct JSR/BSR the dynamic dispatch to a rewritten return address (the `$1CCD4` inline-args
  convention) guarded by the stack-slot check that keeps a normal C return from being mistaken for
  one.
- `0006-runner-gamepad-device-mask.patch` — a gamepad is only handed to a player whose
  `device` choice includes gamepad, so a keyboard-only P1 and a gamepad P2 works.

## Licence

MIT for the project files — see `LICENSE`.

`segagenesisrecomp/` is PolyForm Noncommercial 1.0.0, and `patches/` are diffs against it, so both
are noncommercial only. The game and its cover art belong to their rights holders.

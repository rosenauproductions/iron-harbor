# Iron Harbor (working title)

Naval strategy for 1-4 admirals on one screen, any mix of local players and CPU admirals. Form fleets from 13 ships,
lay hidden minefields, fight close battles at sea, and sail your carrier or troop transport into an enemy harbor.
Original game by Rosenau Productions. C++17 + SDL2, vector art drawn in code, synthesized sound. Rules and controls: `docs/DESIGN.md`.

## Status (15 Dec 2026)
- Studio intro (15 Dec): the Rosenau Productions 3D logo plays for 6.6 s at launch on the box and desktop (any key or button skips it).
  Files: `src/rosenau/` = splash3d **version 3.1** (logo at 70% size, fullscreen fix; the window is created at the desktop size) from the Game Dev project (`rosenau-intro/splash3d/`); re-copy both files when that
  version changes. It runs on its own GL 3.3 context before the game's renderer and audio open. Not in the web build; skipped
  for test/screenshot runs (`IH_STATE`, `IH_SHOT`) and with `ROSENAU_SPLASH=0`.
- Playable start to finish: lobby (4 seats: admiral / CPU easy-normal-hard / open; free for all or 2v2; classic or random sea),
  strategy map, harbor menu, fleets, mines, sweeping, docking (3 repairs), contacts, battles, captures, results.
- Maps: generator with mirrored islands (2 admirals west/east, 3-4 in the corners), checked so every harbor can reach every other. Ragged, organic coastlines; each harbor sits in a bay on its home coast; the big middle island is its own shape (not mirrored).
- Battles: the real islands of that patch of sea. All ships start stopped; every admiral (CPU too) controls one ship at a time,
  the others sit still; B / Wii 1 picks the next ship. Hold to aim. (4 Nov)
- Salvos (4 Nov): one shot per gun mount from its own turret, one reticle each (battleship 3, destroyer 2, sub/PT 2 tubes);
  RT/LT (Wii +/-, keys T/F) open or tighten the group. Carrier = air strike: 2 planes roll off the deck, bomb, fly back and
  land; crosshair on a ship locks it (a fast, nimble ship can still dodge). Enemy planes that cross paths dogfight (35% each to go down). Logo/key art from Chris as the Batocera marquee + fanart.
  Battle HUD ("E"): telegraph dial with knots, armor plates, ship silhouette with its gun/tube/plane icons, accuracy and
  turn ladders, spread dots. Button prompts at the bottom are big pad-style chips (A green, B red, X blue, Y yellow). Up to two battles at once (four admirals). The map pauses when no free human is left, else runs at half speed beside the battle.
- Controllers: Xbox 360 pads (SDL; pads without a mapping get the xpad layout), Switch-style pads (button names by position),
  Wii remotes held sideways (direct 1+2 connect or Batocera-paired), keyboard + mouse. Wii remotes: LEDs show the seat
  (all four = connected, no seat yet), rumble on hits/sinkings.
- Tested in the cloud only: many CPU-vs-CPU matches (2/3/4 admirals, teams, random seas) to the end; simulated Wii remotes
  joining the lobby; browser build in headless Chromium. First box run 3 Nov with two Xbox 360 pads (4K, two battles, clean exit); Wii remotes not yet tried on the box.

## Build
- Native test: `./build.sh native` -> `build/ih_test` (needs `libsdl2-dev`).
- Batocera: `./build.sh` -> `build/ironharbor.x86_64` (zig c++, glibc 2.28 target, links the box's libSDL2).
- Web: `EM_CONFIG=<copy of /usr/share/emscripten/.emscripten with FROZEN_CACHE=False, NODE_JS set> EMCC_LOCAL_PORTS="sdl2=<SDL release-2.0.20 checkout>" ./web/build.sh`
  -> `web/dist` (wasm). The claude.ai artifact uses a pure-JS single file (`-sWASM=0 -sSINGLE_FILE=1`) because of its content policy.

## Box layout
`roms/ports/IronHarbor.sh` (+ `.keys`: HOTKEY+START quits), `roms/ports/ironharbor/ironharbor.x86_64`,
images in `roms/ports/images/`, entry from `batocera/gamelist-entry.xml`. Log: `/userdata/system/logs/ironharbor.log`.

## Test switches (env)
`IH_STATE=game IH_PLAYERS=n` (all CPU) · `IH_HUMAN=1` (P1 = keyboard) · `IH_TEAMS=1` · `IH_MAPRANDOM=1` · `IH_BATTLE=1` (instant battle)
· `IH_MENU=1` (harbor menu open) · `IH_FAST=n` (steps per frame) · `IH_UNTILOVER=1` · `IH_MAXTIME=s` · `IH_SHOT=frame IH_SHOT_PATH=x.bmp`
· `IH_WINDOW=WxH` · `IH_MUTE=1` · `IH_NOWII=1` · `IH_WIIFAKE=n` (simulated remotes that press 2 in the lobby) · `IH_LOBBY=1` · `IH_CONTACT=1` (P1 and P2 fleets meet: alarm) · `IH_BTEST=1` (with IH_HUMAN IH_BATTLE: scripted fire, ship switch, steer, fire; `=2`: locked carrier strike + wide battleship salvo; `=3`: both carriers launch at once, dogfight) · `IH_SEED=n` · `IH_SEED_RNG=n`.
Headless: `xvfb-run -a -s "-screen 0 1920x1080x24" env IH_MUTE=1 SDL_AUDIODRIVER=dummy IH_NOWII=1 ... build/ih_test`.

## Next
- First box run with Xbox pads and Wii remotes (unpair remotes in Batocera for the direct path), read `ironharbor.log`.
- Balance: CPU NORMAL can rush a carrier into your harbor in ~1.5 min of map time on NORMAL speed.
- Ideas: phones as private screens for hidden info (fleet forming, mine laying), online play, Wii speaker cues, Switch Pro gyro aim.

## Recorded audio (optional)
Put WAVs in `assets/` next to the binary (Batocera: `roms/ports/ironharbor/assets/`). Each one replaces or adds to a synth sound;
anything missing keeps the synth version, and `assets/manifest.json` entries marked `do_not_use`, `needs_fix` or `waiting_on_rig` are skipped.
Music: `music_title.wav`, `music_map.wav`, `music_battle.wav` (loops; the last 1.5 s is crossfaded into the start), crossfading by screen.
Sounds: `gun_big` (battleship), `gun_small` (other guns), `hit_hull`, `splash`, `mine`, `sonar`, `torpedo`, `plane` (carrier strike),
`horn` (fleet launch), `sink`, `sting_win`, `sting_lose` (`.wav`). Any rate/bit depth SDL reads; converted to 44.1 kHz float on load.
All of them are Chris's own, made in his Character Forge studio.

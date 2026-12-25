# Credits and license notices

This project builds on years of PS3 controller development. Thank you to the developers who shared their work and the players who documented what happened on real consoles.

## Project history

- **[OsirisX](https://www.psx-place.com/resources/ps3xpad.22/)** created PS3xPAD and its controller drivers and remapping system.
- **[aldostools](https://github.com/aldostools/PS3xPAD)** preserved PS3xPAD releases and source. [webMAN MOD](https://github.com/aldostools/webMAN-MOD) provided the reference for resolving functions and displaying notifications.
- **[mrkoelie](https://www.psx-place.com/threads/ps3xpad-beta-release.50533/)** expanded controller support in the community PS3xPAD builds.
- **[whytheperson](https://github.com/whytheperson/GameSir-PS3)** shared the earlier Nova Lite patch and the repository this fork started from. It already identified the active receiver as `3537:1040`.
- **[GabaRSk and the XPAD Revolution contributors](https://github.com/GabaRSk/XPAD-Revolution)** provided the foundation for the included plugins, including USB handling, stick correction, remapping and the in-game loader.
- **Wajktor13** adapted and tested this setup for the GameSir Nova Lite T4N. The changes cover receiver startup, waiting for valid input before assigning a controller, the left-stick toggle, independent local players and separate shortcuts for full compatibility and vibration only.

## Drivers, references and testing

- **Colin Munro** provided the Xbox 360 report structures used in [ControlStruct.h](src/ps3/ControlStruct.h).
- The **[Linux xpad contributors](https://github.com/torvalds/linux/blob/master/drivers/input/joystick/xpad.c)** provided a reference for USB identifiers, XInput startup and the wired Xbox Series GIP protocol. **[SDL_GameControllerDB contributors](https://github.com/mdqinc/SDL_GameControllerDB)** documented Nova Lite button positions.
- **DS45Pad** informed XPAD Revolution’s analog response curve. **Mamba**, **ArtemisPS3** and **RPCS3** provided references for game module loading and communication between plugins.
- The [Cobra 8.5 module loader](https://github.com/xXEvilnatXx/Cobra-PS3/blob/main/8.5/4.93/CEX/SRC/lv2/src/modules_c.c#L44-L71) and [sirenuf’s notes on Cobra startup threads](https://github.com/sirenuf/ps3dk-mapi-vshinjection/blob/master/Source/Core/Cobra/Cobra.hpp) informed the rumble-only companion’s startup sequence.
- Thanks to the **[PSX-Place community](https://www.psx-place.com/threads/info-ps3xpad-a-ps3-controller-plugin-sprx-by-osirisx.2900/)** and XPAD testers for their compatibility reports and troubleshooting.

## Source and notices

| Installed file | Source and role |
| --- | --- |
| `xpad_vsh_autodiscovery.sprx` | [R15 boot plugin](src/ps3/main.c), [wired Xbox Series support](src/ps3/xbox_series.h) and [shortcut handling](src/ps3/companion.h). Handles USB input, calibration, motor output and manual companion loading. |
| `xpad_game.sprx` | [Full R11 companion](src/game). Preserves R8’s two-player handling, forwards vibration and routes Controller 3 to Player 1 in solo Mortal Kombat NPUB30668. |
| `xpad_rumble.sprx` | [Rumble-only companion](src/rumble/xpad_game.c). Starts a worker to forward vibration on the original controller port. |

The two companions are separate modules. Both use the [shared event format](src/ps3/xpad_rumble.h) and the [small C runtime](src/ps3/libc.c). Only the full companion uses [the legacy controller API import](src/game/pad_legacy.s). The rumble-only companion requires the dedicated startup thread provided by the manual Cobra loader.

[ControlStruct.h](src/ps3/ControlStruct.h) is part of Xbox360Controller, copyright © 2006–2013 Colin Munro. Its notice specifies the GNU General Public License, version 2 or later. The [GPL version 2 text](LICENSES/GPL-2.0.txt) is included.

[XPAD Revolution’s licensing notes](https://github.com/GabaRSk/XPAD-Revolution#credits-and-licensing) describe the absence of a clear project-wide license in the upstream archives. This fork makes no blanket license claim over that work. See the upstream [credits](https://github.com/GabaRSk/XPAD-Revolution/blob/main/CREDITS.md) and [third-party notices](https://github.com/GabaRSk/XPAD-Revolution/blob/main/THIRD_PARTY_NOTICES.txt). The separate Windows viewer, its installer and its virtual controller drivers are outside this PS3 package.

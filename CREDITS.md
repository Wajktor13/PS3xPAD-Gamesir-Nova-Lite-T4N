# Credits and license notices

The Nova Lite work builds on years of PS3 controller development. Thank you to the developers who shared their work and the players who documented what happened on real consoles.

## Project history

- **[OsirisX](https://www.psx-place.com/resources/ps3xpad.22/)** created PS3xPAD and its controller drivers and remapping system.
- **[aldostools](https://github.com/aldostools/PS3xPAD)** preserved PS3xPAD releases and source. [webMAN MOD](https://github.com/aldostools/webMAN-MOD) provided the reference for resolving functions and displaying notifications.
- **[mrkoelie](https://www.psx-place.com/threads/ps3xpad-beta-release.50533/)** expanded controller support in the community PS3xPAD builds.
- **[whytheperson](https://github.com/whytheperson/GameSir-PS3)** shared the earlier Nova Lite patch and the repository this fork started from. It already identified the active receiver as `3537:1040`.
- **[GabaRSk and the XPAD Revolution contributors](https://github.com/GabaRSk/XPAD-Revolution)** provided the foundation for the included plugins, including USB handling, stick correction, remapping and the in-game loader.
- **Wajktor13** adapted and tested this setup for the GameSir Nova Lite T4N. The changes cover receiver startup, waiting for valid input before assigning a controller, the left-stick toggle, independent local players and vibration.

## Drivers, references and testing

- **Colin Munro** provided the Xbox 360 report structures used in [ControlStruct.h](src/ps3/ControlStruct.h).
- The **[Linux xpad contributors](https://github.com/torvalds/linux/blob/master/drivers/input/joystick/xpad.c)** provided a reference for USB identifiers and XInput startup. **[SDL_GameControllerDB contributors](https://github.com/mdqinc/SDL_GameControllerDB)** documented Nova Lite button positions.
- **DS45Pad** informed XPAD Revolution’s analog response curve. **Mamba**, **ArtemisPS3** and **RPCS3** provided references for game module loading and communication between plugins.
- Thanks to the **[PSX-Place community](https://www.psx-place.com/threads/info-ps3xpad-a-ps3-controller-plugin-sprx-by-osirisx.2900/)** and XPAD testers for their compatibility reports and troubleshooting.

## Source and notices

The [boot plugin source](src/ps3) corresponds to Nova R10. The [game plugin source](src/game) corresponds to R11. It preserves R8’s two-player handling and the corrected vibration event port, and adds a solo Controller 3 to Player 1 route for Mortal Kombat NPUB30668.

[ControlStruct.h](src/ps3/ControlStruct.h) is part of Xbox360Controller, copyright © 2006–2013 Colin Munro. Its notice specifies the GNU General Public License, version 2 or later. The [GPL version 2 text](LICENSES/GPL-2.0.txt) is included.

[XPAD Revolution’s licensing notes](https://github.com/GabaRSk/XPAD-Revolution#credits-and-licensing) describe the absence of a clear project-wide license in the upstream archives. This fork makes no blanket license claim over that work. See the upstream [credits](https://github.com/GabaRSk/XPAD-Revolution/blob/main/CREDITS.md) and [third-party notices](https://github.com/GabaRSk/XPAD-Revolution/blob/main/THIRD_PARTY_NOTICES.txt). The separate Windows viewer, its installer and its virtual controller drivers are outside this PS3 package.

# GameSir Nova Lite (T4N) and wired Xbox Series controllers on PS3

**R15** adds wired Xbox Series X|S support alongside the GameSir Nova Lite and its original 2.4 GHz receiver. The boot plugin handles USB input, stick calibration and button mapping. Two optional game companions provide vibration and game-specific compatibility fixes.

[Install](#install) · [Upgrade to R15](#upgrade-to-r15) · [Controls](#controls) · [Tested games](#tested-games) · [Troubleshooting](#troubleshooting) · [Credits](CREDITS.md)

## Before you start

- **PS3** — The tested setup ran Evilnat 4.93 CEX custom firmware with Cobra 8.5. The companion loader needs Cobra and access to PS3MAPI through syscall 8. Stay signed out of PSN when using these plugins. Stock firmware cannot load these plugins. PS3HEN and other firmware versions are unverified for this fork.
- **GameSir Nova Lite** — Testing used firmware 7000 and the original receiver in **XInput** mode. Direct Bluetooth and wired GameSir connections are untested.
- **Xbox Series X|S** — Use a USB data cable. The tested Microsoft controller has USB ID `045E:0B12`. Its ID is built in, so leave `xpad_devices.txt` alone. This release adds no Xbox wireless support. Other controller models are unverified.
- **File access** — Use a PS3 file manager or an FTP client. Keep a working PS3 controller handy during setup.

## Install

1. On GitHub, choose **Code → Download ZIP** and extract it. Open [plugins/ps3xpad](plugins/ps3xpad). These six files are all you need on the console.
2. Close any running game. Back up `/dev_hdd0/boot_plugins.txt` and your existing XPAD files, including any custom settings.
3. Copy the **ps3xpad** folder into `/dev_hdd0/plugins/`. Create the parent folder if needed. Check that the files sit directly inside `ps3xpad`.

   ```text
   /dev_hdd0/plugins/ps3xpad/
   ├── xpad_vsh_autodiscovery.sprx
   ├── xpad_game.sprx
   ├── xpad_rumble.sprx
   ├── xpad_devices.txt
   ├── xpad_remap.txt
   └── xpad_analog.txt
   ```

4. Edit `/dev_hdd0/boot_plugins.txt` as plain text, creating it if needed. Keep webMAN and other unrelated entries. Replace any previous XPAD lines, including the old `/dev_hdd0/plugins/xpad.sprx` path, with this **single line**.

   ```text
   /dev_hdd0/plugins/ps3xpad/xpad_vsh_autodiscovery.sprx
   ```

   **Keep both game companions out of the boot list.** Load them only from inside a game.
5. Reboot the PS3. Allow about 10 seconds for XPAD to start. Look for `XPAD Nova R15 loaded` or check [the log](#troubleshooting).
6. Connect the controller and check the D-pad and left stick on the XMB. For the Nova Lite, plug in the receiver and turn on the pad in XInput mode (normally green). For Xbox, connect the USB cable. To reproduce the tested two-pad setup, let the Nova Lite take **Controller 1** before connecting Xbox as **Controller 2**.

## Upgrade to R15

1. Quit to the XMB and back up your current XPAD folder and `boot_plugins.txt`.
2. **From R12**, replace only [xpad_vsh_autodiscovery.sprx](plugins/ps3xpad/xpad_vsh_autodiscovery.sprx). Both companions are byte-identical to R12. **From older versions**, copy all three SPRX files from [plugins/ps3xpad](plugins/ps3xpad). Keep your custom settings.
3. Check that the only XPAD boot entry is the one shown above. **Reboot once** to load R15.

To verify a fresh download, run `sha256sum -c SHA256SUMS` from the extracted folder before editing the configuration. If using FTP, transfer in binary mode and compare the files downloaded back from the PS3 with the originals.

## Controls

Start with the boot plugin alone. If a game needs a companion, wait for the title screen or main menu and hold one shortcut for about a second. **Choose one companion per game launch.** Either pad can trigger it. The choice applies to the whole game, and vibration follows the player slot. Quit to the XMB and relaunch the game to change companions.

| Hold on the controller | PS3 buttons | What happens |
| --- | --- | --- |
| **View + L3 + RB** | Select + L3 + R1 | **Rumble only** · Loads `xpad_rumble.sprx`. Forwards vibration without changing inputs, controller identity or player assignments. |
| **View + L3 + R3** | Select + L3 + R3 | **Full R11** · Loads `xpad_game.sprx` for vibration, controller identification and player routing. Use for Mortal Kombat and Warhawk. |
| **View + LB + RB** | Select + L1 + R1 | **Nova Lite only.** Toggles the left stick between analog and D-pad directions, even without a companion. Switch back to analog for steering. |
| **View + Menu** | Select + Start | **Nova Lite only.** Cycles the controller’s USB modes. Use only to recover XInput. Changing modes can interrupt play. |

**L3** means pressing the left stick inward. **R3** is the right stick click. **RB** is the right shoulder button above the trigger. **View** is Select and **Menu** is Start.

> [!WARNING]
> **Diablo III players should use View + L3 + RB.** The full R11 shortcut (**View + L3 + R3**) froze the tested game both at the menu and during gameplay.

| Nova Lite or wired Xbox Series | PS3 |
| --- | --- |
| A · B · X · Y | Cross · Circle · Square · Triangle |
| LB · RB | L1 · R1 |
| LT · RT | L2 · R2 with analog pressure |
| Home / Guide | PS, when the controller sends a Guide report |

The Xbox Share button and headset audio are unsupported. Motion controls are unavailable. Face buttons send either zero or full pressure. Games that rely on gradual face-button pressure may play differently.

## Game setups

Set controller numbers **before launching the game**. On the XMB, open **Settings → Accessory Settings → Reassign Controllers**. The Mortal Kombat and Warhawk multiplayer tests used a PS3-compatible Speedlink with its own receiver as the other pad.

### Mortal Kombat (2011)

Use **full R11** for the slot workarounds below. The digital edition **NPUB30668, version 01.07** passed Sub-Zero’s Winter Blade combo test in solo practice and local 1v1 with the R10 boot plugin and this same R11 companion. Vibration was also confirmed.

**Solo play**

1. Disconnect every other controller and assign the Nova Lite to **Controller 3** at the XMB. Leave slots 1 and 2 empty.
2. Launch the game and hold **View + L3 + R3** for about one second at the title screen. Wait for the game plugin active message.
3. Play as Player 1. Use the D-pad for movement if needed, or toggle the left stick to D-pad mode with **View + LB + RB**.

R11 routes Controller 3 to Player 1 in NPUB30668. Other editions of the game have yet to be verified with the solo fix.

**Local 1v1**

> [!IMPORTANT]
> Use a native PS3-compatible controller for Player 1. R11 requires a native pad on **1**, an empty **2** and a virtual pad on **3**. GameSir and Xbox both appear as virtual pads. With GameSir on **1** and Xbox on **3**, Xbox could not join. An unused wireless receiver can still occupy a slot, so unplug it before launch.

1. Connect two pads. Assign the Speedlink to **Controller 1** and the Nova Lite to **Controller 3**. Leave Controller 2 empty.
2. At the title screen, hold **View + L3 + R3**. The game plugin presents Controller 3 as Player 2.
3. Press **Menu** on the Nova Lite to join. For left-stick movement, hold **View + LB + RB** until you see `Nova: left stick = D-pad`.

Earlier tests using the Nova Lite directly on Controller 1 (solo) or Controller 2 (multiplayer) failed the combo test even though individual button presses reached the game. The cause of the slot-dependent behavior remains unresolved. The multiplayer workaround responds to the controller layout, so it can also activate in other games. Return to normal controller assignments when you finish.

### Tested games

**Wired Xbox Series** — With GameSir on **1** and Xbox on **2**, R15 passed XMB checks for single D-pad taps, held directions and A/B menu navigation. Gameplay worked in earlier Xbox testing, but the game titles were not recorded. Xbox vibration commands appeared in the logs. Physical vibration remains unconfirmed. See the [Mortal Kombat limitation](#mortal-kombat-2011) before trying local 1v1.

**GameSir Nova Lite** — The table below covers the original receiver in XInput mode. **Analog** is the default left-stick behavior. **D-pad** means the left stick was mapped to digital directions with **View + LB + RB**. A dash means the setting was not recorded.

| Game | Left stick | Companion | Setup and result |
| --- | --- | --- | --- |
| **Diablo III: Reaper of Souls – Ultimate Evil Edition** · BLES02035 | — | **Rumble only** | Nova Lite **1**. Load at the main menu with **View + L3 + RB**. Combat and vibration worked without a freeze using the included rumble-only companion. Full R11 froze the game. |
| **Mortal Kombat (2011)** · Solo | Analog or D-pad | **Full R11** | Nova Lite **3**, other controllers disconnected. Combos, movement and vibration worked on NPUB30668 01.07. |
| **Mortal Kombat (2011)** · Local 1v1 | D-pad | **Full R11** | Speedlink **1**, Nova Lite **3**, slot 2 empty. Both players performed combos. |
| **Warhawk** | **D-pad** | **Full** | Clear the controller warning with the Speedlink if needed. Split-screen worked on R7/R8 with Speedlink **1** and Nova Lite **2**. Start a local match and press **Menu** on the Nova Lite to join. |
| **Castle Crashers** | Analog | None | Controls worked. |
| **Hotline Miami** | Analog | None | Controls worked. |
| **LittleBigPlanet Karting** | Analog | None | Controls worked. |
| **PlayStation All-Stars Battle Royale** | Analog | None for controls | Controls worked. With Nova Lite **1** and DualShock **2**, only the DualShock vibrated, possibly for both players. Rumble-only routing remains unverified. |
| **Need for Speed: Hot Pursuit** · Solo | Analog | None for controls | Solo controls worked with R4. Vibration worked with the original R10 game companion. |
| **Sonic & All-Stars Racing Transformed** | — | Full (R8) | Worked with the earlier companion loaded. Controller numbers were not recorded. |

These results apply to the listed configurations and include tests on earlier releases. Both companion shortcuts were checked on the console with R12.

**Other reported freezes** — Devil May Cry HD Collection froze when starting DMC1 after the full companion was loaded in the collection menu. Leave the companion unloaded there. Portal 2 also froze during startup, before a companion was loaded. The cause of those freezes is unconfirmed.

## Troubleshooting

Both logs are in `/dev_hdd0/plugins/ps3xpad/`. Start with `xpad.log` for the current boot. Check `xpad_game.log` after loading a companion. Its contents can be left over from the previous game if the new load failed.

<details>
<summary><strong>Wired Xbox Series is missing or skips menu inputs</strong></summary>

- Confirm `XPAD Nova R15 loaded` and USB ID `045E:0B12` in `xpad.log`. A successful connection logs `Xbox Series valid input, virtual pad registered` followed by `Xbox Series first cellPadLddDataInsert (code 0x00000000)`.
- If USB setup completes but input never starts, disconnect only the Xbox cable for about ten seconds, then reconnect it at the XMB. This helped in repeated tests. Use a cable that carries data.
- R15 fixed missed menu presses in the XMB test. After an 8 ms gap, XPAD resends the latest Xbox state until fresh input arrives. Refresh stops on transfer errors, disconnection or 250 ms without an update. GameSir keeps its previous timing.
- The PS3 has limited USB driver slots. On the test console the new Xbox entry displaced the low-priority Mad Catz ID `0738:4716`. All Nova Lite IDs still registered.

</details>

<details>
<summary><strong>Nova Lite shows an unknown USB device or no input on the XMB</strong></summary>

1. Check for `XPAD Nova R15 loaded` and `USB init OK`. If the log is missing or stale, check the boot path, Cobra status and duplicate XPAD entries, then reboot.
2. Look at the latest **attach** or **input report** lines. Startup lines beginning with `registered` only list the devices XPAD can recognize.

   | USB ID | Meaning |
   | --- | --- |
   | `3537:2106` | Receiver idle. Turn on the controller and wait for it to pair. |
   | `3537:1040` | Active XInput connection. This is the expected ID. |
   | `3537:1041` | HID mode. Hold **View + Menu** to cycle back to XInput. |

3. If pairing fails, hold **Home + Screenshot** for about two seconds until the light flashes rapidly and hold the receiver’s pairing button. See [GameSir’s Nova Lite FAQ](https://gamesir.com/pages/faq-questions-about-nova-lite).
4. If the light is green but input still fails, check the receiver on a PC. On Linux, run `lsusb -d 3537:`. Trust the active ID over the LED. Once it shows `3537:1040`, reconnect at the XMB.

If detection takes 20–90 seconds, check for `set_configuration completed` with code `0x00000050` followed by `USB detach`. This indicates a failed USB setup attempt. It occurred on both R10 and R12, even with the XInput ID. Try another free USB port and check the controller mode. If XInput is already working, leave **View + Menu** alone. Neither companion is needed at startup.

A working connection logs `Nova valid input, virtual pad registered` followed by `Nova first cellPadLddDataInsert (code 0x00000000)`. A warning about skipped low-priority USB IDs can appear even when the Nova Lite works.

</details>

<details>
<summary><strong>Companion fails to load, vibration is missing or Player 2 cannot join</strong></summary>

- Check the in-game vibration setting. For vibration alone, try **View + L3 + RB**. The game must send motor commands to the intended controller’s slot. For player routing, follow the [game setups](#game-setups) and use the full companion.
- **Rumble only** — `XPAD: rumble-only module loaded` confirms the loader returned. Look for `worker: ready, exiting` in the game log after the hook is installed. The initialization thread exits while the hook stays active. The log still says `R10 queue connected` because R15 uses the same vibration queue. Look for `Nova motor command` or `Xbox Series motors` in the boot log.
- **Full R11** — Look for `XPAD Rev: game module active`, then `result: all hooks installed` and `rumble IPC: connected to VSH queue` in the game log. Mortal Kombat should also log `MK solo: PS3 Controller 3 to Player 1` or `Two players: controllers 1 and 3`.
- **No running game process found** — If the boot log shows `get_all_pids failed` with `0x80010003`, check whether syscall 8 was disabled. In the tested setup, a normal reboot restored access. Stay signed out of PSN and check Cobra before relaunching the game.
- **Game freezes after activation** — Check for `LOAD_PROC_MODULE returned OK` in the boot log. A `LOAD_PROC_MODULE stuck >15s` warning means the loader was still waiting, even if a notification appeared. Avoid repeating that shortcut in the affected title.

</details>

<details>
<summary><strong>Steering feels digital or the sticks drift</strong></summary>

On the Nova Lite, hold **View + LB + RB** until you see `Nova: analog sticks`. The boot plugin applies the same stick calibration to both controllers on the XMB and in games, with either companion or neither. The defaults in [xpad_analog.txt](plugins/ps3xpad/xpad_analog.txt) use 80% saturation and a 4% radial deadzone. One tested pad worked well at 85% saturation and a 1% deadzone. If your sticks drift, raise the deadzone a little at a time. Reboot after editing. Only change axis centers if you measured your own controller.

</details>

**Network and logs** — The boot plugin listens on UDP port 39001 for a compatible viewer and can stream controller input to a responding device. Use a trusted network. Logs can contain raw inputs and game process details. Review them before sharing excerpts.

## Remove or roll back

Close the game. Remove the XPAD line from `/dev_hdd0/boot_plugins.txt`, preserve other plugins and reboot. You can then remove the six XPAD files. To return to an older setup, restore its backed-up files and matching boot entry together, then reboot.

## Controller tests

Run `sh tests/run.sh` from the repository root with Python 3 and a C99 compiler. The tests cover the Nova Lite and Xbox report decoders, USB startup, Xbox input refresh, releases, disconnect handling and motor commands. They run locally with simulated PS3 calls and require no console or SDK. Game compatibility still needs hardware testing.

## Credits

Thanks to **OsirisX** for [PS3xPAD](https://www.psx-place.com/resources/ps3xpad.22/), **GabaRSk and contributors** for [XPAD Revolution](https://github.com/GabaRSk/XPAD-Revolution), and **whytheperson** for the [earlier Nova Lite fork](https://github.com/whytheperson/GameSir-PS3). Their work made this T4N adaptation possible.

See [credits and license notices](CREDITS.md) for the other developers, projects and testers behind this release. This is an independent community project, unaffiliated with Sony, GameSir or Microsoft.

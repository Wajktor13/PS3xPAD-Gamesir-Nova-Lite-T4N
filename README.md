# GameSir Nova Lite (T4N) on PS3

Use the Nova Lite on the PS3 home screen (XMB) and in games with its **original 2.4 GHz USB receiver**. No separate controller adapter is needed. The included game plugin adds vibration and fixes input in some local multiplayer games.

> [!IMPORTANT]
> **These changes were made exclusively for the GameSir Nova Lite (T4N).** Other gamepads, including other GameSir models, are not guaranteed to work.

[Install](#install) · [Controls](#controls) · [Game setups](#game-setups) · [Troubleshooting](#troubleshooting) · [Credits](CREDITS.md)

## Before you start

- **PS3** — The tested setup ran Evilnat 4.93 CEX custom firmware with Cobra 8.5. Keep Cobra and CFW syscalls enabled for the game loader. Stock firmware cannot load these plugins. PS3HEN and other firmware versions are unverified for this fork.
- **Controller** — Testing used Nova Lite firmware 7000 and the original receiver in **XInput** mode. Direct Bluetooth and wired USB connections were not tested.
- **File access** — Use a PS3 file manager or an FTP client. Keep a working PS3 controller handy during setup.

## Install

1. On GitHub, choose **Code → Download ZIP** and extract it. Open [plugins/ps3xpad](plugins/ps3xpad). These five files are all you need on the console.
2. Close any running game. Back up `/dev_hdd0/boot_plugins.txt` and your existing XPAD files, including any custom settings.
3. Copy the **ps3xpad** folder into `/dev_hdd0/plugins/`. Create the parent folder if needed. Check that the files sit directly inside `ps3xpad`.

   ```text
   /dev_hdd0/plugins/ps3xpad/
   ├── xpad_vsh_autodiscovery.sprx
   ├── xpad_game.sprx
   ├── xpad_devices.txt
   ├── xpad_remap.txt
   └── xpad_analog.txt
   ```

4. Edit `/dev_hdd0/boot_plugins.txt` as plain text, creating it if needed. Keep webMAN and other unrelated entries. Replace any previous XPAD lines, including the old `/dev_hdd0/plugins/xpad.sprx` path, with this **single line**.

   ```text
   /dev_hdd0/plugins/ps3xpad/xpad_vsh_autodiscovery.sprx
   ```

   **Never add `xpad_game.sprx` to the boot list.** It runs inside a game.
5. Reboot the PS3. Allow about 10 seconds for XPAD to start. Look for `XPAD Nova R10 rumble test Loaded!` or check [the log](#troubleshooting).
6. Plug in the receiver and turn on the Nova Lite. With XInput active, the light is normally green. Try the D-pad and left stick on the XMB before starting a game.

**Updating this fork?** Back up your settings, replace both SPRX files together at the XMB and reboot. Keep your three text files if you customized them. To check a fresh download, run `sha256sum -c SHA256SUMS` from the extracted folder before editing anything.

## Controls

| Hold on the Nova Lite | What happens |
| --- | --- |
| **View + L3 + R3** for about 1 second | Loads the game plugin for vibration and the multiplayer fixes. Wait for the title screen or main menu. Repeat once after each game launch. |
| **View + LB + RB** for 1 second | Toggles the left stick between analog movement and D-pad directions. Switch back to analog for steering. |
| **View + Menu** | Cycles the controller’s USB modes. Use this only to recover XInput. Changing modes can interrupt play. |

**View** is Select and **Menu** is Start. Press both sticks inward for **L3 + R3**. **LB + RB** are the top shoulder buttons. When the game plugin starts, look for `XPAD Rev: game module active`.

| Nova Lite | PS3 |
| --- | --- |
| A · B · X · Y | Cross · Circle · Square · Triangle |
| LB · RB | L1 · R1 |
| LT · RT | L2 · R2 with analog pressure |
| Home / Guide | PS, when the receiver sends the Guide button |

Motion controls are unavailable. Face buttons send either zero or full pressure. Games that rely on gradual face-button pressure may play differently.

## Game setups

Set controller numbers **before launching the game**. On the XMB, use the Nova Lite to open **Settings → Accessory Settings → Reassign Controllers**. The second pad in the multiplayer tests was a PS3-compatible Speedlink with its own receiver.

### Mortal Kombat (2011) · Local 1v1

**Confirmed with the included R10 boot plugin and corrected R8 game plugin.** Both players could move independently and perform Sub-Zero’s Winter Blade. The Nova Lite vibrated.

1. Connect only two pads. Assign the Speedlink to **Controller 1** and the Nova Lite to **Controller 3**. **Leave Controller 2 empty.**
2. At the title screen, hold **View + L3 + R3**. The game plugin presents Controller 3 as Player 2. Assigning the Nova Lite directly to Controller 2 caused missed combos in testing.
3. Press **Menu** on the Nova Lite to join. For left-stick movement, hold **View + LB + RB** until you see `Nova: left stick = D-pad`.

The two-player workaround responds to the controller layout, so it can also activate in other games. Restore normal assignments when you finish.

### Other games tested on earlier versions

These results have yet to be verified with the exact plugin pair in this download.

| Game | Setup and result |
| --- | --- |
| **Warhawk** · Split-screen | Use analog mode, Speedlink **1** and Nova Lite **2**. Keep both connected. Clear any controller warning with the Speedlink. Load the game plugin at the main menu, start a local match with the Speedlink and press **Menu** on the Nova Lite to join. Independent play worked with R7 and the game also worked with R8. |
| **Need for Speed: Hot Pursuit** · Solo | Use analog mode and assign the Nova Lite to the active player. Solo controls worked with R4. Loading the game plugin enabled vibration in the initial R10 test. |
| **Sonic & All-Stars Racing Transformed** | Worked with the R8 game plugin loaded. Controller numbers and stick mode were not recorded. |

## Troubleshooting

Both logs are in `/dev_hdd0/plugins/ps3xpad/`. Start with `xpad.log` for the current boot. Check `xpad_game.log` after loading the game plugin.

<details>
<summary><strong>Unknown USB device or no input on the XMB</strong></summary>

1. Check for `XPAD Nova R10 rumble test Loaded!` and `USB init OK`. If the log is missing or stale, check the boot path, Cobra status and duplicate XPAD entries, then reboot.
2. Look at the latest **attach** or **input report** lines. Startup lines beginning with `registered` only list the devices XPAD can recognize.

   | USB ID | Meaning |
   | --- | --- |
   | `3537:2106` | Receiver idle. Turn on the controller and wait for it to pair. |
   | `3537:1040` | Active XInput connection. This is the expected ID. |
   | `3537:1041` | HID mode. Hold **View + Menu** to cycle back to XInput. |

3. If pairing fails, hold **Home + Screenshot** for about two seconds until the light flashes rapidly and hold the receiver’s pairing button. See [GameSir’s Nova Lite FAQ](https://gamesir.com/pages/faq-questions-about-nova-lite).
4. If the light is green but input still fails, check the receiver on a PC. On Linux, run `lsusb -d 3537:`. Trust the active ID over the LED. Once it shows `3537:1040`, reconnect at the XMB.

A working connection logs `Nova valid input, virtual pad registered` followed by `Nova first cellPadLddDataInsert (code 0x00000000)`. A warning about skipped low-priority USB IDs can appear even when the Nova Lite works.

</details>

<details>
<summary><strong>Controls work but vibration or Player 2 does not</strong></summary>

- Check the in-game vibration setting. Load the game plugin at the menu with **View + L3 + R3**. It does not start automatically.
- Look for `result: all hooks installed` and `rumble IPC: connected to VSH queue` in the game log. For Mortal Kombat, also check for `Two players: controllers 1 and 3`.
- If the log is missing or shows a load failure, check both filenames, CFW syscalls and Cobra. Quit and relaunch the game before retrying. Mixing older plugin versions can break vibration or combos.

</details>

<details>
<summary><strong>Steering feels digital or the sticks drift</strong></summary>

Hold **View + LB + RB** until you see `Nova: analog sticks`. The defaults in [xpad_analog.txt](plugins/ps3xpad/xpad_analog.txt) use 80% saturation and a 4% radial deadzone. For drift, raise the deadzone a little at a time. Reboot after editing. Only change axis centers if you measured your own controller.

</details>

**Network and logs** — The boot plugin listens on UDP port 39001 for a compatible viewer and can stream controller input to a responding device. Use a trusted network. Logs can contain raw inputs and game process details. Review them before sharing excerpts.

## Remove or roll back

Close the game. Remove the XPAD line from `/dev_hdd0/boot_plugins.txt`, preserve other plugins and reboot. You can then remove the five XPAD files. To return to an older setup, restore its backed-up files and matching boot entry together, then reboot.

## Credits

Thanks to **OsirisX** for [PS3xPAD](https://www.psx-place.com/resources/ps3xpad.22/), **GabaRSk and contributors** for [XPAD Revolution](https://github.com/GabaRSk/XPAD-Revolution), and **whytheperson** for the [earlier Nova Lite fork](https://github.com/whytheperson/GameSir-PS3). Their work made this T4N adaptation possible.

See [credits and license notices](CREDITS.md) for the other developers, projects and testers behind this release. This is an independent community project, unaffiliated with Sony or GameSir.

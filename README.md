# GameSir Nova Lite (T4N) on PS3

Use the Nova Lite on the PS3 home screen (XMB) and in games with its **original 2.4 GHz USB receiver**. The R12 boot plugin handles input, stick calibration and button mapping. In a game you can add vibration alone or load the full R11 companion for vibration and controller compatibility fixes.

> [!IMPORTANT]
> **These changes were made exclusively for the GameSir Nova Lite (T4N).** Other gamepads, including other GameSir models, are not guaranteed to work.

[Install](#install) · [Upgrade to R12](#upgrade-to-r12) · [Controls](#controls) · [Tested games](#tested-games) · [Troubleshooting](#troubleshooting) · [Credits](CREDITS.md)

## Before you start

- **PS3** — The tested setup ran Evilnat 4.93 CEX custom firmware with Cobra 8.5. The companion loader needs Cobra and access to PS3MAPI through syscall 8. Stay signed out of PSN when using these plugins. Stock firmware cannot load these plugins. PS3HEN and other firmware versions are unverified for this fork.
- **Controller** — Testing used Nova Lite firmware 7000 and the original receiver in **XInput** mode. Direct Bluetooth and wired USB connections were not tested.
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
5. Connect the receiver, reboot the PS3 and turn on the Nova Lite. Allow about 10 seconds for XPAD to start. Look for `XPAD Nova R12 loaded` or check [the log](#troubleshooting).
6. Check that the controller is in XInput mode (normally green). Try the D-pad and left stick on the XMB.

## Upgrade to R12

1. Quit to the XMB and back up your current XPAD folder and `boot_plugins.txt`.
2. Copy **all three SPRX files** from [plugins/ps3xpad](plugins/ps3xpad) into `/dev_hdd0/plugins/ps3xpad/`. Keep your three text files if you customized them. The full R11 companion is unchanged.
3. Check that the only XPAD boot entry is the one shown above. **Reboot once** to activate the new shortcuts. R10 cannot load the separate rumble-only file.

To verify a fresh download, run `sha256sum -c SHA256SUMS` from the extracted folder before editing the configuration. If using FTP, transfer in binary mode and compare the files downloaded back from the PS3 with the originals.

## Controls

Start with the boot plugin alone. If a game needs a companion, wait for the title screen or main menu and hold one shortcut for about a second. **Choose one companion per launch.** To switch, quit to the XMB and relaunch the game.

| Hold on the Nova Lite | PS3 buttons | What happens |
| --- | --- | --- |
| **View + L3 + RB** | Select + L3 + R1 | **Rumble only** · Loads `xpad_rumble.sprx`. Forwards vibration without changing inputs, controller identity or player assignments. |
| **View + L3 + R3** | Select + L3 + R3 | **Full R11** · Loads `xpad_game.sprx` for vibration, controller identification and player routing. Use for Mortal Kombat and Warhawk. |
| **View + LB + RB** | Select + L1 + R1 | Toggles the left stick between analog and D-pad directions, even without a companion. Switch back to analog for steering. |
| **View + Menu** | Select + Start | Cycles the controller’s USB modes. Use only to recover XInput. Changing modes can interrupt play. |

**L3** means pressing the left stick inward. **R3** is the right stick click. **RB** is the right shoulder button above the trigger. **View** is Select and **Menu** is Start.

> [!WARNING]
> **Diablo III players should use View + L3 + RB.** The full R11 shortcut (**View + L3 + R3**) froze the tested game both at the menu and during gameplay.

| Nova Lite | PS3 |
| --- | --- |
| A · B · X · Y | Cross · Circle · Square · Triangle |
| LB · RB | L1 · R1 |
| LT · RT | L2 · R2 with analog pressure |
| Home / Guide | PS, when the receiver sends the Guide button |

Motion controls are unavailable. Face buttons send either zero or full pressure. Games that rely on gradual face-button pressure may play differently.

## Game setups

Set controller numbers **before launching the game**. On the XMB, use the Nova Lite to open **Settings → Accessory Settings → Reassign Controllers**. The Mortal Kombat and Warhawk multiplayer tests used a PS3-compatible Speedlink with its own receiver as the other pad.

### Mortal Kombat (2011)

Use **full R11** for the slot workarounds below. The digital edition **NPUB30668, version 01.07** passed Sub-Zero’s Winter Blade combo test in solo practice and local 1v1 with the R10 boot plugin and this same R11 companion. Vibration was also confirmed.

**Solo play**

1. Disconnect every other controller and assign the Nova Lite to **Controller 3** at the XMB. Leave slots 1 and 2 empty.
2. Launch the game and hold **View + L3 + R3** for about one second at the title screen. Wait for the game plugin active message.
3. Play as Player 1. Use the D-pad for movement if needed, or toggle the left stick to D-pad mode with **View + LB + RB**.

R11 routes Controller 3 to Player 1 in NPUB30668. Other editions of the game have yet to be verified with the solo fix.

**Local 1v1**

1. Connect two pads. Assign the Speedlink to **Controller 1** and the Nova Lite to **Controller 3**. Leave Controller 2 empty.
2. At the title screen, hold **View + L3 + R3**. The game plugin presents Controller 3 as Player 2.
3. Press **Menu** on the Nova Lite to join. For left-stick movement, hold **View + LB + RB** until you see `Nova: left stick = D-pad`.

Earlier tests using the Nova Lite directly on Controller 1 (solo) or Controller 2 (multiplayer) failed the combo test even though individual button presses reached the game. The cause of the slot-dependent behavior remains unresolved. The multiplayer workaround responds to the controller layout, so it can also activate in other games. Return to normal controller assignments when you finish.

### Tested games

All tests used the original receiver in XInput mode. **Analog** is the default left-stick behavior. **D-pad** means the left stick was mapped to digital directions with **View + LB + RB**. A dash means the setting was not recorded.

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

These results cover the listed setups. Both R12 shortcuts were checked on the console. Some game results come from earlier versions, as indicated above.

**Other reported freezes** — Devil May Cry HD Collection froze when starting DMC1 after the full companion was loaded in the collection menu. Leave the companion unloaded there. Portal 2 also froze during startup, before a companion was loaded. The cause of those freezes is unconfirmed.

## Troubleshooting

Both logs are in `/dev_hdd0/plugins/ps3xpad/`. Start with `xpad.log` for the current boot. Check `xpad_game.log` after loading a companion. Its contents can be left over from the previous game if the new load failed.

<details>
<summary><strong>Unknown USB device or no input on the XMB</strong></summary>

1. Check for `XPAD Nova R12 loaded` and `USB init OK`. If the log is missing or stale, check the boot path, Cobra status and duplicate XPAD entries, then reboot.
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

- Check the in-game vibration setting. For vibration alone, try **View + L3 + RB**. The game must send motor commands to the Nova Lite’s slot. For player routing, follow the [game setups](#game-setups) and use the full companion.
- **Rumble only** — `XPAD: rumble-only module loaded` confirms the loader returned. Look for `worker: ready, exiting` in the game log after the hook is installed. The initialization thread exits while the hook stays active. The log still says `R10 queue connected` because R12 uses the same vibration queue. The boot log records the first motor commands as `Nova motor command`.
- **Full R11** — Look for `XPAD Rev: game module active`, then `result: all hooks installed` and `rumble IPC: connected to VSH queue` in the game log. Mortal Kombat should also log `MK solo: PS3 Controller 3 to Player 1` or `Two players: controllers 1 and 3`.
- **No running game process found** — If the boot log shows `get_all_pids failed` with `0x80010003`, check whether syscall 8 was disabled. In the tested setup, a normal reboot restored access. Stay signed out of PSN and check Cobra before relaunching the game.
- **Game freezes after activation** — Check for `LOAD_PROC_MODULE returned OK` in the boot log. A `LOAD_PROC_MODULE stuck >15s` warning means the loader was still waiting, even if a notification appeared. Avoid repeating that shortcut in the affected title.

</details>

<details>
<summary><strong>Steering feels digital or the sticks drift</strong></summary>

Hold **View + LB + RB** until you see `Nova: analog sticks`. The boot plugin applies stick calibration on the XMB and in games, with either companion or neither. The defaults in [xpad_analog.txt](plugins/ps3xpad/xpad_analog.txt) use 80% saturation and a 4% radial deadzone. One tested pad worked well at 85% saturation and a 1% deadzone. If your sticks drift, raise the deadzone a little at a time. Reboot after editing. Only change axis centers if you measured your own controller.

</details>

**Network and logs** — The boot plugin listens on UDP port 39001 for a compatible viewer and can stream controller input to a responding device. Use a trusted network. Logs can contain raw inputs and game process details. Review them before sharing excerpts.

## Remove or roll back

Close the game. Remove the XPAD line from `/dev_hdd0/boot_plugins.txt`, preserve other plugins and reboot. You can then remove the six XPAD files. To return to an older setup, restore its backed-up files and matching boot entry together, then reboot.

## Credits

Thanks to **OsirisX** for [PS3xPAD](https://www.psx-place.com/resources/ps3xpad.22/), **GabaRSk and contributors** for [XPAD Revolution](https://github.com/GabaRSk/XPAD-Revolution), and **whytheperson** for the [earlier Nova Lite fork](https://github.com/whytheperson/GameSir-PS3). Their work made this T4N adaptation possible.

See [credits and license notices](CREDITS.md) for the other developers, projects and testers behind this release. This is an independent community project, unaffiliated with Sony or GameSir.

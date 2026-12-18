# Windows Steam for Mac

A one-click macOS app that runs the **Windows version of Steam** using Wine. Use it to play Windows-only Steam games on a Mac, for example with friends on PC.

It's free and light: the app is a small script plus a 60 KB helper. On first launch it downloads everything it needs into `~/Library/Application Support/WindowsSteam`. After that, one click starts Steam.

> ⚠️ Not affiliated with Valve, Steam, CodeWeavers or Apple. Use at your own risk.

## Install

1. Download `Windows Steam.zip` from [Releases](../../releases), unzip it and drag **Windows Steam** into Applications.
2. Open it. macOS will block it the first time because it isn't signed. Go to **System Settings → Privacy & Security → Open Anyway**.
3. Click **Continue**. First setup downloads about 1 GB and takes 5–15 minutes, with progress shown in notifications. Apple Silicon Macs may ask for your password to install Rosetta 2.
4. Log in to Steam and install your games.

## What it sets up

| Part | Version | Why |
|---|---|---|
| [Wine](https://github.com/Gcenx/macOS_Wine_builds) (Gcenx build) | 11.0_1 | Runs Windows programs |
| [DXMT](https://github.com/3Shain/dxmt) (Apple Silicon only) | 0.74, SHA-256 checked | Converts Direct3D 10/11 to Metal for much higher FPS |
| Steam for Windows | latest | Installed silently from Valve's CDN |
| Rosetta 2 | — | Only installed if it's missing |

**Performance settings:**
- Wine logging is off.
- The Steam overlay is off.
- Steam's built-in browser runs in software mode so its window isn't black. Steam doesn't pass the GPU-off flags to its browser (`steamwebhelper.exe`), so a tiny helper ([source](wrapper/steamwebhelper.c)) takes its place and starts the real one with `--disable-gpu --single-process`. The app re-applies it whenever Steam updates.
- Retina scaling is off.
- Steam runs inside a Wine virtual desktop sized to the screen.

## Tips

- Unity games: in Steam, set the game's launch options to `-force-d3d11-no-singlethreaded -screen-fullscreen 0`.
- **Games with kernel anti-cheat (Valorant, many shooters) won't work.**
- Missing video cutscenes: install the GStreamer 1.28.1 universal `.pkg` from gstreamer.freedesktop.org.
- To reset, quit Steam, delete `~/Library/Application Support/WindowsSteam` and open the app again.
- The log is `~/Library/Application Support/WindowsSteam/launcher.log`.

## Credits

The Steam launch settings and DXMT layout come from [notpop/steam-on-m1-wine](https://github.com/notpop/steam-on-m1-wine) (MIT). Wine is built by [Gcenx](https://github.com/Gcenx/macOS_Wine_builds) and DXMT by [3Shain](https://github.com/3Shain/dxmt). Each is under its own licence.

<div align="center">
 
# Teleprompter VST3
 
**A teleprompter that lives inside your DAW.** Read your script while you record, without a second app or a second screen.
 
**English** · [Español](README.es.md) · [Русский](README.ru.md)
 
[![Download](https://img.shields.io/github/v/release/gindeadan18/TeleprompterVST?label=download&style=for-the-badge)](https://github.com/gindeadan18/TeleprompterVST/releases/latest)
[![Build](https://img.shields.io/github/actions/workflow/status/gindeadan18/TeleprompterVST/build.yml?style=for-the-badge)](https://github.com/gindeadan18/TeleprompterVST/actions)
![Platform](https://img.shields.io/badge/platform-Windows%20x64-blue?style=for-the-badge)
[![License](https://img.shields.io/github/license/gindeadan18/TeleprompterVST?style=for-the-badge)](LICENSE)
 
<img width="899" alt="Teleprompter VST3 window inside a DAW, showing the script scrolling with the current line highlighted" src="https://github.com/user-attachments/assets/e0ed4235-d95b-49de-b024-9685e285a552" />
 
</div>
 
## Why
 
If you record voice-overs, podcasts, audiobooks or YouTube narration in a DAW, you usually end up juggling the DAW plus a separate teleprompter app or a printed script. This plugin puts the script in a plugin window, right next to your tracks. It doesn't process audio at all. It passes the signal through untouched.
 
## Features
 
- **Paste your script** with "Editar guion". It's saved inside your DAW project, so it reopens with the session.
- **Auto-scroll at a fixed speed**, from 5 to 200 lines per minute.
- **Adjustable font size** from 20 to 140 px. The window can be resized up to 2400×1600.
- **Current-line highlight** (optional): the line to read is bright and the rest is dimmed.
- **Play / Pause and Home** buttons. Click the text to pause or resume, and use the mouse wheel to move back and forth.
- **Automatable parameters:** speed, size and highlight show up as normal plugin parameters, so you can automate them from the DAW.
- **Zero impact on audio**: no processing and no added latency.
 
> The interface is currently in Spanish. The controls are: *Editar guion* = Edit script, *Listo* = Done, *Reproducir / Pausa* = Play / Pause, *Inicio* = Back to start, *Resaltar línea actual* = Highlight current line, *Velocidad* = Speed, *Tamaño* = Size.
 
## Download and install
 
1. Download the latest `.zip` from **[Releases](https://github.com/gindeadan18/TeleprompterVST/releases/latest)**.
2. Unzip it and copy the `Teleprompter.vst3` folder to:
   ```
   C:\Program Files\Common Files\VST3\
   ```
   Windows will ask for administrator permission.
3. Open your DAW, rescan plugins and add **Teleprompter** as an effect on a track.
 
**Tip:** put it on a track you're not recording (or on an empty track), then drag the plugin window to wherever you look while you record.
 
## Tested DAWs
 
| DAW | Status |
|---|---|
| Fender Studio Pro (formerly Studio One) | ✅ Works |
| REAPER | ✅ Works |
| FL Studio | ✅ Works |
| Ableton Live, Cubase, Bitwig, others | Not tested yet. Feedback welcome |
 
If you try it in another DAW, please [open an issue](https://github.com/gindeadan18/TeleprompterVST/issues) to say whether it works.
 
## Troubleshooting
 
- **The DAW doesn't show the plugin:** check that you copied the whole `Teleprompter.vst3` folder (not just a file inside it), and force a plugin rescan.
- **Windows blocked the files:** before unzipping, right-click the `.zip` → *Properties* → tick *Unblock* → *OK*.
- **Antivirus warning:** the plugin isn't code-signed yet. You can build it yourself from the source (see below) if you prefer.
 
## Roadmap
 
- [ ] Redesigned interface
- [ ] macOS support (VST3 / AU)
 
Ideas and bug reports are welcome in [Issues](https://github.com/gindeadan18/TeleprompterVST/issues).
 
## Build from source
 
Built with [JUCE 8](https://juce.com/) and CMake. JUCE is downloaded automatically during configuration.
 
**Requirements:** Windows, Visual Studio 2022 (with "Desktop development with C++") and CMake 3.22+.
 
```bash
cmake -B build -G "Visual Studio 17 2022" -A x64
cmake --build build --config Release --target Teleprompter_VST3
```
 
The plugin ends up in `build/Teleprompter_artefacts/Release/VST3/Teleprompter.vst3`.
Build the `Teleprompter_Standalone` target to run it as a standalone app.
 
Every push is also built by GitHub Actions. Pushing a `v*` tag (for example `v1.0.0`) publishes a Release with the `.zip` attached.
 
## License
 
[GNU AGPLv3](LICENSE). You can use, modify and share it freely. If you distribute a modified version, it must stay open source under the same license.
 
VST is a registered trademark of Steinberg Media Technologies GmbH.
 

# Rekeyer VST3 (Windows, 64-bit)

This is source code. Build it once to get the plugin.

## Build online (no tools to install)
1. Make a new GitHub repository.
2. Upload everything in this folder, including the `.github` folder (it may be hidden).
3. Open the Actions tab, open the finished "Build Rekeyer VST3" run, download `Rekeyer-Setup-Windows`.

## Install
1. Unzip, run `Rekeyer-Setup.exe` and allow admin access. It is unsigned, so Windows may warn you.
2. FL Studio: Options > Manage plugins > Find installed plugins. Add Rekeyer to a mixer effect slot.
   Other DAWs that load VST3: rescan plugins.

Needs the Microsoft Edge WebView2 Runtime (usually already on Windows 10/11).

## Limits
- Works on files: load, preview, save the .mid, drag it into your project.
- Previews play through Windows audio, not the DAW mixer, and do not follow DAW tempo.
- Closing the plugin window clears what you loaded.

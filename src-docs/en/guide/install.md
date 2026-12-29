# Installation

![VST2413](/assets/logo.png)

Download the prebuilt plug-ins from the [GitHub Releases page](https://github.com/logue/ym2413_vst3-public/releases). The Windows version is a ZIP file and the macOS version is a DMG.

## Windows (verified)

1. Extract `VST2413-*-windows-x86_64.zip`.
2. Copy `VST2413P.vst3`, `VST2413R.vst3`, and `VST2413S.vst3` as complete **folders** to one of these locations.
   - All users: `C:\Program Files\Common Files\VST3\`
   - Current user: `%LOCALAPPDATA%\Programs\Common\VST3\`
3. Open **Studio > VST Plug-in Manager** in Cubase Pro 13 and rescan.
4. Add VST2413P / R / S to an instrument track.

From an elevated PowerShell, after building, installation can also be performed with:

```powershell
.\scripts\install-windows.ps1
```

For a per-user installation:

```powershell
.\scripts\install-windows.ps1 -Destination "$env:LOCALAPPDATA\Programs\Common\VST3"
```

To uninstall, close Cubase and remove the corresponding `.vst3` directory from the chosen location. Do not remove only a DLL while Cubase has loaded it.

## macOS (verified)

Building a universal Intel / Apple Silicon binary and loading and playing it in a DAW have been verified on a real Mac. See [BUILD.md](./build) for build steps.

Open the DMG and drag the `.vst3` bundles onto the included `VST3` folder (`/Library/Audio/Plug-Ins/VST3`, requires an administrator password). To install for your user only, copy them to `~/Library/Audio/Plug-Ins/VST3/` instead.

The usual per-user location is `~/Library/Audio/Plug-Ins/VST3/`. `/Library/Audio/Plug-Ins/VST3/` is a system-wide location requiring administrator privileges.

:::note
The macOS build is not code-signed or notarized. If macOS security (Gatekeeper) refuses to load it, remove the quarantine attribute after installing:

```bash
xattr -dr com.apple.quarantine ~/Library/Audio/Plug-Ins/VST3/VST2413*.vst3
```

:::

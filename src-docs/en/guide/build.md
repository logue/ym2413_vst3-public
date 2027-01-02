# Build

The VST3 SDK (MIT licensed) is obtained through [vcpkg](https://vcpkg.io/) manifest mode. The official port omits VSTGUI and the CMake helpers, so the overlay port [`ports/vst3sdk-source`](https://github.com/ruliciamisaki/ym2413_vst3-public/tree/main/ports/vst3sdk-source) installs the full SDK source tree including VSTGUI. The pinned target is VST3 SDK `v3.8.1_build_84`. vcpkg fetches it automatically during CMake configure, so no manual SDK checkout is needed (`-DVST3_SDK_ROOT=...` still overrides it).

Building it yourself is recommended over using the prebuilt binaries. Tool installation commands for each OS are listed below.

## Getting the source

The sound core, [emu2413](https://github.com/digital-sound-antiques/emu2413), is a Git submodule (`source/emu2413`). Clone with `--recurse-submodules`:

```bash
git clone --recurse-submodules https://github.com/logue/ym2413_vst3-public.git
```

In an existing clone, or after pulling updates, run:

```bash
git submodule update --init
```

GitHub's "Download ZIP" does not include submodules, so it cannot be built as is.

## Windows

Requirements:

- Visual Studio 2026 or Build Tools with “Desktop development with C++”
- CMake 4.2 or newer (required for the Visual Studio 2026 CMake generator)
- vcpkg (`VCPKG_ROOT`)

### Installing the tools (Chocolatey)

Run in an elevated PowerShell:

```powershell
choco install -y visualstudio2026buildtools --package-parameters "--add Microsoft.VisualStudio.Workload.VCTools --includeRecommended"
choco install -y cmake --installargs 'ADD_CMAKE_TO_PATH=System'
choco install -y git
```

Clone and bootstrap vcpkg, then set `VCPKG_ROOT` (takes effect in new terminals):

```powershell
git clone https://github.com/microsoft/vcpkg.git C:\vcpkg
C:\vcpkg\bootstrap-vcpkg.bat -disableMetrics
[Environment]::SetEnvironmentVariable('VCPKG_ROOT', 'C:\vcpkg', 'User')
```

### Building

From **Developer PowerShell for VS 2026**:

```powershell
.\scripts\build-windows.ps1
```

The generated bundles are `build\VST3\Release\VST2413P.vst3`, `VST2413R.vst3`, and `VST2413S.vst3`. Treat every `.vst3` as a complete directory.

To install them for all users, run in an elevated PowerShell:

```powershell
.\scripts\install-windows.ps1
```

To install them for the current user only:

```powershell
.\scripts\install-windows.ps1 -Destination "$env:LOCALAPPDATA\Programs\Common\VST3"
```

To create a ZIP that does not contain the SDK:

```powershell
.\scripts\package-release.ps1 -Version 1.1.0
```

## macOS

Requirements are Xcode or the Xcode Command Line Tools, CMake 3.25 or newer, and vcpkg (`VCPKG_ROOT`). The helper requests a universal binary. With Command Line Tools only, it sets `XCODE_VERSION` automatically so the SDK's Xcode version check passes.

### Installing the tools (Homebrew)

```bash
xcode-select --install          # Command Line Tools (not needed if full Xcode is installed)
brew install cmake ninja git
git clone https://github.com/microsoft/vcpkg.git ~/vcpkg
~/vcpkg/bootstrap-vcpkg.sh -disableMetrics
echo 'export VCPKG_ROOT="$HOME/vcpkg"' >> ~/.zshrc
source ~/.zshrc
```

To use full Xcode instead, install it from the App Store and run `sudo xcode-select -s /Applications/Xcode.app/Contents/Developer`. `brew install vcpkg` provides only the tool without port definitions, so point `VCPKG_ROOT` at the Git clone above.

### Building

```bash
bash scripts/build-macos.sh
bash scripts/install-macos.sh
```

The generated bundles are `build/VST3/Release/VST2413P.vst3`, `VST2413R.vst3`, and `VST2413S.vst3`.

To create a DMG, run `VERSION=1.1.0 bash scripts/package-release-macos.sh`.

The build, the SDK validator, and loading and playback in a DAW have been verified on a real Mac. Before distributing a macOS build, sign and notarize it and check Gatekeeper behavior.

## Linux (not tested in a DAW)

The build and the SDK validator pass on Ubuntu 24.04. Loading and playing in a DAW has not been tested. These steps are for Ubuntu 24.04. Requirements are a C++17 compiler, CMake 3.25 or newer, vcpkg (`VCPKG_ROOT`), and the X11 / Wayland development packages used by VSTGUI.

### Installing the tools (apt)

```bash
sudo apt-get update
sudo apt-get install -y build-essential cmake git curl zip unzip tar pkg-config \
  libx11-dev libx11-xcb-dev libxcb-util-dev libxcb-cursor-dev libxcb-keysyms1-dev libxcb-xkb-dev \
  libxkbcommon-dev libxkbcommon-x11-dev libfontconfig1-dev libcairo2-dev libfreetype6-dev \
  libpango1.0-dev libwayland-dev wayland-protocols libgtkmm-3.0-dev libsqlite3-dev
git clone https://github.com/microsoft/vcpkg.git ~/vcpkg
~/vcpkg/bootstrap-vcpkg.sh -disableMetrics
echo 'export VCPKG_ROOT="$HOME/vcpkg"' >> ~/.bashrc
export VCPKG_ROOT="$HOME/vcpkg"
```

### Building

```bash
bash scripts/build-linux.sh
```

The generated bundles are `build/VST3/Release/VST2413P.vst3`, `VST2413R.vst3`, and `VST2413S.vst3`. Treat every `.vst3` as a complete directory. To install them for the current user, copy them to `~/.vst3/`:

```bash
mkdir -p ~/.vst3
cp -R build/VST3/Release/VST2413{P,R,S}.vst3 ~/.vst3/
```

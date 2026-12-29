# Build

The VST3 SDK (MIT licensed) is obtained through [vcpkg](https://vcpkg.io/) manifest mode. The official port omits VSTGUI and the CMake helpers, so the overlay port [`ports/vst3sdk-source`](https://github.com/ruliciamisaki/ym2413_vst3-public/tree/main/ports/vst3sdk-source) installs the full SDK source tree including VSTGUI. The pinned target is VST3 SDK `v3.8.1_build_84`. vcpkg fetches it automatically during CMake configure, so no manual SDK checkout is needed (`-DVST3_SDK_ROOT=...` still overrides it).

Building it yourself is recommended over using the prebuilt binaries. Tool installation commands for each OS are listed below.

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

The generated bundles are `build\VST3\Release\VST2413P.vst3`, `VST2413R.vst3`, and `VST2413S.vst3`. Treat every `.vst3` as a complete directory. To create a ZIP that does not contain the SDK:

```powershell
.\scripts\package-release.ps1 -Version 1.0.0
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

To create a DMG, run `VERSION=1.0.0 bash scripts/package-release-macos.sh`.

The build, the SDK validator, and loading and playback in a DAW have been verified on a real Mac. Before distributing a macOS build, sign and notarize it and check Gatekeeper behavior.

## Linux (unverified)

Building and running on Linux has not been tested. These steps target Ubuntu 24.04 and are based on the packages that the VST3 SDK and VSTGUI require. Requirements are a C++17 compiler, CMake 3.25 or newer, vcpkg (`VCPKG_ROOT`), and the X11 / Wayland development packages used by VSTGUI.

### Installing the tools (apt)

```bash
sudo apt-get update
sudo apt-get install -y build-essential cmake git curl zip unzip tar pkg-config \
  libx11-dev libx11-xcb-dev libxcb-util-dev libxcb-cursor-dev libxcb-keysyms1-dev libxcb-xkb-dev \
  libxkbcommon-dev libxkbcommon-x11-dev libfontconfig1-dev libcairo2-dev libfreetype6-dev \
  libpango1.0-dev libwayland-dev wayland-protocols
git clone https://github.com/microsoft/vcpkg.git ~/vcpkg
~/vcpkg/bootstrap-vcpkg.sh -disableMetrics
echo 'export VCPKG_ROOT="$HOME/vcpkg"' >> ~/.bashrc
export VCPKG_ROOT="$HOME/vcpkg"
```

### Building

There is no helper script for Linux, so run CMake directly:

```bash
cmake -S . -B build \
  -DCMAKE_TOOLCHAIN_FILE="$VCPKG_ROOT/scripts/buildsystems/vcpkg.cmake" \
  -DCMAKE_BUILD_TYPE=Release
cmake --build build --parallel --target vst2413p vst2413r vst2413s
```

The generated bundles are `build/VST3/Release/VST2413P.vst3`, `VST2413R.vst3`, and `VST2413S.vst3`. Treat every `.vst3` as a complete directory. To install them for the current user, copy them to `~/.vst3/`:

```bash
mkdir -p ~/.vst3
cp -R build/VST3/Release/VST2413{P,R,S}.vst3 ~/.vst3/
```

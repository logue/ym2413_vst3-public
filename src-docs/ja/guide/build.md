# ビルド

VST3 SDK（MIT ライセンス）は [vcpkg](https://vcpkg.io/) のマニフェストモードで取得します。公式ポートは VSTGUI と CMake ヘルパーを含まないため、SDK ソース一式（VSTGUI 込み）を導入するオーバーレイポート [`ports/vst3sdk-source`](https://github.com/ruliciamisaki/ym2413_vst3-public/tree/main/ports/vst3sdk-source) を使います。固定対象は VST3 SDK `v3.8.1_build_84` です。CMake 構成時に vcpkg が自動で取得するため、手動の SDK チェックアウトは不要です（`-DVST3_SDK_ROOT=...` で任意の SDK を指定することもできます）。

配布バイナリより、各自の環境でビルドすることを推奨します。以下に OS ごとのツール導入コマンドを示します。

## ソースの取得

音源コアの [emu2413](https://github.com/digital-sound-antiques/emu2413) は Git サブモジュール（`source/emu2413`）です。`--recurse-submodules` を付けてクローンします。

```bash
git clone --recurse-submodules https://github.com/logue/ym2413_vst3-public.git
```

クローン済みの場合や、更新を取り込んだ後は次を実行します。

```bash
git submodule update --init
```

GitHub の「Download ZIP」にはサブモジュールが含まれないため、そのままではビルドできません。

## Windows

必要なもの:

- Visual Studio 2026 または Build Tools の「Desktop development with C++」
- CMake 4.2 以上（Visual Studio 2026 の CMake ジェネレーターに必要）
- vcpkg（`VCPKG_ROOT`）

### ツールのインストール（Chocolatey）

管理者権限の PowerShell で実行します。

```powershell
choco install -y visualstudio2026buildtools --package-parameters "--add Microsoft.VisualStudio.Workload.VCTools --includeRecommended"
choco install -y cmake --installargs 'ADD_CMAKE_TO_PATH=System'
choco install -y git
```

vcpkg は Git で取得してブートストラップし、`VCPKG_ROOT` を設定します（新しいターミナルで有効になります）。

```powershell
git clone https://github.com/microsoft/vcpkg.git C:\vcpkg
C:\vcpkg\bootstrap-vcpkg.bat -disableMetrics
[Environment]::SetEnvironmentVariable('VCPKG_ROOT', 'C:\vcpkg', 'User')
```

### ビルド

**Developer PowerShell for VS 2026** から:

```powershell
.\scripts\build-windows.ps1
```

生成物は `build\VST3\Release\VST2413P.vst3`、`VST2413R.vst3`、`VST2413S.vst3` です。各 `.vst3` はフォルダー単位で扱ってください。

全ユーザー用に入れるには、管理者権限の PowerShell で実行します。

```powershell
.\scripts\install-windows.ps1
```

現在のユーザーだけに入れるには、次のようにします。

```powershell
.\scripts\install-windows.ps1 -Destination "$env:LOCALAPPDATA\Programs\Common\VST3"
```

SDK を含めない ZIP を作るには:

```powershell
.\scripts\package-release.ps1 -Version 1.1.0
```

## macOS

必要なものは Xcode または Xcode Command Line Tools、CMake 3.25 以上、vcpkg（`VCPKG_ROOT`）です。スクリプトは universal binary を指定します。Command Line Tools のみの場合は、SDK の Xcode バージョン検査を通すため `XCODE_VERSION` を自動設定します。

### ツールのインストール（Homebrew）

```bash
xcode-select --install          # Command Line Tools（Xcode 本体があれば不要）
brew install cmake ninja git
git clone https://github.com/microsoft/vcpkg.git ~/vcpkg
~/vcpkg/bootstrap-vcpkg.sh -disableMetrics
echo 'export VCPKG_ROOT="$HOME/vcpkg"' >> ~/.zshrc
source ~/.zshrc
```

Xcode 本体を使う場合は App Store からインストールし、`sudo xcode-select -s /Applications/Xcode.app/Contents/Developer` を実行してください。`brew install vcpkg` はツール本体のみでポート定義を含まないため、上記のように Git で取得したものを `VCPKG_ROOT` に指定します。

### ビルド

```bash
bash scripts/build-macos.sh
bash scripts/install-macos.sh
```

生成物は `build/VST3/Release/VST2413P.vst3`、`VST2413R.vst3`、`VST2413S.vst3` です。

DMG を作るには `VERSION=1.1.0 bash scripts/package-release-macos.sh` を実行します。

macOS 実機でビルド、SDK validator の通過、DAW での読み込みと動作を確認済みです。配布する場合は、コード署名と公証を行い、Gatekeeper の動作を確認してください。

## Linux（DAW では未検証）

Ubuntu 24.04 でビルドと SDK validator の通過を確認済みです。DAW での読み込みと動作は確認していません。以下は Ubuntu 24.04 向けの手順です。必要なものは C++17 対応のコンパイラ、CMake 3.25 以上、vcpkg（`VCPKG_ROOT`）、VSTGUI が使う X11 / Wayland 関連の開発パッケージです。

### ツールのインストール（apt）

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

### ビルド

```bash
bash scripts/build-linux.sh
```

生成物は `build/VST3/Release/VST2413P.vst3`、`VST2413R.vst3`、`VST2413S.vst3` です。各 `.vst3` はフォルダー単位で扱ってください。現在のユーザーに入れるには、`~/.vst3/` へコピーします。

```bash
mkdir -p ~/.vst3
cp -R build/VST3/Release/VST2413{P,R,S}.vst3 ~/.vst3/
```

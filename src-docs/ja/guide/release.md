# 公開前チェックリスト

1. `git submodule status` で、サブモジュール `source/emu2413` が意図したバージョンを指し、改変がないことを確認します。バージョンを変えた場合は、`src-docs/{ja,en}/license/` の `notice.md` と `third-party-notices.md` のバージョン表記とライセンス原文も更新します。
2. `pnpm build:docs` で `docs/` を生成し、ライセンス文書（`src-docs/{ja,en}/license/` の `third-party-notices.md`、`notice.md`、`acknowledgments.md`。配布物では `licenses/`）、`docs/`、VST Compatible ロゴを配布物に同梱します。Windows ZIP は `scripts/package-release.ps1`、macOS DMG は `scripts/package-release-macos.sh` がこれを行います。
3. Windows では `scripts/build-windows.ps1` を実行し、各 `.vst3` に対して VST3 validator と Cubase Pro 13 の読み込み・発音を確認します。
4. macOS では `scripts/build-macos.sh` を実行し、universal binary（x86_64 / arm64）であることと DAW での読み込み・発音を確認します。macOS 版はコード署名・公証を行っていないため、リリースノートにその旨を明記します。
5. 各 `vst3/Vst2413*Factory.cpp` の `BEGIN_FACTORY_DEF` の URL 欄が 3 ファイルとも同じで、このリポジトリ（`https://github.com/logue/ym2413_vst3-public`）、マニュアル（`https://logue.dev/ym2413_vst3-public/`、`(Manual)` 付き）、元のリポジトリ（`https://github.com/ruliciamisaki/ym2413_vst3-public`、`(Original)` 付き）の順に並んでいることを確認します。全体で 255 文字以内に収めます。keijiro 氏の原版の URL は設定せず、権利者による承認があるような表示を避けます。
6. `origin` がこの公開用リポジトリを指し、旧 VST2 プロジェクト、ビルド生成物、VST3 SDK 本体、private リポジトリの履歴が含まれていないことを確認します。

```powershell
git remote get-url origin
git ls-files
```

## タグによる自動リリース

`1.2.0`（または `v1.2.0`）形式のタグをプッシュすると、GitHub Actions（`.github/workflows/release.yml`）が Windows、macOS、Linux 版をビルドし、パッケージを添付したリリースを公開します。いずれかの OS でビルドまたは VST3 validator が失敗した場合は公開しません。`1.2.0-beta.1` のような接尾辞付きのタグはプレリリースになります。

DAW での確認は自動化されないため、タグを付ける前に上のチェックリストを済ませてください。

```bash
git tag 1.2.0
git push origin 1.2.0
```

これは法的助言ではありません。商号、配布地域、商用サポート、署名証明書など固有の条件がある場合は、公開前に専門家へ確認してください。

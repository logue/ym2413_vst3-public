# インストール

![VST2413](/assets/logo.png)

ビルド済みのプラグインは、[GitHub の Releases ページ](https://github.com/logue/ym2413_vst3-public/releases)からダウンロードできます。Windows 版は ZIP、macOS 版は DMG です。

## Windows（検証済み）

1. `VST2413-*-windows-x86_64.zip` を展開します。
2. `VST2413P.vst3`、`VST2413R.vst3`、`VST2413S.vst3` を、**フォルダーのまま**次のいずれかへコピーします。
   - 全ユーザー: `C:\Program Files\Common Files\VST3\`
   - 現在のユーザーのみ: `%LOCALAPPDATA%\Programs\Common\VST3\`
3. Cubase Pro 13 の **Studio > VST Plug-in Manager** を開き、再スキャンします。
4. インストゥルメントトラックへ VST2413P / R / S を追加します。

管理者権限の PowerShell なら、ビルド済みの状態で次のコマンドでも入れられます。

```powershell
.\scripts\install-windows.ps1
```

ユーザー専用ディレクトリへ入れる例はこれです。

```powershell
.\scripts\install-windows.ps1 -Destination "$env:LOCALAPPDATA\Programs\Common\VST3"
```

プラグインを削除する場合は、インストール先の対応する `.vst3` フォルダーを閉じた Cubase の状態で削除します。Cubase が読み込み中の DLL だけを削除しないでください。

## macOS（検証済み）

Intel / Apple Silicon の universal binary として、macOS 実機でのビルドと DAW での読み込み・動作を確認済みです。ビルド手順は [BUILD.md](./build) を参照してください。

DMG を開き、`.vst3` を同梱の `VST3` フォルダー（`/Library/Audio/Plug-Ins/VST3`、管理者パスワードが必要）へドラッグします。自分のユーザーだけに入れる場合は `~/Library/Audio/Plug-Ins/VST3/` へコピーしてください。

通常のユーザー別配置先は `~/Library/Audio/Plug-Ins/VST3/` です。全ユーザー用の `/Library/Audio/Plug-Ins/VST3/` は管理者権限が必要です。

:::note
macOS 版はコード署名・公証を行っていません。macOS のセキュリティ設定（Gatekeeper）により読み込みを拒否される場合は、配置後に次のコマンドで隔離属性を外してください。

```bash
xattr -dr com.apple.quarantine ~/Library/Audio/Plug-Ins/VST3/VST2413*.vst3
```

:::

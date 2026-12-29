# Release checklist

1. Verify that `source/emu2413/readme.txt` is retained verbatim and that the altered-source marker remains in `source/emu2413/emu2413.c`.
2. Generate `docs/` with `pnpm build:docs`, then include the license documents (`third-party-notices.md`, `notice.md`, and `acknowledgments.md` from `src-docs/{ja,en}/license/`, placed in `licenses/`), `docs/`, and the VST Compatible logo in the release packages. `scripts/package-release.ps1` (Windows ZIP) and `scripts/package-release-macos.sh` (macOS DMG) do this.
3. On Windows, run `scripts/build-windows.ps1`, then validate each `.vst3` with the VST3 validator and by loading and playing it in Cubase Pro 13.
4. On macOS, run `scripts/build-macos.sh`, then confirm that the bundles are universal binaries (x86_64 / arm64) and that they load and play in a DAW. The macOS build is not code-signed or notarized; state this in the release notes.
5. Verify that the `BEGIN_FACTORY_DEF` URL in every `vst3/Vst2413*Factory.cpp` is `https://github.com/ruliciamisaki/ym2413_vst3-public`. Do not use the original-project URL; this avoids implying endorsement by its copyright holder.
6. Verify that `origin` points to this public repository and that the old VST2 projects, build outputs, VST3 SDK checkout, and private-repository history are not included.

```powershell
git remote get-url origin
git ls-files
```

This checklist is not legal advice. Consult a qualified professional before release if your trade name, distribution territory, commercial support, or signing certificate imposes additional requirements.

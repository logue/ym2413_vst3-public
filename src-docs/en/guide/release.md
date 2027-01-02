# Release checklist

1. Run `git submodule status` and verify that the submodule `source/emu2413` points to the intended version and has no modifications. If the version changed, also update the version and license text in `notice.md` and `third-party-notices.md` under `src-docs/{ja,en}/license/`.
2. Generate `docs/` with `pnpm build:docs`, then include the license documents (`third-party-notices.md`, `notice.md`, and `acknowledgments.md` from `src-docs/{ja,en}/license/`, placed in `licenses/`), `docs/`, and the VST Compatible logo in the release packages. `scripts/package-release.ps1` (Windows ZIP) and `scripts/package-release-macos.sh` (macOS DMG) do this.
3. On Windows, run `scripts/build-windows.ps1`, then validate each `.vst3` with the VST3 validator and by loading and playing it in Cubase Pro 13.
4. On macOS, run `scripts/build-macos.sh`, then confirm that the bundles are universal binaries (x86_64 / arm64) and that they load and play in a DAW. The macOS build is not code-signed or notarized; state this in the release notes.
5. Verify that the URL field of `BEGIN_FACTORY_DEF` is the same in every `vst3/Vst2413*Factory.cpp` and lists, in this order, this repository (`https://github.com/logue/ym2413_vst3-public`), the manual (`https://logue.dev/ym2413_vst3-public/`, marked `(Manual)`), and the repository it was forked from (`https://github.com/ruliciamisaki/ym2413_vst3-public`, marked `(Original)`). Keep the whole field within 255 characters. Do not use the URL of keijiro's original project; this avoids implying endorsement by its copyright holder.
6. Verify that `origin` points to this public repository and that the old VST2 projects, build outputs, VST3 SDK checkout, and private-repository history are not included.

```powershell
git remote get-url origin
git ls-files
```

## Automatic release by tag

Pushing a tag such as `1.2.0` (or `v1.2.0`) makes GitHub Actions (`.github/workflows/release.yml`) build the Windows, macOS and Linux versions and publish a release with the packages attached. Nothing is published if the build or the VST3 validator fails on any OS. Tags with a suffix, such as `1.2.0-beta.1`, become pre-releases.

Checks in a DAW are not automated, so complete the checklist above before tagging.

```bash
git tag 1.2.0
git push origin 1.2.0
```

This checklist is not legal advice. Consult a qualified professional before release if your trade name, distribution territory, commercial support, or signing certificate imposes additional requirements.

#!/usr/bin/env bash
# Creates a .tar.gz containing the three VST3 bundles, the legal notices and docs.
#
# Usage: VERSION=1.2.0 bash scripts/package-release-linux.sh
set -euo pipefail

project_root="$(cd "$(dirname "$0")/.." && pwd)"
version="${VERSION:-1.2.0}"
configuration="${CONFIGURATION:-Release}"
build_dir="${BUILD_DIR:-$project_root/build}"
output_dir="${OUTPUT_DIR:-$project_root/dist}"

package_name="VST2413-$version-linux-$(uname -m)"
stage="$output_dir/$package_name"
archive="$output_dir/$package_name.tar.gz"

[[ -e "$stage" ]] && { echo "Staging directory already exists: $stage" >&2; exit 1; }
[[ -e "$archive" ]] && { echo "Package already exists: $archive" >&2; exit 1; }
[[ -d "$project_root/docs" ]] || { echo "docs/ not found (run pnpm build:docs first)" >&2; exit 1; }

names=(VST2413P VST2413R VST2413S)
for name in "${names[@]}"; do
  bundle="$build_dir/VST3/$configuration/$name.vst3"
  [[ -d "$bundle" ]] || { echo "Bundle not found: $bundle (run scripts/build-linux.sh first)" >&2; exit 1; }
done

mkdir -p "$stage"
for name in "${names[@]}"; do
  cp -R "$build_dir/VST3/$configuration/$name.vst3" "$stage/"
done
cp "$project_root"/{README.md,LICENSE} "$stage/"
for lang in ja en; do
  mkdir -p "$stage/licenses/$lang"
  cp "$project_root/src-docs/$lang/license"/{third-party-notices,notice,acknowledgments}.md "$stage/licenses/$lang/"
done
cp -R "$project_root/docs" "$stage/docs"

tar -C "$output_dir" -czf "$archive" "$package_name"
rm -rf "$stage"

echo "Created: $archive"

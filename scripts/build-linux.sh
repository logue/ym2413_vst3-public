#!/usr/bin/env bash
# Builds the three VST3 bundles for Linux. See src-docs/en/guide/build.md for
# the required packages.
set -euo pipefail

project_root="$(cd "$(dirname "$0")/.." && pwd)"
build_dir="${BUILD_DIR:-$project_root/build}"
configuration="${CONFIGURATION:-Release}"

command -v cmake >/dev/null || { echo "CMake 3.25 or newer is required." >&2; exit 1; }

if [[ -z "${VCPKG_ROOT:-}" ]]; then
  if [[ -f "$HOME/vcpkg/scripts/buildsystems/vcpkg.cmake" ]]; then
    export VCPKG_ROOT="$HOME/vcpkg"
  else
    echo "VCPKG_ROOT is not set. Install vcpkg and export VCPKG_ROOT." >&2
    exit 1
  fi
fi

cmake -S "$project_root" -B "$build_dir" \
  -DCMAKE_TOOLCHAIN_FILE="$VCPKG_ROOT/scripts/buildsystems/vcpkg.cmake" \
  -DCMAKE_BUILD_TYPE="$configuration"
cmake --build "$build_dir" --config "$configuration" --target vst2413p vst2413r vst2413s

echo "Built bundles: $build_dir/VST3/$configuration"

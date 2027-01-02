#!/bin/sh
# build.sh — Seinc build orchestrator.
#
#   scripts/build.sh                     # source validation + MZX (auto backend)
#   scripts/build.sh --format source     # source-package build only
#   scripts/build.sh --format mzx        # MZX container only
#   scripts/build.sh --backend blood     # require the Blood toolchain
#   scripts/build.sh --backend adapter   # force the C adapter backend
#   scripts/build.sh --rebuild           # recompile even if .so exists
#
# Env: MZ_BIN (default: mz on PATH), SEINC_BLOOD, SEINC_CC,
#      SEINC_FORCE_BACKEND, MOZHI_MZX_PLATFORM (cross-build stamp).
set -eu

cd "$(dirname "$0")/.."

FORMAT="both"
BACKEND="${SEINC_FORCE_BACKEND:-auto}"
REBUILD=""
while [ $# -gt 0 ]; do
    case "$1" in
        --format) FORMAT="$2"; shift 2 ;;
        --backend) BACKEND="$2"; shift 2 ;;
        --rebuild) REBUILD="--rebuild"; shift ;;
        *) echo "build.sh: unknown option $1" >&2; exit 1 ;;
    esac
done

MZ="${MZ_BIN:-mz}"
command -v "$MZ" >/dev/null 2>&1 || {
    echo "build.sh: Mozhi CLI '$MZ' not found — set MZ_BIN=<path to mz/mozhi binary>" >&2
    exit 1
}

SEINC_FORCE_BACKEND="$BACKEND"
export SEINC_FORCE_BACKEND

if [ "$BACKEND" = "blood" ]; then
    command -v "${SEINC_BLOOD:-blood}" >/dev/null 2>&1 || {
        echo "build.sh: backend blood requested but no Blood toolchain on PATH" >&2
        exit 1
    }
fi

case "$FORMAT" in
    source)
        "$MZ" pkg build . --format source
        ;;
    mzx)
        "$MZ" pkg build . --format mzx $REBUILD
        ;;
    both)
        "$MZ" pkg build . --format source
        "$MZ" pkg build . --format mzx $REBUILD
        ;;
    *) echo "build.sh: unknown format '$FORMAT' (use source|mzx|both)" >&2; exit 1 ;;
esac

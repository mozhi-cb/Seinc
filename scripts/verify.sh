#!/bin/sh
# verify.sh — full verification pipeline for Seinc.
#
#   1. `mz pkg verify --full .` — the tera pipeline V01..V16 (+VRG with
#      --require-registry): manifest, source, dependencies, build, MZX
#      structure, ABI, exports, checksums, unit tests, integration
#      tests, compatibility, security, architecture, reproducibility,
#      installation test, final artifact.
#   2. `mz pkg inspect` on every built artifact in build/ (structure
#      check without execution).
#
# Env: MZ_BIN (default: mz on PATH), SEINC_REQUIRE_REGISTRY=1 adds VRG.
set -eu

cd "$(dirname "$0")/.."

MZ="${MZ_BIN:-mz}"
command -v "$MZ" >/dev/null 2>&1 || {
    echo "verify.sh: Mozhi CLI '$MZ' not found — set MZ_BIN=<path to mz/mozhi binary>" >&2
    exit 1
}

if [ "${SEINC_REQUIRE_REGISTRY:-0}" = "1" ]; then
    "$MZ" pkg verify --full --require-registry .
else
    "$MZ" pkg verify --full .
fi

for artifact in build/*.mzx; do
    [ -e "$artifact" ] || { echo "verify.sh: no MZX artifact in build/ (source-only verification)" ; exit 0; }
    echo "== inspect $artifact"
    "$MZ" pkg inspect "$artifact"
done

echo "verify.sh: verification pipeline passed"

#!/bin/sh
# test.sh — Seinc test runner.
#
# Runs, in order:
#   1. Blood toolchain validation (blood check / lint / test) when the
#      Blood toolchain is available. When it is absent this stage is
#      reported as SKIPPED — never as passed.
#   2. Mozhi unit tests (tests/*.test.mz) via `mz test`.
#
# Env: MZ_BIN (default: mz on PATH), SEINC_BLOOD.
set -eu

cd "$(dirname "$0")/.."

MZ="${MZ_BIN:-mz}"
command -v "$MZ" >/dev/null 2>&1 || {
    echo "test.sh: Mozhi CLI '$MZ' not found — set MZ_BIN=<path to mz/mozhi binary>" >&2
    exit 1
}

BLOOD_BIN="${SEINC_BLOOD:-blood}"
BLOOD_STATUS="skipped (no Blood toolchain on PATH)"
if command -v "$BLOOD_BIN" >/dev/null 2>&1; then
    echo "== blood check =="
    "$BLOOD_BIN" check
    echo "== blood lint =="
    "$BLOOD_BIN" lint || true   # lint findings are advisory pre-alpha
    echo "== blood test =="
    "$BLOOD_BIN" test
    BLOOD_STATUS="passed"
else
    echo "== blood check/lint/test: SKIPPED (${BLOOD_STATUS}) — install Blood to validate the canonical sources"
fi
echo "blood suite: ${BLOOD_STATUS}"

echo "== mozhi unit tests =="
"$MZ" test tests

echo "test.sh: all executed suites passed"

#!/bin/sh
# build_native.sh — single-command build invoked by
#   `mz pkg build --format mzx`
# through the manifest [build] build_command. Produces build/Seinc.so,
# the platform shared library that the MZX container wraps.
#
# Backend policy (honest, fail-closed):
#   1. If the real Blood toolchain is on PATH (or SEINC_BLOOD names
#      one), build from the canonical Blood sources in src/.
#   2. Otherwise build build/adapter/adapter.c — the C implementation
#      of the MZX ABI adapter contract — which compiles everywhere a
#      C compiler exists.
#   3. SEINC_FORCE_BACKEND=blood refuses the adapter fallback (CI mode
#      for Blood-only validation); SEINC_FORCE_BACKEND=adapter skips
#      the Blood probe.
# The script never fabricates an artifact: if no backend can produce
# a real shared library it exits non-zero and `mz pkg build` fails.
set -eu

cd "$(dirname "$0")/.."
mkdir -p build

BLOOD_BIN="${SEINC_BLOOD:-blood}"
FORCE="${SEINC_FORCE_BACKEND:-auto}"

have_blood() {
    command -v "$BLOOD_BIN" >/dev/null 2>&1
}

build_blood() {
    # Pre-alpha Blood documents `blood test`, `blood check`, `blood lint`.
    # The native build interface is expected to settle later; the
    # invocation below is the wired-in expectation (see
    # docs/BLOOD_BACKEND.md). If Blood rejects it, the failure is real
    # and blocks packaging — never silently swap backends on a Blood
    # error.
    echo "build_native: using Blood toolchain ($BLOOD_BIN)"
    "$BLOOD_BIN" check
    "$BLOOD_BIN" build --output build/Seinc.so
}

build_adapter() {
    echo "build_native: using adapter backend (C implementation of the MZX ABI contract)"
    CC_BIN="${SEINC_CC:-cc}"
    "$CC_BIN" -std=c11 -O2 -Wall -Wextra -fPIC -shared \
        -o build/Seinc.so build/adapter/adapter.c -lm
    echo "build_native: wrote build/Seinc.so"
    if ! have_blood; then
        echo "build_native: note — Blood toolchain not found on PATH;" \
             "the canonical Blood sources in src/ were NOT compiled" \
             "(see docs/BLOOD_BACKEND.md)."
    fi
}

case "$FORCE" in
    blood)
        have_blood || { echo "build_native: SEINC_FORCE_BACKEND=blood but no Blood toolchain on PATH (SEINC_BLOOD=$BLOOD_BIN)" >&2; exit 1; }
        build_blood
        ;;
    adapter)
        build_adapter
        ;;
    auto)
        if have_blood; then build_blood; else build_adapter; fi
        ;;
    *)
        echo "build_native: unknown SEINC_FORCE_BACKEND '$FORCE' (use auto|blood|adapter)" >&2
        exit 1
        ;;
esac

# Final sanity: the artifact must be a real shared object.
test -s build/Seinc.so || { echo "build_native: build/Seinc.so missing or empty" >&2; exit 1; }
exit 0

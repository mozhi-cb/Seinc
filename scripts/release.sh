#!/bin/sh
# release.sh — Seinc release pipeline (publish bundle + GitHub release).
#
# Wraps `mz pkg publish` (the tera pipeline): runs full verification,
# writes build/publish/ (registry-entry.json in the MZLib package
# schema, checksums-sha256.txt, verify-report.json, artifact), creates
# the GitHub release with the bundle as assets, and POSTs the registry
# entry to the MZLib API (the hosted registry currently has no publish
# endpoint — the client reports the result as "staged" unless the
# registry accepts it, per docs/tera/MZLIB_API_NOTES.md).
#
# Usage:
#   scripts/release.sh --repo mozhi-cb/Seinc            # release + POST
#   scripts/release.sh --dry-run                        # verify + stage only
#
# Auth: token via the standard MOZHI_GH_TOKEN / GITHUB_TOKEN / GH_TOKEN
# chain (never passed on the command line, never echoed).
#
# Only artifacts actually built and verified on their platform are
# released (see .github/workflows/release.yml for the per-platform CI).
set -eu

cd "$(dirname "$0")/.."

MZ="${MZ_BIN:-mz}"
command -v "$MZ" >/dev/null 2>&1 || {
    echo "release.sh: Mozhi CLI '$MZ' not found — set MZ_BIN=<path to mz/mozhi binary>" >&2
    exit 1
}

REPO_ARG=""
DRY_RUN=""
while [ $# -gt 0 ]; do
    case "$1" in
        --repo) REPO_ARG="--repo $2"; shift 2 ;;
        --dry-run) DRY_RUN="--dry-run"; shift ;;
        *) echo "release.sh: unknown option $1" >&2; exit 1 ;;
    esac
done

if [ -z "$DRY_RUN" ] && [ -z "$REPO_ARG" ]; then
    echo "release.sh: refusing to release without --repo (use --dry-run to stage only)" >&2
    exit 1
fi

# shellcheck disable=SC2086
set +e
"$MZ" pkg publish . $REPO_ARG $DRY_RUN
rc=$?
set -e

# Exit codes of `mz pkg publish` (tera pipeline):
#   0 = published  (release created AND registry accepted the entry)
#   2 = staged     (release created; registry has no publish endpoint
#                   yet — the documented integration path)
#   other non-zero = pipeline failure
if [ "$rc" = "0" ] && [ -n "$DRY_RUN" ]; then
    echo "release.sh: dry-run OK (bundle staged; no release created)"
elif [ "$rc" = "0" ]; then
    echo "release.sh: published"
elif [ "$rc" = "2" ]; then
    echo "release.sh: staged (registry did not accept metadata — see build/publish/publish-report.json)"
else
    echo "release.sh: publish failed (exit $rc)" >&2
    exit "$rc"
fi

if [ -z "$DRY_RUN" ]; then
    echo "release.sh: publish report:"
    cat build/publish/publish-report.json 2>/dev/null || true
fi

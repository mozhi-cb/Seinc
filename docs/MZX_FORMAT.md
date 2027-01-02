# MZX Format — as used by Seinc

The MZX library container is the existing Mozhi binary package format
(encoder/decoder live in the Mozhi interpreter and packager; this
document describes how Seinc produces and consumes it — the format
itself is owned by the Mozhi project, see docs/MZX_MODULES.md and
docs/MZX_ABI_V2.md there).

## Container produced by this repository

```
mz pkg build --format mzx
  -> build/Seinc-0.1.0-linux-x86_64.mzx
```

Contents and guarantees:

| Field | Value | Source |
|---|---|---|
| format | MZXL v1 | packager |
| name | `Seinc` | `[package] name` |
| version | `0.1.0` | `[package] version` |
| module | `seinc` | `[mzx] module` |
| abi | 1 | `[mzx] abi` |
| exports | 8 declared (names + arities) | `[mzx.exports]` |
| platform | `linux-x86_64` (or `MOZHI_MZX_PLATFORM`) | runtime triple |
| payload | ELF shared library (`build/Seinc.so`) | `[build] build_command` |

The packager re-reads and verifies the container it wrote (integrity,
magic, export count) and deletes a broken artifact instead of leaving
it behind. `mz pkg verify` / `mz pkg inspect` re-check integrity,
format, ABI, platform stamp and payload sha256 without executing any
module code; the authoritative export table is established at import
by `mz_module_init`.

## Artifact naming and platform mapping

`[release.platforms]` maps runtime platform triples to artifact
filenames; the installer picks the entry matching its own
`mzx_platform_id()`:

| triple | artifact |
|---|---|
| linux-x86_64 | Seinc-0.1.0-linux-x86_64.mzx |
| linux-aarch64 | Seinc-0.1.0-linux-aarch64.mzx |
| android-aarch64 | Seinc-0.1.0-android-aarch64.mzx |
| darwin-arm64 | Seinc-0.1.0-macos-arm64.mzx |
| windows-x86_64 | Seinc-0.1.0-windows-x86_64.mzx |

Cross-packaging stamps the container with `MOZHI_MZX_PLATFORM` while
the payload must genuinely target that platform — the verifier fails
closed on a lie at import time.

## Distribution metadata

`mz pkg publish` writes `build/publish/` containing the artifact,
`checksums-sha256.txt`, `verify-report.json` and
`registry-entry.json` in the exact package record schema the MZLib
registry serves (`schema/package.schema.json` fields incl.
`binaryOnlyMZX`, `abi`, `platforms`). The registry idempotency rule is
enforced: an existing name+version blocks the publish (released
versions are never overwritten).

## Capability gaps (documented, current runtime)

1. **Payload magic validation is ELF/Mach-O only.** The packager
   rejects PE binaries, so windows-x86_64 artifacts cannot be
   packaged until the runtime packager learns PE. The windows target
   config and CI stay wired; the MZX packaging step is honestly
   skipped for windows payloads.
2. **No publish endpoint** on the hosted MZLib registry — publishes
   report staged status (exit 2) with the full bundle written to
   `build/publish/`; the client-side POST contract is already in
   place for the day the registry accepts metadata.
3. **Import-time platform check** — a container stamped for another
   platform refuses to load (PKG012); cross-built artifacts must be
   import-tested on their target.

# Building and Releasing Seinc

## Prerequisites

- a Mozhi CLI (`mz`) — e.g. build from source at the stable tag:
  ```sh
  git clone --depth 1 --branch v3.20.0 https://github.com/crossberry-in/mozhi.git
  make -C mozhi/interpreter -j$(nproc)   # -> interpreter/build/mozhi
  export MZ_BIN=$PWD/mozhi/interpreter/build/mozhi
  ```
- a C compiler (adapter backend) — `cc`;
- the Blood toolchain (optional today — pre-alpha, not published;
  see docs/BLOOD_BACKEND.md).

`MZ_BIN` names the Mozhi binary when it is not on PATH as `mz`.

## Build

```sh
scripts/build.sh                     # source validation + MZX container
scripts/build.sh --format source     # source build only (build/summary.toml)
scripts/build.sh --format mzx        # MZX only (build/Seinc-0.1.0-<platform>.mzx)
scripts/build.sh --backend blood     # require the Blood toolchain (fail-closed)
scripts/build.sh --backend adapter   # force the C adapter backend
scripts/build.sh --rebuild           # recompile the payload
```

The MZX build runs `scripts/build_native.sh` (through the manifest
`[build] build_command`) to produce `build/Seinc.so`, wraps it into
the MZXL v1 container, and re-verifies the container it wrote.
Cross-stamping uses `MOZHI_MZX_PLATFORM=<triple>` (the payload must
genuinely target that platform).

## Test

```sh
scripts/test.sh                      # blood suite (or explicit SKIP) + mz test
```

`mz test tests` runs every `tests/*.test.mz` file from the package
root. Blood tests (`tests/*.blood`) require the Blood toolchain; when
it is absent the runner reports SKIPPED, never passed.

## Verify

```sh
scripts/verify.sh                    # mz pkg verify --full + artifact inspect
SEINC_REQUIRE_REGISTRY=1 scripts/verify.sh   # adds the VRG registry check
```

The full pipeline covers V01 manifest, V02 sources, V03 dependencies,
V04 build, V05 MZX structure, V06 ABI, V07 exports, V08 checksums,
V09 unit tests, V10 integration tests, V11 compatibility, V12
security, V13 architecture, V14 reproducibility, V15 installation
test (temp-scope install + real import) and V16 final artifact.

## Try it locally

```sh
# source package (full API, 71 functions), project-local install
mkdir -p /tmp/seinc-consumer && cd /tmp/seinc-consumer
mz i <abs path to the Seinc checkout>
cat > demo.mz <<'EOF'
import Seinc
echo(Seinc.momentum(4, 6))
echo(Seinc.magnitude2(3, 4))
EOF
mz run demo.mz
```

The manifest declares `[release] install = "source"`, so a plain
install always yields the portable full-API source package. The
binary MZX core (8 native exports) installs from a GitHub release of
this repository (`mz i github:mozhi-cb/Seinc@v0.1.0` — the release
flow stages the platform artifact from `[release.platforms]`) and is
verified with `mz pkg verify` / `mz pkg inspect` (a loose `.mzx` file
is not an install form).

## Release

```sh
scripts/release.sh --dry-run                 # verify + stage the bundle
scripts/release.sh --repo mozhi-cb/Seinc     # GitHub release + registry POST
```

`mz pkg publish` runs the full verification pipeline first (a failed
mandatory check blocks the release), writes `build/publish/`
(registry-entry.json in the MZLib schema, checksums, verify report,
artifact), creates the GitHub release with assets (token via the
standard MOZHI_GH_TOKEN/GITHUB_TOKEN/GH_TOKEN chain, never echoed)
and POSTs the registry entry to the MZLib API. While the hosted
registry has no publish endpoint, the result is reported as staged —
never as published (exit 0 requires release + registry acceptance).

Platform artifacts are produced by `.github/workflows/release.yml` on
version tags: native runners for linux-x86_64, linux-aarch64 and
darwin-arm64 (each runs the full verify pipeline); android-aarch64
when an NDK is present (container-verified, import-tested on-target);
windows PE payloads are not packaged by the current runtime
(documented gap).

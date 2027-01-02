# Seinc

**Blood-powered physics library for the Mozhi package ecosystem.**

Seinc compiles its canonical Blood sources into native MZX library
containers and ships them through the existing Mozhi package systems:

```
Blood source -> Blood compiler -> native library -> Mozhi ABI adapter
            -> MZX package -> MZLib registry -> mz pkg install -> app
```

```
import Seinc
echo(Seinc.momentum(4, 6))       # 24
echo(Seinc.magnitude2(3, 4))     # 5.0
echo(Seinc.speed_of_light())     # 299792458.0
```

## Install

```sh
# source package (full API, pure Mozhi, every platform)
mz i github:mozhi-cb/Seinc

# binary MZX core (8 native exports) from a release
mz i github:mozhi-cb/Seinc@v0.1.0
```

The manifest declares `[release] install = "source"`: a plain install
always yields the portable source package; released binary artifacts
are staged per platform by the release flow.

## Layout

```text
Seinc/
├── mozhi.toml          # Mozhi package manifest (packager/verifier/publish)
├── package.blood       # Blood package manifest (canonical sources)
├── src/                # Blood sources: physics, math, simulation, bindings
├── mozhi/              # Mozhi binding layer: exports, types, the .mz port
├── tests/              # Blood test suites + Mozhi unit/integration tests
├── build/              # adapter (C + Blood-side specs), targets, build outputs
├── scripts/            # build.sh, build_native.sh, test.sh, verify.sh, release.sh
├── docs/               # architecture, ABI, backend, format, integration, API, build
├── .github/workflows/  # test.yml, build.yml, verify.yml, release.yml
└── dist/               # release artifacts (built, never committed)
```

The `mz/` directory is the preserved Mozhi package scaffold from the
previous iteration of this repository (kept untouched for
compatibility; the maintained package is the root manifest).

## Status (honest)

| Stage | State |
|---|---|
| Blood source tree (canonical) | complete, 17 modules — compiles when a Blood toolchain exists (none is published yet; see docs/BLOOD_BACKEND.md) |
| ABI adapter (MZX ABI v1) | implemented in C, compiled, packaged, verified, imported |
| MZX packaging + verification | working through the existing packager/verifier (V01..V16) |
| Source package (full API) | working on any Mozhi 3.20.x runtime |
| MZLib distribution | publish bundle + GitHub release; registry POST staged until the registry ships a publish endpoint |

See docs/ARCHITECTURE.md for the layer map and docs/BUILD.md for the
exact commands.

## License

MIT — see LICENSE.

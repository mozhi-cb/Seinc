# Changelog

All notable changes to Seinc are documented here. Versions follow
semantic versioning.

## 0.1.0 — unreleased (feature branch feat/blood-mzx-integration)

### Restored

- Blood package manifest `package.blood` and the physics test suite
  `tests/physics_tests.blood`, recovered verbatim from the original
  Blood science package (commits bb007f8/601be3e/10783d6/cd525a2)
  that the `mz` scaffold iteration had replaced.

### Blood sources (canonical)

- `src/physics/` — mechanics, motion, momentum, force, energy,
  collision, gravity, friction, rotation (the eight recovered formulas
  preserved exactly, reorganized per-module under `seinc.physics`).
- `src/math/` — scalar helpers, 2-D vector components, 2-x-2 / 3-x-3
  determinants and traces, SI constants.
- `src/simulation/` — Euler solver steps, point particle, two-body
  state, world aggregates.
- `src/bindings/` — the MZX export surface, the Mozhi integration
  surface and the type map.

### Mozhi layer

- `mozhi/exports.mz` — public API surface (71 exported functions)
  with package-root-relative imports for installed-package and
  repo-root test flows.
- `mozhi/src/physics.mz`, `math.mz`, `simulation.mz` — the Mozhi port
  (formula parity with the Blood sources, plus runtime guards,
  array aggregates, sqrt/abs conveniences).
- `mozhi/types.mz` — 2-D vector values (`[x, y]`).
- `mozhi/examples/basic.mz` — runnable example.

### ABI adapter + packaging

- `build/adapter/adapter.c` (+ vendored `mzx_abi_v1.h`, `adapter.h`)
  — real MZX ABI v1 implementation: descriptor identity, 8-export
  table, INT coercion, MZ_VALUE_ERROR propagation, ownership bridge.
- `build/adapter/abi.blood`, `type_mapping.blood`,
  `memory_bridge.blood` — Blood-side adapter specs.
- `build/targets/` — linux, android, macos, windows target configs.
- Manifest `mozhi.toml` with `[build] build_command`, `[mzx]`,
  `[mzx.exports]`, `[release.platforms]`, `[targets]`, `[registry]`.

### Tooling + CI

- `scripts/build_native.sh` (fail-closed backend policy), `build.sh`,
  `test.sh`, `verify.sh`, `release.sh`.
- Workflows: test.yml, build.yml, verify.yml, release.yml (Mozhi
  built from the stable v3.20.0 tag; only real toolchains build;
  skips are reported as skips).

### Known limitations

- Blood compilation requires an external toolchain that has not been
  published (documented, fail-closed).
- MZX payload validation accepts ELF/Mach-O only — Windows PE not
  packagable on the current runtime.
- Hosted MZLib registry has no publish endpoint — publishes are
  staged, never silently reported as published.

# Seinc Architecture

Seinc is a physics library that reaches Mozhi applications as a
distributable MZX package through the existing package systems. This
document describes the architecture as it IS implemented in this
repository — including the stages that are wired but blocked on an
external dependency.

## Pipeline

```
Seinc Blood source            (src/**/*.blood, package.blood — canonical)
       |
Blood Compiler                (pre-alpha, external, NOT bundled here)
       |
Native Library                (build/Seinc.so — MZX ABI v1 payload)
       |
Mozhi ABI Adapter             (build/adapter/ — export table, type
       |                       mapping, ownership bridge)
       |
MZX Package                   (`mz pkg build --format mzx`)
       |
MZLib Registry                (GitHub-hosted catalog; staged publish)
       |
mz pkg install                (binary .mzx or source install)
       |
Mozhi Application             (`import Seinc`)
```

## Layers and what runs today

### 1. Blood source tree (canonical, blocked on toolchain)

`src/` holds the canonical Blood implementation: `seinc.physics`
(nine module files), `seinc.math` (scalar/vector/matrix/constants),
`seinc.simulation` (particle/body/world/solver) and `seinc.bindings`
(the MZX export surface). `package.blood` is the Blood package
manifest, recovered from the original Seinc history (commit bb007f8).

**Blocked:** no Blood compiler exists in any inspected repository
(mozhi-cb/*, crossberry-in/*) and no toolchain is published anywhere
the ecosystem documents. The pre-alpha toolchain documents
`blood test`, `blood check`, `blood lint` but ships no native build
backend this repository could invoke. Per the integration rules this
capability gap is documented, not faked: `scripts/build_native.sh`
invokes the real compiler when one is on PATH and fails closed
otherwise. See docs/BLOOD_BACKEND.md.

### 2. ABI adapter (real, compiles today)

`build/adapter/adapter.c` implements the MZX library module ABI
version 1 (vendored in `build/adapter/mzx_abi_v1.h`): the required
`mz_module_init` / `mz_value_free` pair, the eight-entry export table,
type mapping (f64 <-> MZ_VALUE_FLOAT with MZ_VALUE_INT coercion),
error propagation (zero divisors and invalid arguments become
MZ_VALUE_ERROR, never fabricated numbers) and the ownership bridge
(runtime-owned arguments, module-owned returns). The Blood-side view
of the same contract lives in `build/adapter/abi.blood`,
`type_mapping.blood` and `memory_bridge.blood`; when the Blood
compiler gains a native backend its output must satisfy exactly this
contract. See docs/ABI.md.

### 3. MZX packaging (real)

`mz pkg build --format mzx` compiles the payload through the manifest
`[build] build_command` (single-command build — the existing Mozhi
package-manager extension point; the Mozhi core is NOT modified),
wraps the resulting `build/Seinc.so` into an MZXL v1 container with
the declared export table, platform stamp and integrity checks, and
re-verifies the container it wrote. `[release.platforms]` maps every
platform triple to its artifact name. See docs/MZX_FORMAT.md.

### 4. Source package surface (real, runs everywhere)

`mozhi/` is the Mozhi binding layer: `mozhi/exports.mz` re-exports the
full physics/math/simulation/vector API from the implementation
modules in `mozhi/src/*.mz` (the Mozhi port of the Blood formulas).
Installed as a source package it runs on every Mozhi runtime with no
native bits, and it is the path that makes Seinc usable today.
Formula parity with the Blood sources is exact and asserted by
tests. See docs/MOZHI_INTEGRATION.md.

### 5. Distribution (real)

Two install paths, both existing systems:

- source: `mz i github:mozhi-cb/Seinc` (or a local path) — installs
  the package into `./.pkg/Seinc` and registers it in `pkg.json`;
- binary: `mz pkg install Seinc-0.1.0-<platform>.mzx` — verifies the
  container (integrity, ABI, platform stamp, sha256 sidecar) before
  it lands in `.pkg/`.

Publishing runs through `mz pkg publish` (the tera pipeline): full
verification, publish bundle (registry-entry.json in the MZLib
package schema, checksums, verify report, artifact), optional GitHub
release, and the registry metadata POST. The hosted MZLib registry
(mzlib.vercel.app, dataMode github) has no publish endpoint — the
client reports such a publish as staged rather than pretending it
succeeded. See docs/BUILD.md and docs/tera notes in the mozhi repo.

## Design rules honored

- The Mozhi repository is consumed at its stable v3.20.0 tag and is
  not modified: the integration uses only existing interfaces
  (manifest fields the parser already supports, `[build]
  build_command`, `[mzx]`/`[mzx.exports]`, MZX container, verify
  pipeline, publish pipeline, import resolver).
- The native implementation lives entirely inside the Seinc tree
  (`build/adapter/`), outside the Mozhi core source tree.
- Nothing replaces the existing package manager, the MZX format, the
  ABI or the MZLib registry; everything extends them through their
  documented surfaces.
- Backward compatibility: the source package works on any 3.20.x
  runtime; the MZX path is additive (pure-source consumers never load
  native code).

## Known limitations (honest)

1. Blood compilation is blocked until a Blood toolchain with a native
   backend is published; until then `--backend blood` fails closed.
2. The MZX packager validates ELF/Mach-O payload magic only — Windows
   PE payloads cannot be packaged on this runtime version
   (docs/MZX_FORMAT.md).
3. The hosted MZLib registry has no publish endpoint; publishes are
   reported as staged (exit code 2), never as published, until the
   registry accepts metadata.
4. Cross-stamped artifacts (android-aarch64, cross linux builds) are
   container-verified but their runtime import test must happen on
   the target platform.

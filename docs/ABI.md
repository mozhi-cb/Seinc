# ABI — Seinc and the MZX Library Module ABI (v1)

## The contract

The Mozhi runtime loads binary MZX library containers by
`dlopen`-ing their payload and resolving three C symbols (the v1
contract of `interpreter/include/mzx_abi.h` in the Mozhi repository,
frozen at version 1):

| Symbol | Role |
|---|---|
| `mz_module_init()` | returns a static `mz_module_desc` describing the module and its exports |
| `mz_value_free(mz_value*)` | frees a value tree the module allocated (its own return values) |
| `mz_module_shutdown()` | optional, called once at process exit |

Descriptor identity is checked at import: `desc.name` must equal the
container metadata name (the `[package]` name), ABI mismatch is
PKG013, platform stamp mismatch is PKG012. The authoritative export
table at import time comes from `mz_module_init`, not from the
container metadata.

Seinc vendors a minimal self-contained copy of the v1 surface in
`build/adapter/mzx_abi_v1.h` so the adapter builds without a Mozhi
checkout (keeping the native implementation outside the Mozhi core
tree). v2 (host API, callbacks) is intentionally not used.

## The Seinc adapter (build/adapter/adapter.c)

Real C implementation, compiled by `scripts/build_native.sh` (adapter
backend) or by the Blood native backend once one exists. Contents:

- **Export registration** — static descriptor:
  `{"Seinc", "0.1.0", abi 1, 8 exports}` with the table
  `momentum(2), kinetic_energy(2), force(2), work(2), power(2),
  speed(2), acceleration(3), density(2)` — identical to the manifest
  `[mzx.exports]` section (V07 compares them).
- **Type mapping** — `MZ_VALUE_FLOAT` passed through; `MZ_VALUE_INT`
  coerced (`(double)as.i`) because Mozhi numeric literals arrive as
  ints; `MZ_VALUE_NULL/STRING/BOOL/ARRAY/MAP/CALLBACK` rejected with
  an error instead of being silently coerced.
- **Argument validation** — argument count and type are checked per
  call; failures produce `MZ_VALUE_ERROR` with a descriptive message,
  never a fabricated numeric result.
- **Error propagation** — zero divisors (`power`, `speed`,
  `acceleration`, `density`) return `MZ_VALUE_ERROR`; the runtime
  surfaces the message as a normal Mozhi error object.
- **Memory ownership** — arguments are runtime-owned (never freed,
  never retained); return values are module-owned (malloc) and freed
  via `mz_value_free` after the runtime deep-copies them.
  `mz_value_free` handles every v1 node type defensively so a future
  export surface cannot corrupt the heap.
- **Lifetime** — the descriptor is static; no global mutable state;
  `mz_module_shutdown` is empty.
- **Native dependency loading** — self-contained (libc + libm); no
  dlopen of further libraries.

## What a Blood native backend must emit

The same contract (see `build/adapter/abi.blood`): position-
independent shared library exporting `mz_module_init` /
`mz_value_free` with the identical descriptor and export table.
`adapter.c` doubles as the reference implementation and as the test
oracle: container metadata, manifest exports and runtime descriptor
must agree.

## Verification (executed)

- `mz pkg verify build/Seinc-0.1.0-linux-x86_64.mzx` — container
  integrity, format MZXL v1, ABI v1, platform stamp, payload sha256.
- `mz pkg verify --full .` — V06 (ABI level loadable), V07 (container
  exports == manifest exports), V13 (platform stamp vs `[targets]`),
  V15 (temp-scope install + real import of the native module),
  V16 (final artifact re-verification).
- Runtime import: `import Seinc` after a binary install executes the
  adapter and returns exact physics values (tests/integration flow).

# Blood Backend

The Blood backend for Seinc — what is wired, what is blocked, and the
exact policy the build scripts follow.

## What Blood is here

Blood is the source language of Seinc (`src/**/*.blood`,
`package.blood`). The original Seinc package was pure Blood
(recovered from git history: `package.blood`, `physics.blood`,
`physics_tests.blood` plus the README that documents `blood test`,
`blood check`, `blood lint` and describes the toolchain as
pre-alpha).

## The blocked capability (documented, not faked)

**No Blood compiler exists in the ecosystem.** Inspection performed
for this integration:

- every working tree in mozhi-cb/* and crossberry-in/* was searched
  for Blood artifacts — none;
- the mozhi-cb and crossberry-in repository listings contain no
  Blood toolchain repository;
- the recovered Seinc README says "Install Blood using its official
  instructions" but no such instructions exist in any inspected
  repository.

Therefore: **the Blood compiler is an external, not-yet-published
toolchain.** This repository does not implement a fake compiler and
does not simulate compiler output. The pipeline stages that require
compiled Blood are wired and fail closed until the toolchain exists.

## Backend policy (scripts/build_native.sh)

`mz pkg build --format mzx` invokes the manifest `[build]
build_command` = `["sh", "scripts/build_native.sh"]`. The script:

1. **blood backend** — when a real Blood binary is on PATH (or named
   by `SEINC_BLOOD`): runs `blood check`, then `blood build --output
   build/Seinc.so`. The build interface of the pre-alpha toolchain
   may still change; this invocation is the wired-in expectation and
   any Blood rejection is a real, blocking failure (never silently
   swapped for another backend).
2. **adapter backend** — otherwise builds `build/adapter/adapter.c`
   (the C implementation of the MZX ABI adapter contract) with the
   system C compiler. The canonical Blood sources are NOT compiled in
   this mode and the script says so explicitly in its output.
3. **force modes** — `SEINC_FORCE_BACKEND=blood` refuses the adapter
   fallback (used when validating Blood itself);
   `SEINC_FORCE_BACKEND=adapter` skips the Blood probe (used in CI).

Both backends produce `build/Seinc.so` — a real shared library that
must pass the packager's ELF/Mach-O payload validation. An empty or
missing artifact aborts the build.

## Blood-side adapter contract

When the Blood toolchain ships a native backend, its output must
satisfy `build/adapter/abi.blood` (the descriptor identity:
name "Seinc", version "0.1.0", ABI 1, the eight-entry export table),
`build/adapter/type_mapping.blood` (f64 surface, INT coercion, error
mapping) and `build/adapter/memory_bridge.blood` (ownership and
lifetime). `build/adapter/adapter.c` is the reference implementation
of exactly that contract.

## Syntax surface used in the Blood sources

The Blood sources use only constructs attested by the recovered
original files: `namespace` declarations, `pub fn` with typed
parameters and `-> f64` returns, expression bodies, namespace-qualified
calls (`seinc.physics.momentum(...)`) and `test` blocks with `==`
asserts. Constructs that the pre-alpha language may not yet have
(constant declarations, tuples, comparison operators outside test
asserts, loops) are deliberately not used; features needing them live
in the Mozhi port and are listed per-function in docs/MOZHI_INTEGRATION.md.

## Validation commands (when the toolchain exists)

```sh
blood check          # type/shape validation of package.blood + sources
blood lint           # style diagnostics
blood test           # tests/*.blood (9 files, 30+ assertions)
scripts/build.sh --backend blood   # fail-closed native build
```

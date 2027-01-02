# Mozhi Integration

How Seinc integrates with the Mozhi package manager, runtime and
import system — using only existing interfaces.

## Package identity

- Manifest: `mozhi.toml` at the repository root (fields chosen from
  the set the package-manager parser actually reads: `[package]`
  name/version/description/main/type, `[dependencies]`, `[release]`,
  `[release.platforms]`, `[build]`, `[mzx]`, `[mzx.exports]`,
  `[source]`, `[targets]`, `[registry]`).
- Package name `Seinc` (valid per the name rules; imports use
  `import Seinc` — uppercase identifiers are ordinary Mozhi
  identifiers).
- Entry point `mozhi/exports.mz` — the public Mozhi API surface.

## Import resolution mechanics (as implemented by the runtime)

1. A source install copies the repository into `.pkg/Seinc/` and
   registers it in `pkg.json` (local scope) or `~/.mozhi/pkg.json`
   (global scope).
2. `import Seinc` resolves the package, then evaluates its entry with
   the **package root as the import context**, so in-package imports
   are written package-root-relative:
   `import physics from "mozhi/src/physics.mz"`.
3. The entry module uses `pub fn` delegates, so exactly the declared
   API is visible across the package boundary (anything else is
   PKG011 private-symbol access).
4. File imports fall back to the process working directory, so
   `mz test` from the package root works too (tests import
   `../mozhi/exports.mz`).

## Two distribution shapes of the same package

| | source package | binary MZX |
|---|---|---|
| install | `mz i github:mozhi-cb/Seinc` | `mz pkg install Seinc-0.1.0-linux-x86_64.mzx` |
| surface | full API (71 exported functions) | the 8 core physics functions (ABI v1 scalar surface) |
| runtime needs | none (pure Mozhi) | native execution (ELF/Mach-O host) |
| verification | `mz pkg verify --full` (source checks) | container verify + V06/V07/V15/V16 |

Both install under the name `Seinc`; installing one replaces the
other in the same scope (standard package-manager semantics).

## Type mapping (Blood formula <-> Mozhi API)

| Blood | Mozhi | Notes |
|---|---|---|
| `f64` scalar args/results | numbers | identical formulas |
| zero-divisor contract (caller responsibility) | `assert(x != 0, "...")` runtime errors | stronger in the port |
| constants as `pub fn` returning values | same | pre-alpha Blood has no constant surface |
| vectors as component scalars | `[x, y]` array helpers (`mozhi/types.mz`) | richer type surface on the Mozhi side |
| two-body aggregates | array aggregates (`total_momentum(masses, velocities)`) | array support exists in Mozhi |

Mozhi-specific implementation notes (discovered while porting):

- the lexer has **no scientific-notation literals** (`6.674e-11`
  lexes as `6.674` followed by an identifier) — CODATA constants are
  written as plain decimal literals;
- `/` truncates on two int operands — division formulas coerce with
  `* 1.0` to preserve f64 semantics;
- `assert_eq` compares arrays by reference — array-returning
  functions are asserted element-wise;
- float tests use same-tree expressions (identical computation =>
  bit-exact IEEE-754 equality) or the package's own `approx_eq`.

## What the Mozhi repository did NOT get

No changes. The integration is built entirely on existing surfaces:
the manifest parser's fields, the `[build] build_command`
single-command build, the MZX container/packager/verifier, the verify
pipeline, the publish pipeline, the install/import resolver and the
MZLib registry schema. Keeping Mozhi at its stable baseline is an
explicit design rule of this project.

# Seinc

Seinc is a small, dependency-free scientific formula library written in **Blood**.

The first package is a physics module with common SI-unit equations. It is intentionally pure Blood: no C/Rust implementation, no FFI, and no runtime capabilities.

## Package layout

```text
Seinc/
├── package.blood
├── physics.blood
├── physics_tests.blood
└── README.md
```

## Physics formulas

Import/use the `seinc.physics` namespace.

| Function | Formula | Result |
|---|---|---|
| `momentum(mass_kg, velocity_m_s)` | `p = m × v` | kg·m/s |
| `kinetic_energy(mass_kg, velocity_m_s)` | `E = ½mv²` | joules |
| `force(mass_kg, acceleration_m_s2)` | `F = ma` | newtons |
| `work(force_n, displacement_m)` | `W = Fd` | joules |
| `power(work_j, time_s)` | `P = W/t` | watts |
| `speed(distance_m, time_s)` | `v = d/t` | m/s |
| `acceleration(initial_velocity_m_s, final_velocity_m_s, time_s)` | `a = Δv/t` | m/s² |
| `density(mass_kg, volume_m3)` | `ρ = m/V` | kg/m³ |

All functions use SI units. The caller must pass non-zero time to `power`, `speed`, and `acceleration`, and non-zero volume to `density`.

## Example

```blood
namespace seinc.example

pub fn main() -> u8 {
    let p = seinc.physics.momentum(4.0, 6.0)
    assert p == 24.0
    0
}
```

## Validate with Blood

Install Blood using its official instructions, then run from this repository:

```sh
blood test
blood check
blood lint
```

Blood is pre-alpha and its language/toolchain may change. Use a matching installed Blood toolchain when validating this package.

## Status

Initial experimental package. The API is small and may grow with additional science modules (mechanics, energy, waves, electricity, and unit conversions). No stable release is claimed yet.

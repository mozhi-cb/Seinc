# Seinc API

All functions are exported by the source package under `import Seinc`.
The binary MZX surface is the eight core physics functions (marked
with `*`). SI units everywhere: metres, kilograms, seconds, newtons,
joules, pascals.

## Core physics (recovered from the original Blood implementation)

| Function | Formula | Example (result) |
|---|---|---|
| `momentum(m, v)` * | `p = m·v` | momentum(4, 6) = 24 |
| `kinetic_energy(m, v)` * | `E_k = ½mv²` | kinetic_energy(2, 3) = 9.0 |
| `force(m, a)` * | `F = ma` | force(5, 2) = 10 |
| `work(F, d)` * | `W = F·d` | work(8, 3) = 24 |
| `power(W, t)` * | `P = W/t` | power(100, 5) = 20 |
| `speed(d, t)` * | `v = d/t` | speed(100, 20) = 5 |
| `acceleration(v₀, v₁, t)` * | `a = Δv/t` | acceleration(2, 10, 4) = 2 |
| `density(m, V)` * | `ρ = m/V` | density(12, 3) = 4 |

Division functions raise a Mozhi error on zero divisors.

## Mechanics

| Function | Formula | Example |
|---|---|---|
| `impulse(F, t)` | `J = F·Δt` | impulse(10, 3) = 30 |
| `pressure(F, A)` | `P = F/A` | pressure(500, 2) = 250 |
| `hooke_force(k, x)` | `F = k·x` | hooke_force(200, 0.05) = 10 |

## Motion

| Function | Formula | Example |
|---|---|---|
| `displacement(v₀, a, t)` | `s = v₀t + ½at²` | displacement(5, 2, 3) = 24 |
| `final_velocity(v₀, a, t)` | `v = v₀ + at` | final_velocity(5, 2, 3) = 11 |

## Momentum, energy, gravity, friction, rotation

| Function | Formula | Example |
|---|---|---|
| `total_momentum_1d(m₁, v₁, m₂, v₂)` | `p = m₁v₁ + m₂v₂` | (3, 4, 5, -2) = 2 |
| `potential_energy(m, g, h)` | `E_p = mgh` | potential_energy(2, 9.80665, 5) = 98.0665 |
| `mechanical_energy(E_k, E_p)` | `E = E_k + E_p` | mechanical_energy(9, 98.0665) = 107.0665 |
| `weight(m, g)` | `W = m·g` | weight(10, 9.80665) = 98.0665 |
| `gravitational_force(m₁, m₂, r)` | `F = G·m₁m₂/r²` | Earth on 1 kg ≈ 9.8195 N |
| `friction_force(μ, N)` | `F_f = μ·N` | friction_force(0.3, 98.1) = 29.41995 |
| `torque(F, r)` | `τ = F·r` | torque(10, 0.5) = 5 |
| `moment_of_inertia_point(m, r)` | `I = mr²` | (2, 0.5) = 0.5 |
| `angular_momentum(I, ω)` | `L = Iω` | (0.5, 12) = 6 |
| `rotational_kinetic_energy(I, ω)` | `E_rot = ½Iω²` | (0.5, 12) = 36 |

## Collision

| Function | Formula | Example |
|---|---|---|
| `inelastic_final_velocity(m₁, u₁, m₂, u₂)` | `v' = (m₁u₁+m₂u₂)/(m₁+m₂)` | (4, 5, 6, -1) = 1.4 |
| `restitution_separation_speed(e, u₁, u₂)` | `v_sep = e·(u₁-u₂)` | (0.5, 6, 2) = 2 |
| `elastic_final_velocity_1(m₁, m₂, u₁, u₂)` | `v₁' = ((m₁-m₂)u₁+2m₂u₂)/(m₁+m₂)` | (4, 6, 5, 1) = 0.2 |
| `elastic_final_velocity_2(m₁, m₂, u₁, u₂)` | `v₂' = ((m₂-m₁)u₂+2m₁u₁)/(m₁+m₂)` | (4, 6, 5, 1) = 4.2 |

Equal masses swap velocities in a 1-D elastic collision (asserted in
the tests).

## Math

Scalar: `clamp(x, lo, hi)`, `lerp(a, b, t)`, `approx_eq(a, b, tol)`,
`squared_distance(a, b)`.
2-D components: `dot2`, `cross2`, `magnitude2`, `magnitude_squared2`,
`distance2`, `distance_squared2`.
Matrices (row-major): `det2`, `trace2`, `det3`, `trace3`.
Constants (SI defining constants exact; CODATA 2018 for G):
`speed_of_light()` = 299792458, `gravitational_acceleration()` =
9.80665, `gravitational_constant()` = 6.674e-11, `planck_constant()`
= 6.62607015e-34, `avogadro_constant()` = 6.02214076e23,
`gas_constant()` = 8.314462618.

## Simulation

Solver: `euler_position(x, v, dt)`, `euler_velocity(v, a, dt)`,
`semi_implicit_position(x, v_new, dt)`,
`semi_implicit_euler(x, v, a, dt)` (returns `[x_new, v_new]`).
Particle: `particle_acceleration(F, m)`, `particle_momentum(m, v)`,
`particle_kinetic_energy(m, v)`.
Bodies: `total_mass(m₁, m₂)`, `center_of_mass_2(m₁, x₁, m₂, x₂)`,
`center_of_mass(masses, positions)`.
World: `total_kinetic_energy_2`, `total_momentum_2`,
`total_kinetic_energy(masses, velocities)`,
`total_momentum(masses, velocities)`, `mean_speed(distances, durations)`.

## Vector values (mozhi/types.mz)

`vec2(x, y)`, `vec2_add`, `vec2_sub`, `vec2_scale`, `vec2_magnitude`,
`vec2_normalize`, `vec2_dot`, `vec2_cross`, `vec2_distance`,
`vec2_rotate(a, angle_rad)` — 2-D vectors as `[x, y]` arrays.

## Errors

Zero divisors, empty arrays, mismatched array lengths and the zero
vector (in `vec2_normalize`) raise Mozhi runtime errors with
descriptive messages. Wrong argument types at the native ABI surface
become `MZ_VALUE_ERROR` and surface as ordinary Mozhi errors.

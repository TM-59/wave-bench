# Theory handbook

Why the program is correct, from the repository alone: every law, theorem and numerical rule the code relies on, each stated in Markdown **with a figure**, the place in the code that implements it, and the test that checks it against theory within a stated tolerance.

- Conventions: angles from the normal, radians in the code and degrees in the figures; $n$ is the refractive index; media are uniform, isotropic and lossless.
- Figures and the numbers quoted in the text are produced by the code itself: `make theory-figs` rewrites [figures/](figures/) and [figures/values.md](figures/values.md).
- `make theory-check` fails when a statement has no figure, a link or figure is broken, a referenced function or test no longer exists, or a public function is missing from the tables below.

## Pages

1. [Snell's law and total internal reflection](01-refraction.md) — Fermat's principle, the vector form, the critical angle, the Fresnel equations, layered media
2. [The thin lens](02-thin-lens.md) — image position and focal length, magnification, spherical aberration
3. [The RLC circuit](03-rlc.md) — steady oscillation, resonance and quality factor, ringing down
4. [Faraday induction](04-induction.md) — EMF and change of flux, the pulse of a passing magnet, magnetic braking
5. [A charged particle in E and B fields](05-charged-particle.md) — cyclotron circle, drift in crossed fields, drift in a field with a gradient
6. [Standing waves and beats](06-standing-waves.md) — modes of a string, the plucked string, beats

## How the pieces depend on each other

```mermaid
flowchart TD
    S01["S01 Snell's law from Fermat's principle"] --> S02["S02 vector form of refraction"]
    S01 --> S03["S03 critical angle, total internal reflection"]
    S02 --> S03
    S01 --> S04["S04 Fresnel equations, Brewster angle"]
    S03 --> S04
    S02 --> S05["S05 layered media keep n sin θ"]
    S03 --> S05
    S02 --> S06["S06 thin lens: 1/s + 1/s' = 1/f"]
    S05 --> S07["S07 magnification -s'/s"]
    S06 --> S07
    S06 --> S08["S08 spherical aberration grows as h^2"]
    S09["S09 RLC circuit: steady oscillation V / Z"] --> S10["S10 resonance at 1/sqrt(LC), width R/L"]
    S10 -. "width = 2 x decay rate" .- S11["S11 ringing down"]
    S12["S12 Faraday: EMF = -dflux/dt"] --> S13["S13 pulse of a passing magnet"]
    S12 --> S14["S14 magnetic braking in a tube"]
    S15["S15 cyclotron circle r = mv/qB"] --> S16["S16 drift E x B / B^2"]
    S15 --> S17["S17 gradient drift v r / 2l"]
    S16 --> S17
    S18["S18 modes f_n = n v / 2L"] --> S19["S19 plucked string: sum of modes"]
    S18 --> S20["S20 beats: 1 / difference of f"]
```

## Coverage: statement → page → figure → code → test

| ID | Statement | Page | Figure | Code | Test |
|---|---|---|---|---|---|
| S01 | Snell's law $n_1\sin\theta_1 = n_2\sin\theta_2$ is the least optical path (Fermat) | [1](01-refraction.md) | `figures/fermat.svg` | `src/refraction.c#snell_angle`, `src/refraction.c#optical_path`, `src/refraction.c#fermat_crossing` | `tests/test_refraction.c#test_fermat_path_obeys_snell` |
| S02 | Vector form $\hat t = \eta\hat d + (\eta\cos\theta_1 - \cos\theta_2)\hat n$ | [1](01-refraction.md) | `figures/refraction.svg` | `src/refraction.c#refract_vector` | `tests/test_refraction.c#test_vector_refraction_matches_snell` |
| S03 | Critical angle $\theta_c = \arcsin(n_2/n_1)$ and total internal reflection | [1](01-refraction.md) | `figures/rays.svg` | `src/refraction.c#critical_angle`, `src/refraction.c#refract_vector` | `tests/test_refraction.c#test_total_internal_reflection_beyond_critical_angle` |
| S04 | Fresnel reflectance and transmittance, $R + T = 1$, Brewster's angle | [1](01-refraction.md) | `figures/fresnel.svg` | `src/refraction.c#fresnel`, `src/refraction.c#brewster_angle` | `tests/test_refraction.c#test_fresnel_energy_and_limits` |
| S05 | Layered media keep $n\sin\theta$; slab shift; reflection at a layer | [1](01-refraction.md) | `figures/layers.svg` | `src/refraction.c#trace_layers` | `tests/test_refraction.c#test_layered_ray_keeps_invariant` |
| S06 | $1/s + 1/s' = 1/f$ with $1/f = (n - 1)(1/r_1 - 1/r_2)$, from rays traced by Snell's law | [2](02-thin-lens.md) | `figures/lens-rays.svg`, `figures/lens-image.svg` | `src/lens.c#lens_trace`, `src/lens.c#lens_image`, `src/lens.c#lens_focus`, `src/lens.c#lens_focal_length`, `src/lens.c#lens_image_distance` | `tests/test_lens.c#test_lens_image_position` |
| S07 | The magnification is $-s'/s$; the ray through the middle goes straight on | [2](02-thin-lens.md) | `figures/lens-magnification.svg` | `src/lens.c#lens_magnification` | `tests/test_lens.c#test_lens_magnification`, `tests/test_lens.c#test_lens_central_ray` |
| S08 | Rays at the height $h$ miss the image by an amount $\propto h^2$ that depends on shape and position | [2](02-thin-lens.md) | `figures/lens-aberration.svg`, `figures/lens-aperture.svg` | `src/lens.c#lens_aberration`, `src/lens.c#lens_best_shape` | `tests/test_lens.c#test_lens_spherical_aberration`, `tests/test_lens.c#test_lens_best_shape` |
| S09 | The current in a driven RLC circuit is $V_0/\sqrt{R^2 + X^2}$ and lags by $\arctan(X/R)$ | [3](03-rlc.md) | `figures/rlc-phase.svg` | `src/rlc.c#rlc_rhs`, `src/rlc.c#rlc_measure`, `src/rlc.c#rlc_current`, `src/rlc.c#rlc_phase`, `src/ode.c#ode_rk4` | `tests/test_rlc.c#test_rk4_order`, `tests/test_rlc.c#test_rlc_steady_state` |
| S10 | It is largest at $1/\sqrt{LC}$, with the width $R/L$ at half power | [3](03-rlc.md) | `figures/rlc-resonance.svg` | `src/rlc.c#rlc_resonance`, `src/rlc.c#rlc_quality`, `src/rlc.c#rlc_measured_peak`, `src/rlc.c#rlc_measured_half_power` | `tests/test_rlc.c#test_rlc_resonance_frequency`, `tests/test_rlc.c#test_rlc_width`, `tests/test_rlc.c#test_rlc_capacitor_peak` |
| S11 | Without a source the oscillation decays at the rate $R/2L$ | [3](03-rlc.md) | `figures/rlc-ringing.svg` | `src/rlc.c#rlc_ring_down` | `tests/test_rlc.c#test_rlc_ring_down` |
| S12 | The EMF around a ring is the change of the flux through it, and the force on the charges of a moving ring | [4](04-induction.md) | `figures/induction-flux.svg` | `src/induction.c#dipole_field`, `src/induction.c#coil_flux`, `src/induction.c#coil_emf`, `src/induction.c#coil_motional_emf`, `src/induction.c#axial_flux`, `src/induction.c#axial_emf` | `tests/test_induction.c#test_dipole_field`, `tests/test_induction.c#test_flux_through_a_coil`, `tests/test_induction.c#test_emf_is_the_change_of_flux` |
| S13 | A passing magnet makes two pulses with peaks at $\pm a/2$ and an area that does not depend on the speed | [4](04-induction.md) | `figures/induction-pulse.svg` | `src/induction.c#coil_emf` | `tests/test_induction.c#test_emf_pulse` |
| S14 | A conducting tube brakes a falling magnet with $\frac{45}{1024}\mu_0^2m^2\sigma w/a^4$ times its speed | [4](04-induction.md) | `figures/induction-fall.svg`, `figures/induction-rings.svg` | `src/induction.c#brake_coefficient`, `src/induction.c#brake_terminal_speed`, `src/induction.c#brake_fall` | `tests/test_induction.c#test_magnetic_braking` |
| S15 | Across a magnetic field a charge runs on a circle of radius $mv/\lvert q\rvert B$ with the period $2\pi m/\lvert q\rvert B$ | [5](05-charged-particle.md) | `figures/particle-circles.svg`, `figures/particle-steps.svg` | `src/particle.c#boris_start`, `src/particle.c#boris_step`, `src/particle.c#measured_circle`, `src/particle.c#cyclotron_radius`, `src/particle.c#cyclotron_frequency` | `tests/test_particle.c#test_cyclotron_circle`, `tests/test_particle.c#test_boris_error`, `tests/test_particle.c#test_speed_is_constant` |
| S16 | Crossed fields move every charge with $\mathbf E\times\mathbf B/B^2$ | [5](05-charged-particle.md) | `figures/particle-drift.svg` | `src/particle.c#measured_drift`, `src/particle.c#exb_drift` | `tests/test_particle.c#test_exb_drift`, `tests/test_particle.c#test_velocity_filter`, `tests/test_particle.c#test_acceleration_along_b` |
| S17 | In a field that grows over the length $\ell$ the circle drifts with $vr/2\ell$, opposite for opposite charges | [5](05-charged-particle.md) | `figures/particle-gradient.svg` | `src/particle.c#gradient_drift`, `src/particle.c#measured_gradient_drift` | `tests/test_particle.c#test_gradient_drift` |
| S18 | A string with fixed ends has the frequencies $nv/2L$ and nodes at the multiples of $L/n$ | [6](06-standing-waves.md) | `figures/strings-modes.svg`, `figures/strings-dispersion.svg` | `src/strings.c#string_start`, `src/strings.c#string_step`, `src/strings.c#measured_mode_frequency`, `src/strings.c#string_speed`, `src/strings.c#string_mode_frequency`, `src/strings.c#string_lattice_frequency` | `tests/test_strings.c#test_mode_frequencies`, `tests/test_strings.c#test_lattice_dispersion`, `tests/test_strings.c#test_nodes` |
| S19 | A plucked string repeats after $2L/v$ and contains mode $n$ with $2h\sin(n\pi a)/n^2\pi^2a(1 - a)$ | [6](06-standing-waves.md) | `figures/strings-pluck.svg`, `figures/strings-spectrum.svg` | `src/strings.c#pluck_amplitude`, `src/strings.c#measured_pluck_amplitude` | `tests/test_strings.c#test_shape_returns`, `tests/test_strings.c#test_pluck_spectrum` |
| S20 | Two tones beat with the period $1/\lvert f_1 - f_2\rvert$ | [6](06-standing-waves.md) | `figures/strings-beats.svg` | `src/strings.c#beat_period`, `src/strings.c#measured_beat_period` | `tests/test_strings.c#test_beat_period` |

## Checks and tolerances

| Test | What is compared | Tolerance |
|---|---|---|
| `test_fermat_path_obeys_snell` | crossing that minimises the optical path, four index pairs: $n_1\sin\theta_1 - n_2\sin\theta_2$, and $\theta_2$ against `snell_angle` | 1e-7; 1e-6 rad |
| `test_vector_refraction_matches_snell` | vector tracer, $\theta_1 = 0$–89°, four index pairs: length and angle of $\hat t$ against Snell's law | 1e-14; 1e-12 rad |
| `test_total_internal_reflection_beyond_critical_angle` | glass → air $\theta_c$ against 41.8103149°; transmitted just below, reflected just above; reflection angle | 1e-9 rad; 1e-12 rad |
| `test_fresnel_energy_and_limits` | $R + T$ against 1; normal incidence against $((n_1 - n_2)/(n_1 + n_2))^2$; $R_p$ at Brewster's angle; $R$ beyond $\theta_c$ | 1e-12; 1e-12; 1e-20; exact |
| `test_layered_ray_keeps_invariant` | $n_k\sin\theta_k$ along the ray, exit angle, slab shift against $h\sin(\theta_0 - \theta_1)/\cos\theta_1$, return angle after reflection | 1e-12 |
| `test_lens_image_position` | four lenses, five object distances: crossing of traced rays at $h = 0.0002f$ against $s'$ | 1e-5 (relative) |
| `test_lens_magnification` | the same with an object point $0.0002f$ beside the axis: height of the image against $-s'/s$ | 1e-5 (relative) |
| `test_lens_central_ray` | direction of the ray through the middle, 0.1 rad | 1e-12 |
| `test_lens_spherical_aberration` | three shapes, three object distances, $h = f/100$: traced $1/s'_h - 1/s'_0$ against the third-order formula | 1 % |
| `test_lens_best_shape` | shape factor with the least traced error for parallel light against 0.714 | 1 % |
| `test_rk4_order` | one period of an undamped oscillator with 100 and 200 steps: observed order against 4 | 5 % |
| `test_rlc_steady_state` | $Q$ = 50, 10, 2 and $\omega/\omega_0$ from 0.5 to 2: current, capacitor voltage; phase; mean power | 1e-5 (relative); 1e-5 rad; 2e-5 (relative) |
| `test_rlc_resonance_frequency` | frequency of the largest measured current against $1/\sqrt{LC}$ | 1e-6 (relative) |
| `test_rlc_width` | measured width at half power against $R/L$ and $\omega_0/\Delta\omega$ against $Q$; geometric mean against $\omega_0$ | 1e-4; 1e-5 (relative) |
| `test_rlc_capacitor_peak` | peak of the capacitor voltage against $\omega_0\sqrt{1 - 1/2Q^2}$; its value at $\omega_0$ against $QV_0$ | 1e-6; 1e-5 (relative) |
| `test_rlc_ring_down` | five free periods: frequency against $\omega_d$, decay rate against $R/2L$ | 1e-6 (relative) |
| `test_dipole_field` | field on the axis and beside it | 1e-12 (relative) |
| `test_flux_through_a_coil` | five positions on the axis: flux through a hemisphere against the formula | 1e-9 (relative) |
| `test_emf_is_the_change_of_flux` | on the axis, beside it, tilted on a slanting path: $-\mathrm d\Phi/\mathrm dt$ against the line integral of the force | 1e-7 (relative) |
| `test_emf_pulse` | 0.5 and 4 m/s: peak height; its place; area of a pulse against the flux; whole area | 1e-4; one step; 1e-6; 1e-6 |
| `test_magnetic_braking` | sum over rings against $k$; speed after 1, 2, 20 time constants; energy balance | 1e-5; 1e-5; 1e-6 (relative) |
| `test_cyclotron_circle` | electron, proton, alpha particle, two fields and speeds, 1000 steps per turn: radius and period | 1e-5 (relative) |
| `test_boris_error` | 10, 40, 160 steps per turn: radius and period against the known error of the method | 1e-11 (relative) |
| `test_speed_is_constant` | $10^5$ long steps in a field that varies: speed; way along the field | 1e-12 (relative) |
| `test_exb_drift` | three particles, two initial velocities, oblique fields: mean velocity over 50 turns | 1e-9 (relative) |
| `test_velocity_filter` | proton at $E/B$: distance from the line; 1 % faster: $2\Delta v/\omega$ | 1e-12; 1e-5 (relative) |
| `test_acceleration_along_b` | way along parallel fields against $v_0t + \tfrac12(qE/m)t^2$ | 1e-12 (relative) |
| `test_gradient_drift` | three particles, $r/\ell = 0.01$: drift against $vr/2\ell$, with its sign | 1e-3 (relative) |
| `test_mode_frequencies` | modes 1 to 5, 200 segments: measured frequency against $nv/2L$ at the Courant numbers 0.9 and 1 | 1e-4; 1e-7 (relative) |
| `test_lattice_dispersion` | mode 3 on 10, 20, 40 segments: frequency against the known error of the points | 1e-5 (relative) |
| `test_nodes` | mode 3: largest motion of the nodes in 5000 steps; of an antinode | 1e-11; 1e-3 |
| `test_shape_returns` | plucked string after $L/v$ and $2L/v$ against the first shape | 1e-12 |
| `test_pluck_spectrum` | plucked at 1/4: modes 1 to 10 against the formula; the missing modes 4 and 8 | 1e-3 (relative); 1e-10 |
| `test_beat_period` | tensions 1, 3, 10 % apart: ten beats against $1/\lvert f_1 - f_2\rvert$ | 2e-3 (relative) |

## Public functions that state no law

These are plumbing; they appear here so that the check can tell "not a law" from "forgotten".

| Function | What it is |
|---|---|
| `src/refraction.c#vec2_angle` | angle of a direction from a given normal, used by the tests and figures |
| `src/svg.c#svg_plot` | writes the line and point charts of this handbook (`make theory-figs`) |

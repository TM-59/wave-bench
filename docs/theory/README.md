# Theory handbook

Why the program is correct, from the repository alone: every law, theorem and numerical rule the code relies on, each stated in Markdown **with a figure**, the place in the code that implements it, and the test that checks it against theory within a stated tolerance.

- Conventions: angles from the normal, radians in the code and degrees in the figures; $n$ is the refractive index; media are uniform, isotropic and lossless.
- Figures and the numbers quoted in the text are produced by the code itself: `make theory-figs` rewrites [figures/](figures/) and [figures/values.md](figures/values.md).
- `make theory-check` fails when a statement has no figure, a link or figure is broken, a referenced function or test no longer exists, or a public function is missing from the tables below.

## Pages

1. [Snell's law and total internal reflection](01-refraction.md) — Fermat's principle, the vector form, the critical angle, the Fresnel equations, layered media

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
```

## Coverage: statement → page → figure → code → test

| ID | Statement | Page | Figure | Code | Test |
|---|---|---|---|---|---|
| S01 | Snell's law $n_1\sin\theta_1 = n_2\sin\theta_2$ is the least optical path (Fermat) | [1](01-refraction.md) | `figures/fermat.svg` | `src/refraction.c#snell_angle`, `src/refraction.c#optical_path`, `src/refraction.c#fermat_crossing` | `tests/test_refraction.c#test_fermat_path_obeys_snell` |
| S02 | Vector form $\hat t = \eta\hat d + (\eta\cos\theta_1 - \cos\theta_2)\hat n$ | [1](01-refraction.md) | `figures/refraction.svg` | `src/refraction.c#refract_vector` | `tests/test_refraction.c#test_vector_refraction_matches_snell` |
| S03 | Critical angle $\theta_c = \arcsin(n_2/n_1)$ and total internal reflection | [1](01-refraction.md) | `figures/rays.svg` | `src/refraction.c#critical_angle`, `src/refraction.c#refract_vector` | `tests/test_refraction.c#test_total_internal_reflection_beyond_critical_angle` |
| S04 | Fresnel reflectance and transmittance, $R + T = 1$, Brewster's angle | [1](01-refraction.md) | `figures/fresnel.svg` | `src/refraction.c#fresnel`, `src/refraction.c#brewster_angle` | `tests/test_refraction.c#test_fresnel_energy_and_limits` |
| S05 | Layered media keep $n\sin\theta$; slab shift; reflection at a layer | [1](01-refraction.md) | `figures/layers.svg` | `src/refraction.c#trace_layers` | `tests/test_refraction.c#test_layered_ray_keeps_invariant` |

## Checks and tolerances

| Test | What is compared | Tolerance |
|---|---|---|
| `test_fermat_path_obeys_snell` | crossing that minimises the optical path, four index pairs: $n_1\sin\theta_1 - n_2\sin\theta_2$, and $\theta_2$ against `snell_angle` | $10^{-7}$; $10^{-6}$ rad |
| `test_vector_refraction_matches_snell` | vector tracer, $\theta_1 = 0$–89°, four index pairs: length and angle of $\hat t$ against Snell's law | $10^{-14}$; $10^{-12}$ rad |
| `test_total_internal_reflection_beyond_critical_angle` | glass → air $\theta_c$ against 41.8103149°; transmitted just below, reflected just above; reflection angle | $10^{-9}$ rad; $10^{-12}$ rad |
| `test_fresnel_energy_and_limits` | $R + T$ against 1; normal incidence against $((n_1 - n_2)/(n_1 + n_2))^2$; $R_p$ at Brewster's angle; $R$ beyond $\theta_c$ | $10^{-12}$; $10^{-12}$; $10^{-20}$; exact |
| `test_layered_ray_keeps_invariant` | $n_k\sin\theta_k$ along the ray, exit angle, slab shift against $h\sin(\theta_0 - \theta_1)/\cos\theta_1$, return angle after reflection | $10^{-12}$ |

## Public functions that state no law

These are plumbing; they appear here so that the check can tell "not a law" from "forgotten".

| Function | What it is |
|---|---|
| `src/refraction.c#vec2_angle` | angle of a direction from a given normal, used by the tests and figures |
| `src/svg.c#svg_plot` | writes the line and point charts of this handbook (`make theory-figs`) |

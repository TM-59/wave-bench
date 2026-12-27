# wave-bench

Waves, optics and electromagnetism in C11: lenses, slits, circuits and charged particles, each checked against theory.

Plain C11 with only `libm`. Every model is checked against theory: each law or equation the code relies on is stated in the theory handbook ([docs/theory](docs/theory/README.md)) with a figure, the function that implements it and the test that checks it.

## Models

### Snell's law and total internal reflection

Refraction at flat interfaces in geometrical optics ([src/refraction.c](src/refraction.c), theory in [docs/theory/01-refraction.md](docs/theory/01-refraction.md)): Snell's law $n_1 \sin\theta_1 = n_2 \sin\theta_2$, recovered independently by minimising the optical path (Fermat's principle); the vector form used to trace rays; the critical angle $\theta_c = \arcsin(n_2/n_1)$ beyond which light is totally reflected; the Fresnel equations; and a tracer through stacks of layers.

![Rays from a point in glass into air](docs/theory/figures/rays.svg)

![Fresnel reflectance](docs/theory/figures/fresnel.svg)

What `make test` compares with theory (measured on the current code):

| Check | Measured | Theory | Tolerance |
|---|---|---|---|
| Least optical path (golden-section search) against Snell's law | worst $\lvert n_1\sin\theta_1 - n_2\sin\theta_2\rvert$ = 5.6e-8 | 0 | 1e-7 |
| Vector refraction, 0–89°, four index pairs | worst angle error 6.7e-16 rad | Snell's law | 1e-12 rad |
| Critical angle, glass ($n = 1.5$) to air | 41.8103149° | $\arcsin(1/1.5)$ = 41.8103149° | 1e-9 rad |
| Rays just below / above $\theta_c$ | transmitted / totally reflected | the law | — |
| Fresnel $R + T$, 0–89.9° | worst error 4.4e-16 | 1 | 1e-12 |
| Fresnel $R_p$ at Brewster's angle (56.31° air to glass) | 0 | 0 | 1e-20 |
| Exit angle through a five-layer stack | equal to $\arcsin(n_0\sin\theta_0/n_4)$ | the law | 1e-12 rad |

### The thin lens

Rays traced by Snell's law through two spherical surfaces ([src/lens.c](src/lens.c), theory in [docs/theory/02-thin-lens.md](docs/theory/02-thin-lens.md)). The lens formula, the magnification and the third-order spherical aberration come out of the refraction.

![Rays through a lens](docs/theory/figures/lens-rays.svg)

![Spherical aberration against the shape](docs/theory/figures/lens-aberration.svg)

| Check | Measured | Theory | Largest relative error | Tolerance |
|---|---|---|---|---|
| Image distance, four lenses, five object distances | crossing of traced rays | $1/s' = 1/f - 1/s$ | 2.0e-6 | 1e-5 |
| Magnification, the same cases | height of the image point | $-s'/s$ | 2.0e-6 | 1e-5 |
| Spherical aberration at $h = f/100$, three shapes, three object distances | $1/s'_h - 1/s'_0$ | third-order formula | 0.063 % | 1 % |
| Shape with the least aberration, parallel light, $n = 1.5$ | $q$ = 0.71429 | $2(n^2 - 1)/(n + 2)$ = 0.71429 | 4e-6 | 1 % |

### The RLC circuit

A coil, a capacitor and a resistor in series with a source ([src/rlc.c](src/rlc.c), theory in [docs/theory/03-rlc.md](docs/theory/03-rlc.md)). Kirchhoff's law is integrated in time; the resonance curve and the decay are read off the runs.

![Resonance curves](docs/theory/figures/rlc-resonance.svg)

| Check ($Q$ = 50, 10, 2) | Theory | Largest relative error | Tolerance |
|---|---|---|---|
| Frequency of the largest current | $1/\sqrt{LC}$ | 1.3e-8 | 1e-6 |
| Width at half power and $Q = \omega_0/\Delta\omega$ | $R/L$ and $\sqrt{L/C}/R$ | 1.3e-8 | 1e-4 |
| Amplitude of the current from $\omega_0/2$ to $2\omega_0$ | $V_0/\lvert Z\rvert$ | 3.4e-7 | 1e-5 |
| Decay rate without a source | $R/2L$ | 3.6e-8 | 1e-6 |

### Faraday induction

A magnet moving near a ring and falling through a copper tube ([src/induction.c](src/induction.c), theory in [docs/theory/04-induction.md](docs/theory/04-induction.md)). The flux is integrated over a surface; the EMF comes from its change and, independently, from the magnetic force on the charges of a moving ring.

![EMF of a passing magnet](docs/theory/figures/induction-pulse.svg)

![Fall through a copper tube](docs/theory/figures/induction-fall.svg)

| Check | Theory | Largest relative error | Tolerance |
|---|---|---|---|
| Change of the flux, also for a tilted magnet on a slanting path | line integral of the force | 6.8e-10 | 1e-7 |
| Peak of the pulse at $z = \pm a/2$ | $\frac{3\mu_0mv}{4a^2}(4/5)^{5/2}$ | 1.0e-10 | 1e-4 |
| Area of a pulse, 0.5 and 4 m/s | difference of the flux | 1.3e-10 | 1e-6 |
| Braking force of the tube over the speed | $\frac{45}{1024}\mu_0^2m^2\sigma w/a^4$ | 7.0e-7 | 1e-5 |
| Heat and motion against the lost height | energy conservation | 4.0e-9 | 1e-6 |

### A charged particle in E and B fields

Electrons, protons and alpha particles under the Lorentz force, stepped by Boris's method ([src/particle.c](src/particle.c), theory in [docs/theory/05-charged-particle.md](docs/theory/05-charged-particle.md)): the cyclotron circle, the drift in crossed fields and the drift in a field with a gradient.

![Circles of a proton](docs/theory/figures/particle-circles.svg)

![Paths in crossed fields](docs/theory/figures/particle-drift.svg)

| Check | Theory | Largest relative error | Tolerance |
|---|---|---|---|
| Radius, 1000 steps per turn | $mv/\lvert q\rvert B$ | 4.9e-6, the known error of the method | 1e-5 |
| Period | $2\pi m/\lvert q\rvert B$ | 3.3e-6, the known error of the method | 1e-5 |
| Drift in crossed fields, three particles, two initial velocities | $\mathbf E\times\mathbf B/B^2$ | 9e-14 | 1e-9 |
| Drift with a gradient, $r/\ell = 0.01$ | $vr/2\ell$, opposite for opposite charges | 1.3e-5 | 1e-3 |
| Speed after $10^5$ steps in a magnetic field | constant | 4e-15 | 1e-12 |

### Standing waves and beats

A guitar string as the wave equation on points ([src/strings.c](src/strings.c), theory in [docs/theory/06-standing-waves.md](docs/theory/06-standing-waves.md)). The frequencies of the modes, the overtones of a plucked string and the beats of two strings are read off the motion of single points.

![Standing waves](docs/theory/figures/strings-modes.svg)

![Beats of two strings](docs/theory/figures/strings-beats.svg)

| Check | Theory | Largest relative error | Tolerance |
|---|---|---|---|
| Frequency of modes 1 to 5, 200 segments, Courant number 1 | $nv/2L$ | 4.1e-9 | 1e-7 |
| The same at Courant number 0.9 | $nv/2L$ | 4.9e-5, the known error of the points | 1e-4 |
| Overtones 1 to 10 of a string plucked at 1/4 | $2\sin(n\pi a)/n^2\pi^2a(1 - a)$; modes 4 and 8 missing | 8.2e-5 | 1e-3 |
| Ten beats, tensions 1, 3 and 10 % apart | $1/\lvert f_1 - f_2\rvert$ | 4.6e-4 | 2e-3 |

## Running

```sh
make               # build the tests and the figure generator
make test          # the models against theory
make check         # build, tests and the theory handbook check
make theory-figs   # regenerate docs/theory/figures and values.md
make theory-check  # docs/theory against the code
```

Needs a C11 compiler and `make`; the handbook check needs Python 3 (standard library only).

## Planned models

Waves, optics and electromagnetism: interference, diffraction and the acoustic Doppler effect.

## License

MIT, see [LICENSE](LICENSE).

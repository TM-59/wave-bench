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

Waves, optics and electromagnetism: thin lenses, interference and diffraction, RLC resonance, Faraday induction, charged particles in E and B fields, standing waves and the acoustic Doppler effect.

## License

MIT, see [LICENSE](LICENSE).

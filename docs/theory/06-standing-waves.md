# 6. Standing waves and beats

The displacement $y(x, t)$ of a string with the tension $F$ and the mass per length $\mu$ obeys

$$\frac{\partial^2y}{\partial t^2} = v^2\,\frac{\partial^2y}{\partial x^2}, \qquad v = \sqrt{\frac F\mu},$$

with both ends at rest. The program steps this equation on equally spaced points and reads the frequencies off the motion of single points. The example is the A string of a guitar: $L$ = 0.65 m, $F$ = 73.6 N, $\mu$ = 3.6 g/m, so $f_1$ = 110 Hz. Every measured number quoted here is taken from [figures/values.md](figures/values.md), which `make theory-figs` regenerates.

## S18 — The modes of a string

**Statement.** Only waves with a whole number $n$ of half wavelengths fit between the ends. They stand, $y = \sin(n\pi x/L)\cos(2\pi f_nt)$, with nodes at the multiples of $L/n$ and the frequencies

$$f_n = \frac{nv}{2L} .$$

![Standing waves](figures/strings-modes.svg)

*Figure: the first four modes from runs, each at ten times during half a period, one above the other.*

![Frequency on few points](figures/strings-dispersion.svg)

*Figure: relative error of the frequency on a coarse string against the number of points per wavelength on logarithmic axes, for three Courant numbers, from runs (dots) and from the formula of the derivation (lines).*

**Assumptions and where they break.** The slope of the string is small, its tension constant, and it bends without resistance. The stiffness of a real string makes the overtones slightly sharp.

**Derivation.** $\sin(n\pi x/L)$ is the only kind of solution that vanishes at both ends (French, chapter 6). On points at the distance $\Delta x$ and in steps of $\Delta t = C\,\Delta x/v$ the same shapes are exact solutions with

$$\sin(\pi f\Delta t) = C\sin\frac{n\pi\Delta x}{2L},$$

which is lower than $f_n$ by the fraction $(1 - C^2)(n\pi\Delta x/L)^2/24$ and exact for $C = 1$ (Courant, Friedrichs and Lewy 1928 for the limit $C \le 1$).

**Code.** `string_step` in `src/strings.c` is the wave equation on points, `string_start` releases a shape at rest. `measured_mode_frequency` times the zeros of an antinode. `string_speed`, `string_mode_frequency` and `string_lattice_frequency` are the formulas.

**Tests.** `test_mode_frequencies`: modes 1 to 5 on 200 segments over 50 periods, within a relative $1 \times 10^{-4}$ at $C = 0.9$ (the points make mode 5 lower by $4.9 \times 10^{-5}$) and $1 \times 10^{-7}$ at $C = 1$. `test_lattice_dispersion`: mode 3 on only 10, 20 and 40 segments against the formula within $1 \times 10^{-5}$; a zero between two steps is found by a straight line, which misses by up to $10^{-3}$ rad in 400 periods. `test_nodes`: the nodes of mode 3 stay within $1 \times 10^{-11}$ of rest during 5000 steps.

## S19 — The plucked string

**Statement.** Every motion of the string is a sum of modes, and since all $f_n$ are multiples of $f_1$ it repeats after $1/f_1 = 2L/v$. A string pulled to the height $h$ at the distance $aL$ from an end and let go contains mode $n$ with the amplitude

$$b_n = \frac{2h\,\sin(n\pi a)}{n^2\pi^2\,a(1 - a)} .$$

The modes with a node where the string was plucked are missing.

![Plucked string](figures/strings-pluck.svg)

*Figure: shapes of a string plucked at a quarter of its length during half a period. After half a period the shape stands upside down at the other end.*

![Overtones of the plucked string](figures/strings-spectrum.svg)

*Figure: $|b_n|/h$ of the same string, from the motion of one point (dots) and from the formula (circles joined by the line). Modes 4 and 8 are missing.*

**Assumptions and where they break.** As S18; without friction, so the string never falls silent.

**Derivation.** $b_n$ is the Fourier coefficient of the triangle. Splitting the shape into two halves that run in opposite directions and are reflected with a change of sign gives the return after half a period (French, chapters 6 and 7).

**Code.** `pluck_amplitude` in `src/strings.c` is the formula; `measured_pluck_amplitude` is the Fourier sum over one period of the motion of a point.

**Tests.** `test_shape_returns`: at $C = 1$ the shape after $L/v$ and $2L/v$ within $1 \times 10^{-12}$. `test_pluck_spectrum`: modes 1 to 10 within $1 \times 10^{-3}$ on 1000 segments, on which the coefficients differ from those of a continuous string by $(n\pi/2000)^2/3 \le 8 \times 10^{-5}$; modes 4 and 8 are zero within $1 \times 10^{-10}$.

## S20 — Beats

**Statement.** Two tones of equal strength and the frequencies $f_1$ and $f_2$ sound like one tone of the frequency $(f_1 + f_2)/2$ that swells and fades with the period

$$T_b = \frac1{|f_1 - f_2|} .$$

![Beats of two strings](figures/strings-beats.svg)

*Figure: sum of the motions of two strings whose tensions differ by 10 %, and its envelope $\pm2\cos\pi(f_1 - f_2)t$.*

**Assumptions and where they break.** The strings do not influence each other. The ear hears beats up to some 10 or 20 per second and separate tones or roughness beyond.

**Derivation.** $\cos\alpha + \cos\beta = 2\cos\frac{\alpha - \beta}2\cos\frac{\alpha + \beta}2$. The first factor changes its sign between two silences, so the loudness has twice its frequency (French, chapter 2).

**Code.** `measured_beat_period` in `src/strings.c` averages the square of the sum over one period of the tone and times where this loudness falls through its mean. `beat_period` is the formula.

**Tests.** `test_beat_period`: tensions 1, 3 and −10 % apart, ten beats, within a relative $2 \times 10^{-3}$. The time of a passage is uncertain by a part of one period of the tone, and ten beats hold at least 190 of them.

## References

- A. P. French, *Vibrations and Waves*, W. W. Norton, 1971: the chapters on the superposition of periodic motions, on normal modes of continuous systems and on progressive waves.
- R. Courant, K. Friedrichs and H. Lewy, "Über die partiellen Differenzengleichungen der mathematischen Physik", *Mathematische Annalen* 100 (1928) 32–74.

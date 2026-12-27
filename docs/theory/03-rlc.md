# 3. The RLC circuit

A coil and a capacitor pass energy back and forth; a resistor in series uses it up and a source $V_0\cos\omega t$ supplies it. Kirchhoff's law gives for the charge $q$ on the capacitor and the current $I$

$$L\,\dot I + RI + \frac qC = V_0\cos\omega t, \qquad \dot q = I .$$

The program integrates this equation and reads amplitudes, widths and decay times off the runs as one would off an oscilloscope. The example has $L$ = 10 mH and $C$ = 1 µF, so $\omega_0 = 10^4$ rad/s, and $R$ = 2, 10 or 50 Ω, so $Q$ = 50, 10 or 2. Every measured number quoted here is taken from [figures/values.md](figures/values.md), which `make theory-figs` regenerates.

## S09 — The steady oscillation

**Statement.** Once the start has died away the current oscillates with the frequency of the source, the amplitude

$$I_0 = \frac{V_0}{\sqrt{R^2 + X^2}}, \qquad X = \omega L - \frac1{\omega C},$$

and lags behind the source by $\varphi = \arctan(X/R)$. The source delivers the mean power $\tfrac12RI_0^2$, which is what the resistor turns into heat.

![Phase of the current](figures/rlc-phase.svg)

*Figure: lag of the current against the frequency, from runs (dots) and from the formula (lines). Below the resonance the capacitor dominates and the current leads.*

**Assumptions and where they break.** $R$, $L$ and $C$ are constants, and the circuit is small against the wavelength. Real coils have a resistance that grows with the frequency.

**Derivation.** With $I = \mathrm{Re}(\hat Ie^{i\omega t})$ the equation becomes $(R + i\omega L + 1/i\omega C)\,\hat I = V_0$ (Feynman, *Lectures* I, chapter 23; Purcell and Morin, chapter 8).

**Code.** `rlc_rhs` in `src/rlc.c` is Kirchhoff's law, stepped by `ode_rk4` of `src/ode.c`. `rlc_measure` waits for 40 decay times and projects one period on cosine and sine. `rlc_current` and `rlc_phase` are the formulas.

**Tests.** `test_rk4_order`: order 4 within 5 %. `test_rlc_steady_state`: three resistances and five frequencies, amplitudes within a relative $1 \times 10^{-5}$, the phase within $1 \times 10^{-5}$ rad and the power within $2 \times 10^{-5}$. With 200 steps per period of the source a step has the phase $h = 0.03$, or 0.06 for the circuit itself at $\omega = \omega_0/2$; the method's error per unit of phase is $h^4/120 \approx 10^{-7}$ and resonance multiplies it by at most $Q$ = 50.

## S10 — Resonance and quality factor

**Statement.** The current is largest at

$$\omega_0 = \frac1{\sqrt{LC}}$$

whatever $R$ is. The power in the resistor has fallen to one half at two frequencies whose distance is $\Delta\omega = R/L$ and whose geometric mean is $\omega_0$, so that

$$Q = \frac{\omega_0}{\Delta\omega} = \frac1R\sqrt{\frac LC} .$$

At $\omega_0$ the voltage on the capacitor is $Q$ times that of the source; its own maximum lies lower, at $\omega_0\sqrt{1 - 1/2Q^2}$.

![Resonance curves](figures/rlc-resonance.svg)

*Figure: amplitude of the current, relative to $V_0/R$, against $\omega/\omega_0$ from runs (dots) and from S09 (lines). The horizontal line marks half power.*

**Assumptions and where they break.** As S09. The capacitor's voltage has a maximum only for $Q > 1/\sqrt2$.

**Derivation.** $X = 0$ gives $\omega_0$. Half power means $X = \pm R$, or $\omega^2 \mp \omega R/L - \omega_0^2 = 0$: the positive roots differ by $R/L$ and their product is $\omega_0^2$, without any approximation. Minimising $\omega^2(R^2 + X^2)$ gives the peak of $I_0/\omega C$.

**Code.** `rlc_measured_peak` searches the largest measured amplitude by golden sections, `rlc_measured_half_power` the two frequencies by bisection. `rlc_resonance` and `rlc_quality` are the formulas.

**Tests.** `test_rlc_resonance_frequency` and `test_rlc_capacitor_peak`: the peaks within a relative $1 \times 10^{-6}$. A search for a maximum is no better than the root of the smoothness of the curve; the errors of S09 are smooth, only rounding of about $10^{-13}$ is not. `test_rlc_width`: width and $Q$ within $1 \times 10^{-4}$, ten times the tolerance of the amplitudes, because the width is a small difference of two frequencies.

## S11 — Ringing down

**Statement.** Without a source, and for $Q > 1/2$, the current oscillates at

$$\omega_d = \sqrt{\omega_0^2 - \gamma^2}, \qquad \gamma = \frac R{2L} = \frac{\omega_0}{2Q},$$

while its amplitude decays as $e^{-\gamma t}$: $Q/\pi$ oscillations for a factor $1/e$. The width of the resonance and the time of the decay are two views of one number, $\Delta\omega = 2\gamma$.

![Ringing down](figures/rlc-ringing.svg)

*Figure: current after the charged capacitor is connected, for three values of $Q$; dashed the envelope $e^{-\gamma t}$ for $Q$ = 10.*

**Assumptions and where they break.** For $Q \le 1/2$ the charge creeps to zero without oscillating.

**Derivation.** $q = e^{\lambda t}$ solves the equation for $\lambda = -\gamma \pm i\omega_d$. All maxima of $|I|$ lie at the same phase of the oscillation, so their heights fall exactly by $e^{-\pi\gamma/\omega_d}$ from one to the next.

**Code.** `rlc_ring_down` in `src/rlc.c` reads the zeros and the extremes of the current.

**Tests.** `test_rlc_ring_down`: frequency and decay rate over five periods for $Q$ = 50, 10 and 2 within a relative $1 \times 10^{-6}$; the integrator's own damping, $h^6/144$ per step, is $h^5Q/72 = 2 \times 10^{-8}$ of $\gamma$ for $Q$ = 50.

## References

- E. M. Purcell and D. J. Morin, *Electricity and Magnetism*, 3rd edition, Cambridge University Press, 2013: the chapter on alternating-current circuits.
- R. P. Feynman, R. B. Leighton and M. Sands, *The Feynman Lectures on Physics*, vol. I, [chapter 23, "Resonance"](https://www.feynmanlectures.caltech.edu/I_23.html), and [chapter 24, "Transients"](https://www.feynmanlectures.caltech.edu/I_24.html).

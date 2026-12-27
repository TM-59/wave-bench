# 5. A charged particle in E and B fields

A particle of the charge $q$ and the mass $m$ moves in given fields under the Lorentz force

$$m\dot{\mathbf v} = q(\mathbf E + \mathbf v\times\mathbf B) .$$

The program steps this with Boris's method: half of the electric push, a rotation of $\mathbf v$ about $\mathbf B$, the other half of the push, then the position. The examples are the electron, the proton and the alpha particle in fields of 0.1 T. Every measured number quoted here is taken from [figures/values.md](figures/values.md), which `make theory-figs` regenerates.

## S15 — The cyclotron circle

**Statement.** Across a uniform magnetic field a particle runs on a circle of the radius $r$ with the period $T$,

$$r = \frac{mv}{|q|B}, \qquad T = \frac{2\pi m}{|q|B} .$$

The period depends on neither speed nor radius, and the speed stays constant because the force is always at right angles to it. A velocity along $\mathbf B$ is not changed: the path becomes a helix.

![Circles of a proton](figures/particle-circles.svg)

*Figure: steps of a proton in 0.1 T at three speeds (dots) and circles of the radius $mv/qB$ (lines). One full turn takes 0.656 µs at every speed.*

![Error of long steps](figures/particle-steps.svg)

*Figure: relative error of the period against the number of steps per turn on logarithmic axes, from runs (dots) and from the formula of the derivation (line).*

**Assumptions and where they break.** $v \ll c$: at $2 \times 10^6$ m/s the mass is larger by a factor $1 + 2 \times 10^{-5}$. The energy lost by radiation is neglected.

**Derivation.** $mv^2/r = |q|vB$ (Griffiths, chapter 5). With steps of $\Delta t$ and $\omega = |q|B/m$, Boris's rotation turns $\mathbf v$ by exactly $2\arctan(\omega\Delta t/2)$. The positions are therefore the corners of a regular polygon: the period comes out longer by the factor $(\omega\Delta t/2)/\arctan(\omega\Delta t/2) \approx 1 + (\omega\Delta t)^2/12$ and the radius by $\sqrt{1 + (\omega\Delta t/2)^2}$ (Birdsall and Langdon, sections 4-3 and 4-4).

**Code.** `boris_step` in `src/particle.c` is the method and `boris_start` takes the velocity back by the first half step. `measured_circle` lays a circle through three positions and adds up the angles between the steps. `cyclotron_radius` and `cyclotron_frequency` are the formulas.

**Tests.** `test_cyclotron_circle`: three particles, two directions of $\mathbf B$ and two speeds with 1000 steps per turn; radius and period within a relative $1 \times 10^{-5}$ (by the derivation they miss by $4.9 \times 10^{-6}$ and $3.3 \times 10^{-6}$). `test_boris_error`: 10, 40 and 160 steps per turn, radius and period against the two factors within $1 \times 10^{-11}$. `test_speed_is_constant`: after $10^5$ steps of $\omega\Delta t = 0.5$ in a field that varies in space the speed is the same within $1 \times 10^{-12}$; rounding adds up to about $10^{-16}\sqrt{10^5}$ if it is random and $10^{-11}$ if it is not.

## S16 — Drift in crossed fields

**Statement.** With an electric field at right angles to $\mathbf B$ the circle as a whole moves with

$$\mathbf v_E = \frac{\mathbf E\times\mathbf B}{B^2}, \qquad v_E = \frac EB,$$

across both fields, whatever the charge, its sign, the mass and the speed are. A particle that already has this velocity runs straight on, which makes crossed fields a filter for the speed: one that is faster by $\Delta v$ leaves the line by up to $2\Delta v/\omega$. An electric field along $\mathbf B$ accelerates as if there were no magnetic field.

![Paths in crossed fields](figures/particle-drift.svg)

*Figure: a proton in $E$ = 20 kV/m along $y$ and $B$ = 0.1 T along $z$, starting at rest, at 1.5 and at 2.5 times the drift speed of 200 km/s; the line is the drift. Dots mark every full turn.*

**Assumptions and where they break.** $E/B \ll c$, and uniform fields.

**Derivation.** Seen from a frame that moves with $\mathbf v_E$ the electric field $\mathbf E + \mathbf v_E\times\mathbf B$ vanishes and the path is the circle of S15 (Griffiths, chapter 5; Chen, section 2.2). Boris's step has the same property: $\mathbf v_E$ is carried into itself exactly, for every $\Delta t$.

**Code.** `measured_drift` in `src/particle.c` runs over whole turns, for which it chooses $\Delta t = (2/\omega)\tan(\pi/N)$, so that a turn takes $N$ steps. `exb_drift` is the formula.

**Tests.** `test_exb_drift`: three particles, at rest at first or moving across $\mathbf B$, in fields that are not along the axes; the mean velocity over 50 turns within a relative $1 \times 10^{-9}$. `test_velocity_filter`: a proton at $E/B$ stays on the line within $1 \times 10^{-12}$ of its way, one that is 1 % faster leaves it by $2\Delta v/\omega$ within $1 \times 10^{-5}$. `test_acceleration_along_b`: $v_0t + \tfrac12(qE/m)t^2$ within $1 \times 10^{-12}$; the method is exact for a constant force.

## S17 — Drift in a field that is not uniform

**Statement.** Where the field grows, $B = B_0(1 + y/\ell)$, the circle is narrower on the strong side and does not close. For $r \ll \ell$ it drifts at right angles to $\mathbf B$ and to the gradient with

$$v_\nabla = \frac{v\,r}{2\ell},$$

electrons and positive ions in opposite directions, which separates the charges.

![Paths in a field with a gradient](figures/particle-gradient.svg)

*Figure: a proton and, at the same radius, a particle of the same mass and the opposite charge in a field that grows with $y$ by 1 % per millimetre ($r$ = 20.9 mm).*

**Assumptions and where they break.** $r/\ell \ll 1$; the corrections are of the order $(r/\ell)^2$. A field along $z$ that grows with $y$ needs currents, so the fields of magnets in empty space curve as well and add a drift of their own.

**Derivation.** Averaging the force $qv_xB(y)$ over the undisturbed circle leaves $\mp\tfrac12|q|vrB_0/\ell$ along $y$, and a constant force $\mathbf F$ drifts like $q\mathbf E$ in S16 (Chen, section 2.3).

**Code.** `gradient_drift` in `src/particle.c` is the formula, `measured_gradient_drift` compares the points with the smallest $y$ of the turns.

**Tests.** `test_gradient_drift`: three particles, $r/\ell = 0.01$, 20 turns of 1000 steps; direction and speed within $1 \times 10^{-3}$, ten times $(r/\ell)^2$.

## References

- D. J. Griffiths, *Introduction to Electrodynamics*, 4th edition, Pearson, 2013: the chapter on magnetostatics (cyclotron and cycloid motion).
- F. F. Chen, *Introduction to Plasma Physics and Controlled Fusion*, Plenum: the chapter on single-particle motions.
- C. K. Birdsall and A. B. Langdon, *Plasma Physics via Computer Simulation*, McGraw-Hill, 1985.

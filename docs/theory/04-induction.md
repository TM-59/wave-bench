# 4. Faraday induction

A magnet moves near a ring of wire and a voltage appears in the ring. The magnet is a point dipole of the moment $m$; the examples use $m$ = 0.5 A m², an 8 mm cube of neodymium iron boron, and a ring of the radius $a$ = 2 cm. Every measured number quoted here is taken from [figures/values.md](figures/values.md), which `make theory-figs` regenerates.

## S12 — The EMF is the change of the flux

**Statement.** Around the ring the electromotive force

$$\mathcal E = -\frac{\mathrm d\Phi}{\mathrm dt}, \qquad \Phi = \int\mathbf B\cdot\mathrm d\mathbf A,$$

appears. It is the same as the work per charge $\oint(\mathbf u \times \mathbf B)\cdot\mathrm d\mathbf l$ of the magnetic force when the magnet rests and the ring moves with $\mathbf u = -\mathbf v$. For a magnet on the axis at the height $z$ that points along it and moves with $\dot z = v$

$$\Phi = \frac{\mu_0ma^2}{2(a^2 + z^2)^{3/2}}, \qquad \mathcal E = \frac{3\mu_0ma^2\,z\,v}{2(a^2 + z^2)^{5/2}} .$$

![Flux through the ring](figures/induction-flux.svg)

*Figure: flux against the position of the magnet, on the axis and 8 mm beside it, from the integral over a surface (dots) and from the formula (line).*

**Assumptions and where they break.** The ring is thin, the speeds are far below that of light and the current in the ring is too small to add a flux of its own. Closer than a few times its size a real magnet is not a point.

**Derivation.** The flux is the same through every surface that ends in the ring because $\nabla\cdot\mathbf B = 0$; the program takes the hemisphere on the side away from the magnet, where the field is smooth. On the axis, integrating the dipole's vector potential $\mu_0ma/4\pi(a^2 + z^2)^{3/2}$ around the ring gives $\Phi$ (Griffiths, chapters 5 and 7). That both ways to the EMF agree is Galilean relativity at small speeds, the example Einstein began his paper of 1905 with.

**Code.** `coil_flux` in `src/induction.c` integrates `dipole_field` over the hemisphere; `coil_emf` differentiates it along the path of the magnet and `coil_motional_emf` integrates the force along the ring. `axial_flux` and `axial_emf` are the formulas.

**Tests.** `test_dipole_field`: on the axis and beside it within a relative $1 \times 10^{-12}$. `test_flux_through_a_coil`: five positions within $1 \times 10^{-9}$. `test_emf_is_the_change_of_flux`: a magnet on the axis, one beside it, and a tilted one on a slanting path: both EMFs within $1 \times 10^{-7}$ of one another and of the formula. The flux is differenced over $0.001a$, which multiplies its rounding error of about $10^{-14}$ by $10^3$, and the error of the difference formula is $10^{-12}$.

## S13 — The pulse of a passing magnet

**Statement.** A magnet that passes through the ring at the constant speed $v$ makes two pulses of opposite sign, with the peaks at $z = \pm a/2$ and the height

$$\mathcal E_\text{max} = \frac{3\mu_0mv}{4a^2}\Bigl(\frac45\Bigr)^{5/2} .$$

The peak grows with the speed, but the area of each pulse, $\int\mathcal E\,\mathrm dt = \mp\Phi(0) = \mp\mu_0m/2a$, does not depend on it, and the whole integral vanishes.

![EMF of a passing magnet](figures/induction-pulse.svg)

*Figure: EMF against time for three speeds, from the change of the flux (dots) and from the formula (lines). The areas are equal.*

**Assumptions and where they break.** As S12.

**Derivation.** $\mathrm d\mathcal E/\mathrm dz = 0$ gives $a^2 + z^2 = 5z^2$. The area is the flux difference between the ends of the path.

**Code.** `coil_emf`, sampled along the path.

**Tests.** `test_emf_pulse`: speeds of 0.5 and 4 m/s from $z = -10a$ to $10a$ in steps of $a/200$. Peak within $1 \times 10^{-4}$ (a sample misses it by up to $2 \times 10^{-5}$) and its place within one step; area of the first pulse against the flux difference and the whole area against zero within $1 \times 10^{-6}$.

## S14 — A magnet falling through a copper tube

**Statement.** The EMFs drive currents in the wall of a conducting tube, whose heat is paid for by a braking force proportional to the speed, $F = kv$. For a thin wall of the thickness $w$ and the conductivity $\sigma$

$$k = \frac{45}{1024}\,\frac{\mu_0^2m^2\sigma w}{a^4} .$$

A magnet of the mass $M$ dropped into the tube reaches the speed $v_T = Mg/k$ with the time constant $M/k$.

![Fall through a copper tube](figures/induction-fall.svg)

*Figure: speed of the magnet (3.75 g) in a copper tube of 8 mm radius and 1 mm wall, from the sum over rings (dots) and $v_T(1 - e^{-kt/M})$ (line), and without the tube (grey).*

![Share of the braking force along the tube](figures/induction-rings.svg)

*Figure: force of each ring of 1 mm on the magnet passing at $v_T$, against its distance. The ring level with the magnet does not brake; most of the force comes from about $a/2$ above and below.*

**Assumptions and where they break.** The tube is long, the wall thin against $a$, and the currents too weak to change the field: $\mu_0\sigma wv_T \ll 1$, here 0.01. A magnet that nearly fills the tube is not a point; Levin et al. replace it by two charged discs and match measured speeds.

**Derivation.** A ring of the length $\mathrm dz$ has the resistance $2\pi a/\sigma w\,\mathrm dz$ and turns $\mathcal E^2$ over that into heat; energy conservation gives $kv^2$ as the sum over all rings. With S12 and $\int z^2(1 + z^2)^{-5}\,\mathrm dz = 5\pi/128$ the integral is the formula (Levin, da Silveira and Rizzato 2006).

**Code.** `brake_coefficient` in `src/induction.c` sums over the rings, `brake_fall` lets the magnet fall through them and keeps account of the heat, `brake_terminal_speed` is the formula.

**Tests.** `test_magnetic_braking`: rings of $a/4$, summed up to $20a$ on both sides: $k$ within a relative $1 \times 10^{-5}$, wherever the magnet is relative to them (the sum over a smooth, peaked function differs from the integral by $e^{-2\pi a/\mathrm dz} = 10^{-11}$, times a factor from its pole of fifth order that may reach $10^4$); the speed after one, two and twenty time constants within $1 \times 10^{-5}$; the heat and the kinetic energy make up the lost height within $1 \times 10^{-6}$.

## References

- D. J. Griffiths, *Introduction to Electrodynamics*, 4th edition, Pearson, 2013: the chapters on magnetostatics and electrodynamics.
- Y. Levin, F. L. da Silveira and F. B. Rizzato, "Electromagnetic braking: a simple quantitative model", *American Journal of Physics* 74 (2006) 815–817, [arXiv:physics/0603270](https://arxiv.org/abs/physics/0603270).
- A. Einstein, "Zur Elektrodynamik bewegter Körper", *Annalen der Physik* 322 (1905) 891–921.

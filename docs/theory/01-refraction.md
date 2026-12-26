# 1. Snell's law and total internal reflection

Conventions throughout: angles are measured from the normal of the interface, in radians in the code and in degrees in the figures; $n$ is the refractive index (the speed of light in vacuum divided by the speed in the medium); media are uniform, isotropic and lossless. Every measured number quoted here is taken from [figures/values.md](figures/values.md), which `make theory-figs` regenerates.

## S01 — Snell's law follows from Fermat's principle

**Statement.** A ray crossing a flat interface from a medium of index $n_1$ into one of index $n_2$ obeys

$$n_1 \sin\theta_1 = n_2 \sin\theta_2 .$$

Equivalently, of all paths from a point $A$ in medium 1 to a point $B$ in medium 2 that cross the interface once, light takes the one with the least optical path $\mathcal{L} = n_1 |AP| + n_2 |PB|$ ($P$ the crossing point).

![Optical path and the Snell crossing](figures/fermat.svg)

*Figure: the optical path $\mathcal{L}(x)$ from $A = (-1, 1)$ to $B = (1, -1)$ against the crossing point $x$, for three index pairs. The dots are the minima found by the search; the vertical marks are the crossing points predicted by Snell's law.*

**Assumptions and where they break.** Geometrical optics: the wavelength is small compared with the interface and the beam. The interface is flat and sharp. When $n_1 \sin\theta_1 > n_2$ there is no real $\theta_2$; that is total internal reflection (S03).

**Derivation.** With $A = (x_A, y_A)$, $y_A > 0$, $B = (x_B, y_B)$, $y_B < 0$ and $P = (x, 0)$,
$\mathcal{L}(x) = n_1\sqrt{(x - x_A)^2 + y_A^2} + n_2\sqrt{(x_B - x)^2 + y_B^2}$. Setting $d\mathcal{L}/dx = 0$ gives $n_1 \frac{x - x_A}{|AP|} = n_2 \frac{x_B - x}{|PB|}$, and the two fractions are $\sin\theta_1$ and $\sin\theta_2$. $\mathcal{L}$ is a sum of convex functions, so the stationary point is the unique minimum.

**Code.** `snell_angle` in `src/refraction.c` solves the law for $\theta_2$; `optical_path` evaluates $\mathcal{L}(x)$; `fermat_crossing` finds its minimum by golden-section search without using Snell's law.

**Tests.** `test_fermat_path_obeys_snell`: for four index pairs and several end points, the crossing found by minimising the optical path must satisfy $|n_1 \sin\theta_1 - n_2 \sin\theta_2| \le 10^{-7}$, and must agree with `snell_angle` to $10^{-6}$ rad.

## S02 — The vector form of refraction

**Statement.** For a unit incident direction $\hat d$, a unit normal $\hat n$ pointing back into medium 1 ($\hat n \cdot \hat d < 0$), $\eta = n_1/n_2$ and $\cos\theta_1 = -\hat n \cdot \hat d$, the transmitted direction is

$$\hat t = \eta\,\hat d + \big(\eta \cos\theta_1 - \cos\theta_2\big)\,\hat n, \qquad \cos\theta_2 = \sqrt{1 - \eta^2 (1 - \cos^2\theta_1)} .$$

$\hat t$ is a unit vector in the plane of $\hat d$ and $\hat n$, and its angle to $-\hat n$ is the $\theta_2$ of S01.

![Refraction angle against incidence angle](figures/refraction.svg)

*Figure: $\theta_2$ against $\theta_1$ from Snell's law (lines) and from the vector tracer (dots) for air → water, air → glass, glass → air and water → air. The last two end at the critical angle.*

**Assumptions and where they break.** As S01. The formula needs $1 - \eta^2(1 - \cos^2\theta_1) \ge 0$; otherwise the ray is reflected (S03).

**Derivation.** Split $\hat d$ into a part along the interface, $\hat d_\parallel = \hat d + \cos\theta_1 \hat n$ with length $\sin\theta_1$, and a part along $-\hat n$. Snell's law says the tangential part of $n\,\hat d$ is continuous, so $\hat t_\parallel = \eta\,\hat d_\parallel$ with length $\eta \sin\theta_1 = \sin\theta_2$; the normal part is $-\cos\theta_2\,\hat n$. Adding the two gives the formula.

**Code.** `refract_vector` in `src/refraction.c`.

**Tests.** `test_vector_refraction_matches_snell`: for four index pairs and $\theta_1$ from 0 to 89°, the direction returned has unit length to $10^{-14}$ and its angle matches Snell's law to $10^{-12}$ rad.

## S03 — The critical angle and total internal reflection

**Statement.** Going from a denser to a less dense medium ($n_1 > n_2$), no transmitted ray exists beyond the critical angle

$$\theta_c = \arcsin\frac{n_2}{n_1} ;$$

for $\theta_1 > \theta_c$ all the light is reflected, with angle of reflection equal to the angle of incidence. For $n_1 \le n_2$ there is no critical angle. For glass ($n = 1.5$) to air, $\theta_c = 41.81°$.

![Rays from glass into air](figures/rays.svg)

*Figure: a fan of rays from a point in glass ($n = 1.5$, below) hitting the surface to air ($n = 1$, above) at 10° to 70°, traced by the vector tracer. Rays below $\theta_c = 41.8°$ leave the glass (bent away from the normal); rays beyond it are reflected back.*

**Assumptions and where they break.** As S01. Near $\theta_c$ the transmitted ray grazes the surface and carries almost no power (S04). Wave optics adds an evanescent field and the Goos–Hänchen shift, which geometrical optics leaves out.

**Derivation.** $\sin\theta_2 = (n_1/n_2)\sin\theta_1$ reaches 1 at $\sin\theta_1 = n_2/n_1$, which needs $n_2 < n_1$; beyond it the equation has no real solution. In the vector form, $1 - \eta^2(1 - \cos^2\theta_1) < 0$ exactly when $\sin\theta_1 > n_2/n_1$. The reflected direction $\hat r = \hat d + 2\cos\theta_1\,\hat n$ keeps the tangential part and reverses the normal part.

**Code.** `critical_angle` and `refract_vector` (which returns the reflected direction and reports total internal reflection) in `src/refraction.c`.

**Tests.** `test_total_internal_reflection_beyond_critical_angle`: glass → air $\theta_c$ against 41.8103149° (to $10^{-9}$ rad); rays $10^{-6}$ rad below $\theta_c$ are transmitted, rays $10^{-6}$ rad above are reflected with the angle of reflection equal to the angle of incidence to $10^{-12}$; no ray from air into glass is ever reflected; `critical_angle` is undefined for $n_1 \le n_2$.

## S04 — How much is reflected: the Fresnel equations

**Statement.** The fractions of power reflected for light polarised perpendicular ($s$) and parallel ($p$) to the plane of incidence are $R = r^2$ with

$$r_s = \frac{n_1\cos\theta_1 - n_2\cos\theta_2}{n_1\cos\theta_1 + n_2\cos\theta_2}, \qquad r_p = \frac{n_2\cos\theta_1 - n_1\cos\theta_2}{n_2\cos\theta_1 + n_1\cos\theta_2},$$

and the transmitted fractions are $T = \frac{n_2\cos\theta_2}{n_1\cos\theta_1} t^2$ with $t_s = \frac{2 n_1 \cos\theta_1}{n_1\cos\theta_1 + n_2\cos\theta_2}$, $t_p = \frac{2 n_1 \cos\theta_1}{n_2\cos\theta_1 + n_1\cos\theta_2}$. Energy is conserved, $R + T = 1$; $R_p = 0$ at Brewster's angle $\tan\theta_B = n_2/n_1$; at normal incidence $R = \big(\frac{n_1 - n_2}{n_1 + n_2}\big)^2$; and $R_s = R_p = 1$ beyond the critical angle.

![Fresnel reflectance](figures/fresnel.svg)

*Figure: $R_s$ and $R_p$ against $\theta_1$ for air → glass and glass → air ($n = 1.5$). $R_p$ vanishes at Brewster's angle (56.3° and 33.7°); from glass both reach 1 at the critical angle.*

**Assumptions and where they break.** Non-magnetic media ($\mu = \mu_0$), real indices (no absorption), a sharp interface and plane waves.

**Derivation.** Maxwell's equations require the tangential components of $\mathbf E$ and $\mathbf H$ to be continuous at the interface. For $s$ polarisation, $E_i + E_r = E_t$ and $n_1\cos\theta_1 (E_i - E_r) = n_2 \cos\theta_2 E_t$; solving gives $r_s$ and $t_s$. The $p$ case is the same with the roles of $\mathbf E$ and $\mathbf H$ exchanged. $T$ carries the factor $n_2\cos\theta_2/(n_1\cos\theta_1)$ because power is intensity times beam cross-section, and $R + T = 1$ follows algebraically. $r_p = 0$ when $n_2\cos\theta_1 = n_1\cos\theta_2$, which with Snell's law gives $\tan\theta_B = n_2/n_1$.

**Code.** `fresnel` and `brewster_angle` in `src/refraction.c`.

**Tests.** `test_fresnel_energy_and_limits`: $R + T = 1$ to $10^{-12}$ for both polarisations over 0–89.9° and four index pairs; normal-incidence $R = 0.04$ for air → glass to $10^{-12}$; $R_p(\theta_B) < 10^{-20}$; $R_s = R_p = 1$ beyond the critical angle.

## S05 — Rays through a stack of layers keep $n \sin\theta$

**Statement.** In a stack of flat parallel layers, applying Snell's law at each interface keeps $n_k \sin\theta_k$ the same in every layer the ray reaches. So the exit angle into the last medium depends only on the first and last indices, $n_0 \sin\theta_0 = n_N \sin\theta_N$; a ray through a slab between two equal media leaves parallel to the way it came in, shifted sideways by $d = h \sin(\theta_0 - \theta_1)/\cos\theta_1$ for a slab of thickness $h$; and if $n_0 \sin\theta_0$ exceeds the index of some layer, the ray is totally reflected at that layer and, by reversibility, comes back out at $\theta_0$.

![Rays through layers](figures/layers.svg)

*Figure: rays traced through a stack $n = 1.0, 1.5, 1.2, 1.8, 1.33$ (top to bottom) at 20°, 40° and 60°, and a ray in a stack $1.6, 1.4, 1.0, 1.4$ that is totally reflected at the $n = 1.0$ layer and returns.*

**Assumptions and where they break.** As S01, with the layers thick compared with the wavelength (thin films need wave optics and interference). Partial reflections at each interface (S04) are not followed; the tracer follows the refracted ray, or the reflected one when there is no refracted ray.

**Derivation.** Snell's law at the interface between layers $k$ and $k+1$ gives $n_k\sin\theta_k = n_{k+1}\sin\theta_{k+1}$, and between parallel interfaces the angle does not change, so the product is the same in every layer by induction. For the slab, $n_0 = n_2$ gives $\theta_2 = \theta_0$; the sideways shift is the distance between the incident line and the exit line, $|AB|\sin(\theta_0 - \theta_1)$ with $|AB| = h/\cos\theta_1$.

**Code.** `trace_layers` in `src/refraction.c`, which applies `refract_vector` at each interface.

**Tests.** `test_layered_ray_keeps_invariant`: $n_k \sin\theta_k$ is constant along the ray to $10^{-12}$ and the exit angle matches $\arcsin(n_0\sin\theta_0/n_N)$; the slab's exit angle equals the entry angle and its sideways shift matches $d$ to $10^{-12}$; the totally reflected ray returns into the first medium at $\theta_0$.

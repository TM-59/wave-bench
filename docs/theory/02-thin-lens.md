# 2. The thin lens

Two spherical surfaces between air and glass. The rays are traced through both by the vector form of Snell's law (S02), so the lens formulas are not built in but come out. Light runs to the right; the object distance $s$ is positive to the left of the lens and the image distance $s'$ to the right, and a radius is positive when the centre of the sphere lies to the right. The examples have $n = 1.5$ and $|f| = 100$ mm. Every measured number quoted here is taken from [figures/values.md](figures/values.md), which `make theory-figs` regenerates.

## S06 — Object, image and focal length

**Statement.** A thin lens with the radii $r_1$, $r_2$ brings all rays from a point at the distance $s$ together at the distance $s'$ with

$$\frac1s + \frac1{s'} = \frac1f, \qquad \frac1f = (n - 1)\Bigl(\frac1{r_1} - \frac1{r_2}\Bigr) .$$

For $s < f$, or for a diverging lens ($f < 0$), $s'$ is negative: the rays leave as if they came from a virtual image on the object's side.

![Rays through a lens](figures/lens-rays.svg)

*Figure: traced rays from two points of an object at $s = 150$ mm through a biconvex lens of 5 mm thickness, meeting in the image near 300 mm.*

![Image distance against object distance](figures/lens-image.svg)

*Figure: $s'$ against $s$ from traced rays (dots) and from the formula (lines) for a converging and a diverging lens.*

**Assumptions and where they break.** The rays stay close to the axis (S08 says how close) and the thickness is small against $r_1$, $r_2$ and $s$. The program can set the distance of the vertices to zero; then a ray in a biconvex lens is followed backwards for the short way between the two spheres, which is what the thin-lens approximation amounts to. The index is the same for all colours; a real one is not, and each colour has its own $f$.

**Derivation.** For small angles Snell's law at one surface from index $n_a$ to $n_b$ gives $n_a/s + n_b/s' = (n_b - n_a)/r$. The image of the first surface is the object of the second; adding the two equations with $n_a = 1$, $n_b = n$ and then the reverse removes the intermediate image (Hecht, *Optics*, section 5.2).

**Code.** `lens_trace` in `src/lens.c` finds the two points on the spheres and calls `refract_vector` there. `lens_image` crosses two traced rays, `lens_focus` a parallel ray with the axis. `lens_focal_length` and `lens_image_distance` are the formulas.

**Tests.** `test_lens_image_position`: four lenses (biconvex, plano-convex, meniscus, biconcave) and five object distances from $0.5f$ to $10f$, with real and virtual images; rays at the height $h = 0.0002|f|$ meet within a relative $1 \times 10^{-5}$ of the formula. By S08 the rays themselves miss it by up to $1.6 \times 10^{-6}$ in these cases.

## S07 — Magnification

**Statement.** The image is larger than the object by

$$M = -\frac{s'}{s} ,$$

negative when it stands upside down. A ray through the middle of the thin lens goes straight on.

![Magnification](figures/lens-magnification.svg)

*Figure: $M$ against $s/f$ from traced rays (dots) and from the formula (line). At $s = 2f$ the image has the size of the object.*

**Assumptions and where they break.** As S06, and the object is small against its distance.

**Derivation.** At the middle the two surfaces of the thin lens are parallel, so the ray leaves in its old direction (S05) and links object and image point: $y'/s' = -y/s$ (Hecht, section 5.2.3).

**Code.** `lens_magnification` in `src/lens.c`; the traced value is the height of the image point of `lens_image`.

**Tests.** `test_lens_magnification`: a point $0.0002|f|$ beside the axis, same lenses and distances, within a relative $1 \times 10^{-5}$ (the errors of third order are of the size of S08 and a few times it for a point beside the axis). `test_lens_central_ray`: direction unchanged within $1 \times 10^{-12}$.

## S08 — Spherical aberration

**Statement.** Away from the axis the rays of a converging lens cross too early. To the lowest order

$$\frac1{s'_h} - \frac1{s'_0} = \frac{h^2}{8f^3}\,\frac1{n(n-1)}\Bigl[\frac{n+2}{n-1}\,q^2 + 4(n+1)\,pq + (3n+2)(n-1)\,p^2 + \frac{n^3}{n-1}\Bigr]$$

with the shape factor $q = (r_2 + r_1)/(r_2 - r_1)$ and the position factor $p = (s' - s)/(s' + s)$. It is smallest for $q = -2(n^2 - 1)\,p/(n + 2)$; for parallel light and $n = 1.5$ that is $q = 0.714$, nearly a plano-convex lens with the round side towards the light.

![Spherical aberration against the shape](figures/lens-aberration.svg)

*Figure: $1/s'_h - 1/f$ for parallel light at $h = f/100$ against the shape factor, from traced rays (dots) and from the formula (line).*

![Focus error against the aperture](figures/lens-aperture.svg)

*Figure: the same for a biconvex lens against $h/f$ on logarithmic axes. The slope is 2 until the terms of higher order come in.*

**Assumptions and where they break.** The next terms are of relative order $(h/f)^2$ times a factor of order 10, so the formula is good to 1 % up to $h \approx f/50$.

**Derivation.** Keep the terms of third order in the angles in Snell's law, $\sin\theta = \theta - \theta^3/6$, at both surfaces and add their contributions (Jenkins and White, section 9.5; the formula is also given, with its factors, in the lens literature quoted by [Wikipedia](https://en.wikipedia.org/wiki/Spherical_aberration)). Its derivative with respect to $q$ gives the best shape.

**Code.** `lens_aberration` and `lens_best_shape` in `src/lens.c`.

**Tests.** `test_lens_spherical_aberration`: three shapes and three object distances (one infinite) at $h = f/100$, traced against the formula within 1 %. `test_lens_best_shape`: the shape with the smallest traced error within 1 % of $q = 0.714$.

## References

- E. Hecht, *Optics*, Addison-Wesley: the chapter on geometrical optics.
- F. A. Jenkins and H. E. White, *Fundamentals of Optics*, McGraw-Hill: the chapters on thin lenses and on lens aberrations.

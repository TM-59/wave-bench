/* A lens with spherical surfaces: exact rays through it, and the thin-lens formulas they come to
 * near the axis. Light runs along +x, the first surface has its vertex at x = 0 and a radius of
 * curvature is positive when its centre lies to the right. Any one unit of length.
 * Theory: docs/theory/02-thin-lens.md. */
#ifndef LENS_H
#define LENS_H

#include "refraction.h"

typedef struct {
    double n;         /* refractive index of the lens, in air of index 1 */
    double r1, r2;    /* radii of curvature; INFINITY for a flat surface */
    double thickness; /* distance of the vertices; 0 is the thin lens */
} Lens;

/* The focal length of the thin lens (lensmaker's equation); negative for a diverging one. */
double lens_focal_length(const Lens *lens);

/* The image distance s' from 1/s + 1/s' = 1/f; negative for a virtual image on the object side. */
double lens_image_distance(double f, double s);

/* The magnification -s'/s; negative for an inverted image. */
double lens_magnification(double f, double s);

/* Refract the ray through *p with the unit direction *d at both surfaces by Snell's law; *p and *d
 * become a point on the second surface and the direction behind it. The first surface hit goes to
 * *inside unless it is NULL. Returns 0, or -1 when the ray misses a surface or is totally
 * reflected. */
int lens_trace(const Lens *lens, Vec2 *p, Vec2 *d, Vec2 *inside);

/* The point where the rays from object that cross the plane x = 0 at the heights h and -h meet
 * behind the lens, or seem to come from. Returns 0, or -1 as lens_trace. */
int lens_image(const Lens *lens, Vec2 object, double h, Vec2 *image);

/* Where the ray that enters parallel to the axis at the height h crosses the axis. */
int lens_focus(const Lens *lens, double h, double *x);

/* Third-order theory: 1/s'(h) - 1/s'(0) for a ray at the height h from an object at the distance s
 * (INFINITY allowed) on the axis of a thin lens. */
double lens_aberration(const Lens *lens, double s, double h);

/* The shape factor (r2 + r1) / (r2 - r1) with the least aberration at the position factor
 * p = (s' - s) / (s' + s). */
double lens_best_shape(double n, double p);

#endif

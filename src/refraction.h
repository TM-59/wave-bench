/* Refraction at flat interfaces in geometrical optics: Snell's law, Fermat's principle, the
 * vector form, total internal reflection, the Fresnel equations and layered media.
 * Angles are in radians from the normal. See docs/theory/01-refraction.md. */
#ifndef REFRACTION_H
#define REFRACTION_H

typedef struct {
    double x, y;
} Vec2;

/* Fractions of power reflected (r) and transmitted (t) for s and p polarisation. */
typedef struct {
    double rs, rp, ts, tp;
} Fresnel;

/* Result of tracing a ray through a stack of layers. */
typedef struct {
    int points;          /* number of points written */
    int exit_layer;      /* 0 when the ray came back out of the top, layers - 1 when it went through */
    int reflections;     /* total internal reflections on the way */
    Vec2 exit_direction; /* unit direction of the last segment */
} RayPath;

/* Snell's law: the refraction angle into n2. Returns 0, or -1 (and leaves *theta2 alone) when
 * there is no refracted ray. */
int snell_angle(double n1, double n2, double theta1, double *theta2);
/* Optical path n1 |AP| + n2 |PB| from a (y > 0, index n1) to b (y < 0, index n2) through
 * P = (x, 0). */
double optical_path(double n1, double n2, Vec2 a, Vec2 b, double x);
/* The crossing x that minimises optical_path, by golden-section search (Fermat's principle). */
double fermat_crossing(double n1, double n2, Vec2 a, Vec2 b);
/* Refract the unit direction d at an interface with unit normal pointing back into medium 1.
 * Returns 0 with the transmitted direction in *out, or 1 with the reflected direction when the
 * ray is totally reflected. */
int refract_vector(Vec2 d, Vec2 normal, double n1, double n2, Vec2 *out);
/* arcsin(n2 / n1); NaN when n1 <= n2 (no total internal reflection). */
double critical_angle(double n1, double n2);
/* The Fresnel power fractions at incidence angle theta1. */
Fresnel fresnel(double n1, double n2, double theta1);
/* Brewster's angle atan(n2 / n1). */
double brewster_angle(double n1, double n2);
/* Angle in [0, pi] between direction d and axis. */
double vec2_angle(Vec2 d, Vec2 axis);
/* Trace a ray through n[0] (above y = 0), layers 1 .. layers - 2 of the given thicknesses
 * (thickness[k] for layer k) and n[layers - 1] (below). The ray enters at the origin from
 * medium 0 at theta0. points[] receives a start point one unit above the stack, every
 * interface hit and an end point one unit beyond the stack; segment_layer[i] (may be NULL)
 * the layer of segment i. */
RayPath trace_layers(const double *n, const double *thickness, int layers, double theta0,
                     Vec2 *points, int *segment_layer, int max_points);

#endif

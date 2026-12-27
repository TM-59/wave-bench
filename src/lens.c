/* A lens with spherical surfaces. Theory: docs/theory/02-thin-lens.md. */
#include "lens.h"

#include <math.h>
#include <stddef.h>

double lens_focal_length(const Lens *lens)
{
    return 1 / ((lens->n - 1) * (1 / lens->r1 - 1 / lens->r2));
}

double lens_image_distance(double f, double s)
{
    return f * s / (s - f);
}

double lens_magnification(double f, double s)
{
    return -f / (s - f);
}

/* Move *p along d to the sphere of radius r with its vertex at x = vertex, at the crossing next to
 * the vertex, and refract d there. The way may be negative: see "Assumptions" of S06. */
static int surface(double vertex, double r, double n1, double n2, Vec2 *p, Vec2 *d)
{
    /* Start from the plane through the vertex: of the two crossings the short way t from there is
     * the one wanted, while from far away the back of the sphere can be nearer. */
    double curvature = 1 / r, y = p->y + (vertex - p->x) * d->y / d->x;
    /* |(0, y) + t d - (r, 0)|^2 = r^2 divided by r is t^2 / r + 2 b t + c = 0, also for a plane */
    double b = curvature * y * d->y - d->x, c = curvature * y * y;
    double root = b * b - curvature * c;
    if (!(root >= 0)) {
        return -1;
    }
    double t = c / (-b + copysign(sqrt(root), -b));
    *p = (Vec2){vertex + t * d->x, y + t * d->y};
    Vec2 normal = {curvature * (p->x - vertex) - 1, curvature * p->y}, out;
    if (refract_vector(*d, normal, n1, n2, &out) != 0) {
        return -1;
    }
    *d = out;
    return 0;
}

int lens_trace(const Lens *lens, Vec2 *p, Vec2 *d, Vec2 *inside)
{
    if (surface(0, lens->r1, 1, lens->n, p, d) != 0) {
        return -1;
    }
    if (inside != NULL) {
        *inside = *p;
    }
    return surface(lens->thickness, lens->r2, lens->n, 1, p, d);
}

int lens_image(const Lens *lens, Vec2 object, double h, Vec2 *image)
{
    Vec2 p[2], d[2];
    for (int k = 0; k < 2; k++) {
        double dy = (k ? -h : h) - object.y, length = hypot(object.x, dy);
        p[k] = object;
        d[k] = (Vec2){-object.x / length, dy / length};
        if (lens_trace(lens, &p[k], &d[k], NULL) != 0) {
            return -1;
        }
    }
    double cross = d[0].x * d[1].y - d[0].y * d[1].x;
    double t = ((p[1].x - p[0].x) * d[1].y - (p[1].y - p[0].y) * d[1].x) / cross;
    *image = (Vec2){p[0].x + t * d[0].x, p[0].y + t * d[0].y};
    return 0;
}

int lens_focus(const Lens *lens, double h, double *x)
{
    Vec2 p = {-1, h}, d = {1, 0};
    if (lens_trace(lens, &p, &d, NULL) != 0) {
        return -1;
    }
    *x = p.x - p.y * d.x / d.y;
    return 0;
}

double lens_aberration(const Lens *lens, double s, double h)
{
    double n = lens->n, f = lens_focal_length(lens);
    /* (r2 + r1) / (r2 - r1), written so that one radius may be infinite */
    double q = (1 / lens->r1 + 1 / lens->r2) / (1 / lens->r1 - 1 / lens->r2);
    double p = 2 * f / s - 1; /* (s' - s) / (s' + s) */
    double bracket = (n + 2) / (n - 1) * q * q + 4 * (n + 1) * p * q +
                     (3 * n + 2) * (n - 1) * p * p + n * n * n / (n - 1);
    return h * h / (8 * f * f * f) * bracket / (n * (n - 1));
}

double lens_best_shape(double n, double p)
{
    return -2 * (n * n - 1) * p / (n + 2);
}

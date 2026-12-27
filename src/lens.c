/* A lens with spherical surfaces. Theory: docs/theory/02-thin-lens.md. */
#include "lens.h"

double lens_focal_length(const Lens *lens)
{
    (void)lens;
    return 0;
}

double lens_image_distance(double f, double s)
{
    (void)f, (void)s;
    return 0;
}

double lens_magnification(double f, double s)
{
    (void)f, (void)s;
    return 0;
}

int lens_trace(const Lens *lens, Vec2 *p, Vec2 *d, Vec2 *inside)
{
    (void)lens, (void)p, (void)d, (void)inside;
    return -1;
}

int lens_image(const Lens *lens, Vec2 object, double h, Vec2 *image)
{
    (void)lens, (void)object, (void)h;
    *image = (Vec2){0, 0};
    return -1;
}

int lens_focus(const Lens *lens, double h, double *x)
{
    (void)lens, (void)h;
    *x = 0;
    return -1;
}

double lens_aberration(const Lens *lens, double s, double h)
{
    (void)lens, (void)s, (void)h;
    return 0;
}

double lens_best_shape(double n, double p)
{
    (void)n, (void)p;
    return 0;
}

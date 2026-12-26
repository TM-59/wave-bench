/* Refraction at flat interfaces. Theory: docs/theory/01-refraction.md. */
#include "refraction.h"

#include <math.h>

int snell_angle(double n1, double n2, double theta1, double *theta2)
{
    double s = n1 * sin(theta1) / n2;
    if (fabs(s) > 1) {
        return -1;
    }
    *theta2 = asin(s);
    return 0;
}

double optical_path(double n1, double n2, Vec2 a, Vec2 b, double x)
{
    return n1 * hypot(x - a.x, a.y) + n2 * hypot(b.x - x, b.y);
}

double fermat_crossing(double n1, double n2, Vec2 a, Vec2 b)
{
    /* The optical path is convex in x and its minimum lies between the two end points. */
    const double ratio = 0.5 * (sqrt(5.0) - 1);
    double lo = fmin(a.x, b.x), hi = fmax(a.x, b.x);
    double x1 = hi - ratio * (hi - lo), x2 = lo + ratio * (hi - lo);
    double f1 = optical_path(n1, n2, a, b, x1), f2 = optical_path(n1, n2, a, b, x2);
    for (int i = 0; i < 200 && hi - lo > 1e-15 * (1 + fabs(lo)); i++) {
        if (f1 < f2) {
            hi = x2;
            x2 = x1;
            f2 = f1;
            x1 = hi - ratio * (hi - lo);
            f1 = optical_path(n1, n2, a, b, x1);
        } else {
            lo = x1;
            x1 = x2;
            f1 = f2;
            x2 = lo + ratio * (hi - lo);
            f2 = optical_path(n1, n2, a, b, x2);
        }
    }
    return 0.5 * (lo + hi);
}

int refract_vector(Vec2 d, Vec2 normal, double n1, double n2, Vec2 *out)
{
    double eta = n1 / n2;
    double cos1 = -(normal.x * d.x + normal.y * d.y);
    double k = 1 - eta * eta * (1 - cos1 * cos1);
    if (k < 0) {
        out->x = d.x + 2 * cos1 * normal.x;
        out->y = d.y + 2 * cos1 * normal.y;
        return 1;
    }
    double c = eta * cos1 - sqrt(k);
    out->x = eta * d.x + c * normal.x;
    out->y = eta * d.y + c * normal.y;
    return 0;
}

double critical_angle(double n1, double n2)
{
    return n1 > n2 ? asin(n2 / n1) : NAN;
}

Fresnel fresnel(double n1, double n2, double theta1)
{
    Fresnel f = {1, 1, 0, 0};
    double s2 = n1 * sin(theta1) / n2;
    if (s2 >= 1) {
        return f; /* total internal reflection */
    }
    double c1 = cos(theta1), c2 = sqrt(1 - s2 * s2);
    double rs = (n1 * c1 - n2 * c2) / (n1 * c1 + n2 * c2);
    double rp = (n2 * c1 - n1 * c2) / (n2 * c1 + n1 * c2);
    double ts = 2 * n1 * c1 / (n1 * c1 + n2 * c2);
    double tp = 2 * n1 * c1 / (n2 * c1 + n1 * c2);
    double beam = n2 * c2 / (n1 * c1); /* ratio of power per unit area of interface */
    f.rs = rs * rs;
    f.rp = rp * rp;
    f.ts = beam * ts * ts;
    f.tp = beam * tp * tp;
    return f;
}

double brewster_angle(double n1, double n2)
{
    return atan(n2 / n1);
}

double vec2_angle(Vec2 d, Vec2 axis)
{
    return atan2(fabs(d.x * axis.y - d.y * axis.x), d.x * axis.x + d.y * axis.y);
}

/* Depth of the top face of layer k (k >= 1): interface k sits below the layers 1 .. k - 1. */
static double top_of(const double *thickness, int k)
{
    double y = 0;
    for (int j = 1; j < k; j++) {
        y -= thickness[j];
    }
    return y;
}

RayPath trace_layers(const double *n, const double *thickness, int layers, double theta0,
                     Vec2 *points, int *segment_layer, int max_points)
{
    RayPath r = {0, 0, 0, {0, 0}};
    if (layers < 2 || max_points < 3) {
        return r;
    }
    Vec2 d = {sin(theta0), -cos(theta0)}, pos = {0, 0};
    points[0] = (Vec2){-d.x / -d.y, 1}; /* one unit above the stack, on the incident line */
    r.points = 1;
    int layer = 0;
    while (r.points + 1 < max_points) {
        /* pos is on the interface between `layer` and the next layer along d */
        if (segment_layer) {
            segment_layer[r.points - 1] = layer;
        }
        points[r.points++] = pos;
        int next = d.y < 0 ? layer + 1 : layer - 1;
        Vec2 normal = {0, d.y < 0 ? 1 : -1}, out;
        if (refract_vector(d, normal, n[layer], n[next], &out) == 0) {
            layer = next;
        } else {
            r.reflections++;
        }
        d = out;
        if ((layer == 0 && d.y > 0) || (layer == layers - 1 && d.y < 0)) {
            if (segment_layer) {
                segment_layer[r.points - 1] = layer;
            }
            points[r.points++] = (Vec2){pos.x + d.x / fabs(d.y), pos.y + d.y / fabs(d.y)};
            r.exit_layer = layer;
            break;
        }
        double target = d.y < 0 ? top_of(thickness, layer + 1) : top_of(thickness, layer);
        double step = (target - pos.y) / d.y;
        pos = (Vec2){pos.x + step * d.x, target};
    }
    r.exit_direction = d;
    return r;
}

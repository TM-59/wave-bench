/* A charged particle in given fields. Theory: docs/theory/05-charged-particle.md. */
#include "particle.h"

#include <math.h>

static const double PI = 3.14159265358979324;

static Vec3 add(Vec3 a, double k, Vec3 b)
{
    return (Vec3){a.x + k * b.x, a.y + k * b.y, a.z + k * b.z};
}

static Vec3 cross(Vec3 a, Vec3 b)
{
    return (Vec3){a.y * b.z - a.z * b.y, a.z * b.x - a.x * b.z, a.x * b.y - a.y * b.x};
}

static double dot(Vec3 a, Vec3 b)
{
    return a.x * b.x + a.y * b.y + a.z * b.z;
}

/* Boris's change of the velocity in the time dt with the fields at x. */
static Vec3 push(const Particle *p, const Field *f, Vec3 x, Vec3 v, double dt)
{
    double k = 0.5 * p->charge * dt / p->mass, here = k * (1 + f->gradient * x.y);
    Vec3 t = {here * f->b.x, here * f->b.y, here * f->b.z}; /* tan of half the angle, along b */
    v = add(v, k, f->e);
    v = add(v, 2 / (1 + dot(t, t)), cross(add(v, 1, cross(v, t)), t));
    return add(v, k, f->e);
}

void boris_start(const Particle *p, const Field *f, Motion *s, double dt)
{
    s->v = push(p, f, s->x, s->v, -0.5 * dt);
}

void boris_step(const Particle *p, const Field *f, Motion *s, double dt)
{
    s->v = push(p, f, s->x, s->v, dt);
    s->x = add(s->x, dt, s->v);
}

/* S15 */
double cyclotron_frequency(const Particle *p, double b)
{
    return fabs(p->charge) * b / p->mass;
}

double cyclotron_radius(const Particle *p, double speed, double b)
{
    return speed / cyclotron_frequency(p, b);
}

void measured_circle(const Particle *p, Vec3 b, Vec3 v, double dt, double *radius, double *period)
{
    const Field f = {{0, 0, 0}, b, 0};
    Motion s = {{0, 0, 0}, v};
    Vec3 middle = {0, 0, 0}, way = {0, 0, 0};
    double angle = 0;
    int steps = 0, half = 0; /* the three points are the start and those after half and all steps */
    boris_start(p, &f, &s, dt);
    while (half == 0 || steps < 2 * half) {
        Vec3 from = s.x, last = way;
        boris_step(p, &f, &s, dt);
        way = add(s.x, -1, from);
        steps++;
        if (steps > 1) {
            Vec3 n = cross(last, way);
            angle += atan2(sqrt(dot(n, n)), dot(last, way));
        }
        if (half == 0 && angle > 0.6 * PI) {
            half = steps;
            middle = s.x;
        }
    }
    /* circle through three points: the product of the sides over four times the area */
    Vec3 end = add(s.x, -1, middle), n = cross(middle, s.x);
    *radius = sqrt(dot(middle, middle) * dot(s.x, s.x) * dot(end, end) / dot(n, n)) / 2;
    *period = 2 * PI * (steps - 1) * dt / angle;
}

/* S16 */
Vec3 exb_drift(Vec3 e, Vec3 b)
{
    return add((Vec3){0, 0, 0}, 1 / dot(b, b), cross(e, b));
}

Vec3 measured_drift(const Particle *p, const Field *f, Vec3 v, int steps, int turns)
{
    double dt = 2 * tan(PI / steps) / cyclotron_frequency(p, sqrt(dot(f->b, f->b)));
    Motion s = {{0, 0, 0}, v};
    boris_start(p, f, &s, dt);
    for (long i = 0; i < (long)steps * turns; i++) {
        boris_step(p, f, &s, dt);
    }
    return add((Vec3){0, 0, 0}, 1 / (dt * steps * turns), s.x);
}

/* S17 */
double gradient_drift(const Particle *p, double speed, double b, double gradient)
{
    double r = cyclotron_radius(p, speed, b);
    return (p->charge > 0 ? -0.5 : 0.5) * speed * r * gradient;
}

double measured_gradient_drift(const Particle *p, const Field *f, double speed, int steps, int turns)
{
    double b = f->b.z, dt = 2 * PI / cyclotron_frequency(p, b) / steps;
    double r = cyclotron_radius(p, speed, b);
    /* the centre of the first turn is at y = 0 */
    Motion s = {{0, -r, 0}, {p->charge > 0 ? -speed : speed, 0, 0}};
    double first_x = 0, first_t = 0, x = 0, t = 0;
    int found = 0;
    boris_start(p, f, &s, dt);
    for (long i = 0; found <= turns; i++) {
        double before = s.v.y, from = s.x.x;
        boris_step(p, f, &s, dt);
        if (i > 0 && before < 0 && s.v.y >= 0) {
            /* v.y belongs to the middle of the steps: it passes zero at this part of the way from
             * the middle of the last step to that of this one, whose joint is at the time i dt */
            double part = before / (before - s.v.y) - 0.5;
            x = from + part * dt * s.v.x;
            t = (i + part) * dt;
            if (found++ == 0) {
                first_x = x;
                first_t = t;
            }
        }
    }
    return (x - first_x) / (t - first_t);
}

/* A charged particle in given fields. Theory: docs/theory/05-charged-particle.md. */
#include "particle.h"

void boris_start(const Particle *p, const Field *f, Motion *s, double dt)
{
    (void)p, (void)f, (void)s, (void)dt;
}

void boris_step(const Particle *p, const Field *f, Motion *s, double dt)
{
    (void)p, (void)f, (void)s, (void)dt;
}

double cyclotron_frequency(const Particle *p, double b)
{
    (void)p, (void)b;
    return 0;
}

double cyclotron_radius(const Particle *p, double speed, double b)
{
    (void)p, (void)speed, (void)b;
    return 0;
}

Vec3 exb_drift(Vec3 e, Vec3 b)
{
    (void)e, (void)b;
    return (Vec3){0, 0, 0};
}

double gradient_drift(const Particle *p, double speed, double b, double gradient)
{
    (void)p, (void)speed, (void)b, (void)gradient;
    return 0;
}

void measured_circle(const Particle *p, Vec3 b, Vec3 v, double dt, double *radius, double *period)
{
    (void)p, (void)b, (void)v, (void)dt;
    *radius = *period = 0;
}

Vec3 measured_drift(const Particle *p, const Field *f, Vec3 v, int steps, int turns)
{
    (void)p, (void)f, (void)v, (void)steps, (void)turns;
    return (Vec3){0, 0, 0};
}

double measured_gradient_drift(const Particle *p, const Field *f, double speed, int steps, int turns)
{
    (void)p, (void)f, (void)speed, (void)steps, (void)turns;
    return 0;
}

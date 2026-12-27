/* A charged particle in given electric and magnetic fields, far below the speed of light. SI units.
 * Theory: docs/theory/05-charged-particle.md. */
#ifndef PARTICLE_H
#define PARTICLE_H

#include "vec3.h"

typedef struct {
    double charge, mass; /* coulomb (with its sign), kg */
} Particle;

/* A uniform electric field and a magnetic field b (1 + gradient y). */
typedef struct {
    Vec3 e, b;       /* V/m, T */
    double gradient; /* 1/m; only with b along z, where the field is free of divergence */
} Field;

/* Position and velocity. Between steps the velocity belongs to the time half a step earlier. */
typedef struct {
    Vec3 x, v;
} Motion;

/* Take v back by half a step, from the time of x to where boris_step expects it. */
void boris_start(const Particle *p, const Field *f, Motion *s, double dt);

/* One step by Boris's method: half of the electric push, a rotation about b, the other half, then
 * the position. */
void boris_step(const Particle *p, const Field *f, Motion *s, double dt);

/* |charge| b / mass, rad/s, and the radius of the circle at this speed across the field. */
double cyclotron_frequency(const Particle *p, double b);
double cyclotron_radius(const Particle *p, double speed, double b);

/* The drift e x b / b^2 across both fields. */
Vec3 exb_drift(Vec3 e, Vec3 b);

/* The drift along x in the field b (1 + gradient y) in z, for a small radius. */
double gradient_drift(const Particle *p, double speed, double b, double gradient);

/* Radius and period of the circle with the velocity v in the field b, from the positions of one turn
 * in steps of dt. */
void measured_circle(const Particle *p, Vec3 b, Vec3 v, double dt, double *radius, double *period);

/* The mean velocity over whole turns of the given number of steps, starting with v. */
Vec3 measured_drift(const Particle *p, const Field *f, Vec3 v, int steps, int turns);

/* The mean velocity along x between the first and the last of the points with the smallest y, in a
 * field with a gradient. */
double measured_gradient_drift(const Particle *p, const Field *f, double speed, int steps, int turns);

#endif

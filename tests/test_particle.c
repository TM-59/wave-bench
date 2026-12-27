/* A charged particle against theory: docs/theory/05-charged-particle.md (S15-S17). The steps only
 * know the Lorentz force; the formulas are written out here again. */
#include "../src/particle.h"
#include "check.h"

#include <math.h>

static const double PI = 3.14159265358979324;

enum { KINDS = 3 };
static const Particle KIND[KINDS] = {
    {-1.602176634e-19, 9.1093837e-31},  /* electron */
    {1.602176634e-19, 1.67262192e-27},  /* proton */
    {3.204353268e-19, 6.64465734e-27}}; /* alpha particle */

static double length(Vec3 a)
{
    return sqrt(a.x * a.x + a.y * a.y + a.z * a.z);
}

/* S15: r = m v / q B and T = 2 pi m / q B, with 1000 steps per turn. */
static void test_cyclotron_circle(void)
{
    const Vec3 b[2] = {{0, 0, 0.1}, {0.6, 0, 0.8}}, v[2] = {{3e5, 0, 0}, {0, 2e6, 0}};
    for (int k = 0; k < KINDS; k++) {
        for (int i = 0; i < 2; i++) {
            double w = fabs(KIND[k].charge) * length(b[i]) / KIND[k].mass, r = length(v[i]) / w;
            double radius = 0, period = 0;
            measured_circle(&KIND[k], b[i], v[i], 2 * PI / w / 1000, &radius, &period);
            CHECK_REL(radius, r, 1e-5);
            CHECK_REL(period, 2 * PI / w, 1e-5);
            CHECK_REL(cyclotron_radius(&KIND[k], length(v[i]), length(b[i])), r, 1e-14);
            CHECK_REL(cyclotron_frequency(&KIND[k], length(b[i])), w, 1e-14);
        }
    }
}

/* S15: the error of long steps is known: the angle per step is 2 atan(w dt / 2). */
static void test_boris_error(void)
{
    for (int n = 10; n <= 160; n *= 4) {
        double w = 1.602176634e-19 * 0.1 / 1.67262192e-27, dt = 2 * PI / w / n, half = PI / n;
        double radius = 0, period = 0;
        measured_circle(&KIND[1], (Vec3){0, 0, 0.1}, (Vec3){3e5, 0, 0}, dt, &radius, &period);
        CHECK_REL(radius, 3e5 / w * sqrt(1 + half * half), 1e-11);
        CHECK_REL(period, PI * dt / atan(half), 1e-11);
    }
}

/* S15: no energy from the magnetic field, even with long steps and a field that varies. */
static void test_speed_is_constant(void)
{
    const Field f = {{0, 0, 0}, {0, 0, 0.1}, 20};
    Motion s = {{0, 0, 0}, {3e5, 1e5, 5e4}};
    double before = length(s.v), dt = 0.5 * KIND[1].mass / (KIND[1].charge * 0.1);
    boris_start(&KIND[1], &f, &s, dt);
    for (int i = 0; i < 100000; i++) {
        boris_step(&KIND[1], &f, &s, dt);
    }
    CHECK_REL(length(s.v), before, 1e-12);
    CHECK_REL(s.x.z, 5e4 * 100000 * dt, 1e-12);
}

/* S16: the drift is the same for all particles and speeds. */
static void test_exb_drift(void)
{
    /* e and b at right angles: e x b / b^2 = (0, -e bz, e by) / b^2 */
    const Field f = {{1000, 0, 0}, {0, 0.06, 0.08}, 0};
    const Vec3 want = {0, -1000 * 0.08 / 0.01, 1000 * 0.06 / 0.01};
    const Vec3 v[2] = {{0, 0, 0}, {4e5, 8e4, -6e4}}; /* at rest; across the magnetic field */
    for (int k = 0; k < KINDS; k++) {
        for (int i = 0; i < 2; i++) {
            Vec3 got = measured_drift(&KIND[k], &f, v[i], 100, 50);
            Vec3 miss = {got.x - want.x, got.y - want.y, got.z - want.z};
            CHECK_REL(length(got), 1e4, 1e-9);
            CHECK_LE(length(miss) / 1e4, 1e-9);
        }
    }
    Vec3 formula = exb_drift(f.e, f.b);
    CHECK_LE(fabs(formula.x) + fabs(formula.y - want.y) + fabs(formula.z - want.z), 1e-9);
}

/* S16: a particle with v = E / B passes crossed fields in a straight line, a faster one does not. */
static void test_velocity_filter(void)
{
    const Field f = {{0, 2e4, 0}, {0, 0, 0.1}, 0}; /* drift along +x with 2e5 m/s */
    double w = KIND[1].charge * 0.1 / KIND[1].mass;
    for (int k = 0; k < 2; k++) {
        double v = k ? 2.02e5 : 2e5, dt = 2 * PI / w / 1000, side = 0;
        Motion s = {{0, 0, 0}, {v, 0, 0}};
        boris_start(&KIND[1], &f, &s, dt);
        for (int i = 0; i < 1000; i++) {
            boris_step(&KIND[1], &f, &s, dt);
            side = fmax(side, fabs(s.x.y));
        }
        if (k) {
            CHECK_REL(side, 2 * 2e3 / w, 1e-5);
        } else {
            CHECK_LE(side / s.x.x, 1e-12);
        }
    }
}

/* S16: along b the electric field accelerates as if there were no magnetic field. */
static void test_acceleration_along_b(void)
{
    const Field f = {{0, 0, 500}, {0, 0, 0.1}, 0};
    Motion s = {{0, 0, 0}, {1e5, 0, 2e4}};
    double a = KIND[1].charge * 500 / KIND[1].mass, dt = 1e-8, t = 1000 * dt;
    boris_start(&KIND[1], &f, &s, dt);
    for (int i = 0; i < 1000; i++) {
        boris_step(&KIND[1], &f, &s, dt);
    }
    CHECK_REL(s.x.z, 2e4 * t + 0.5 * a * t * t, 1e-12);
}

/* S17: in a field that grows with y the circle does not close. */
static void test_gradient_drift(void)
{
    for (int k = 0; k < KINDS; k++) {
        double w = fabs(KIND[k].charge) * 0.1 / KIND[k].mass, speed = 2e5, r = speed / w;
        const Field f = {{0, 0, 0}, {0, 0, 0.1}, 0.01 / r};
        double want = (KIND[k].charge > 0 ? -1 : 1) * 0.5 * speed * 0.01;
        CHECK_REL(measured_gradient_drift(&KIND[k], &f, speed, 1000, 20), want, 1e-3);
        CHECK_REL(gradient_drift(&KIND[k], speed, 0.1, f.gradient), want, 1e-12);
    }
}

int main(void)
{
    RUN(test_cyclotron_circle);
    RUN(test_boris_error);
    RUN(test_speed_is_constant);
    RUN(test_exb_drift);
    RUN(test_velocity_filter);
    RUN(test_acceleration_along_b);
    RUN(test_gradient_drift);
    CHECK_DONE();
}

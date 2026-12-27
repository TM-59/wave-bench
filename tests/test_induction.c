/* Induction against theory: docs/theory/04-induction.md (S12-S14). The flux only knows the field
 * of a dipole; the formulas are written out here again. */
#include "../src/induction.h"
#include "check.h"

#include <math.h>

static const double PI = 3.14159265358979324;
static const double M = 0.5, A = 0.02; /* an 8 mm cube of NdFeB, 3.8 g; a ring of 4 cm */

static double flux_on_axis(double z)
{
    return MU0 * M * A * A / (2 * pow(A * A + z * z, 1.5));
}

/* S12: flux through the ring by quadrature, magnet on the axis. */
static void test_flux_through_a_coil(void)
{
    const double z[5] = {-0.06, -0.02, 0.01, 0.02, 0.1};
    for (int i = 0; i < 5; i++) {
        CHECK_REL(coil_flux((Vec3){0, 0, M}, (Vec3){0, 0, z[i]}, A), flux_on_axis(z[i]), 1e-9);
        CHECK_REL(axial_flux(M, z[i], A), flux_on_axis(z[i]), 1e-12);
    }
}

/* S12: EMF from the change of the flux and from the force on the charges, on and off the axis. */
static void test_emf_is_the_change_of_flux(void)
{
    const Vec3 m[3] = {{0, 0, M}, {0, 0, M}, {0.3, 0.2, 0.35}};
    const Vec3 at[3] = {{0, 0, 0.012}, {0.008, 0.003, -0.015}, {-0.005, 0.01, 0.02}};
    const Vec3 v[3] = {{0, 0, 1.5}, {0, 0, 1.5}, {0.4, -0.7, 1.1}};
    for (int i = 0; i < 3; i++) {
        CHECK_REL(coil_emf(m[i], at[i], v[i], A), coil_motional_emf(m[i], at[i], v[i], A), 1e-7);
    }
    double z = at[0].z, want = 1.5 * MU0 * M * A * A * z * v[0].z / pow(A * A + z * z, 2.5);
    CHECK_REL(coil_emf(m[0], at[0], v[0], A), want, 1e-7);
    CHECK_REL(axial_emf(M, z, v[0].z, A), want, 1e-12);
}

/* S13: the pulse of a magnet that passes at a constant speed. */
static void test_emf_pulse(void)
{
    enum { N = 4000 };
    for (int k = 0; k < 2; k++) {
        double v = k ? 4 : 0.5, dz = 0.4 / N, half = 0, all = 0, top = 0, where = 0;
        for (int i = 0; i <= N; i++) {
            double z = -0.2 + i * dz;
            double e = coil_emf((Vec3){0, 0, M}, (Vec3){0, 0, z}, (Vec3){0, 0, v}, A);
            double w = (i == 0 || i == N ? 1 : i % 2 ? 4 : 2) * dz / v / 3;
            all += w * e;
            half += i < N / 2 ? w * e : i == N / 2 ? 0.5 * w * e : 0;
            if (e > top) {
                top = e;
                where = z;
            }
        }
        CHECK_REL(top, 1.5 * MU0 * M * v / (A * A) * 0.5 * pow(0.8, 2.5), 1e-4);
        CHECK_LE(fabs(where - 0.5 * A), dz);
        CHECK_REL(half, flux_on_axis(-0.2) - flux_on_axis(0), 1e-6);
        CHECK_LE(fabs(all / half), 1e-6);
    }
}

/* S14: force and terminal speed in a copper tube. */
static void test_magnetic_braking(void)
{
    const Brake b = {M, 0.00375, 0.008, 0.001, 5.96e7, 9.81};
    double k = 45.0 / 1024 * MU0 * MU0 * M * M * b.conductivity * b.wall / pow(b.radius, 4);
    CHECK_REL(brake_coefficient(&b, 0.002, 0), k, 1e-5);
    CHECK_REL(brake_coefficient(&b, 0.002, 0.0007), k, 1e-5);
    CHECK_REL(brake_terminal_speed(&b), b.mass * b.gravity / k, 1e-12);
    double tau = b.mass / k;
    for (int i = 1; i <= 3; i++) {
        double t = i == 3 ? 20 * tau : i * tau;
        BrakeState s = brake_fall(&b, 0.002, t, tau / 50);
        CHECK_REL(s.speed, b.mass * b.gravity / k * (1 - exp(-t / tau)), 1e-5);
        CHECK_REL(0.5 * b.mass * s.speed * s.speed + s.heat, b.mass * b.gravity * s.distance, 1e-6);
    }
}

/* S12: the field of the dipole on and beside its axis. */
static void test_dipole_field(void)
{
    Vec3 on = dipole_field((Vec3){0, 0, M}, (Vec3){0, 0, 0.1});
    Vec3 side = dipole_field((Vec3){0, 0, M}, (Vec3){0.06, 0.08, 0});
    CHECK_REL(on.z, MU0 * M / (2 * PI * 1e-3), 1e-12);
    CHECK_REL(side.z, -MU0 * M / (4 * PI * 1e-3), 1e-12);
    CHECK_LE(fabs(on.x) + fabs(on.y) + fabs(side.x) + fabs(side.y), 1e-20);
}

int main(void)
{
    RUN(test_dipole_field);
    RUN(test_flux_through_a_coil);
    RUN(test_emf_is_the_change_of_flux);
    RUN(test_emf_pulse);
    RUN(test_magnetic_braking);
    CHECK_DONE();
}

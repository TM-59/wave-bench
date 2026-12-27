/* A magnet and conducting rings. Theory: docs/theory/04-induction.md. */
#include "induction.h"

#include "ode.h"

#include <math.h>

static const double PI = 3.14159265358979324;

/* S12 */
Vec3 dipole_field(Vec3 m, Vec3 at)
{
    double r2 = at.x * at.x + at.y * at.y + at.z * at.z, r5 = r2 * r2 * sqrt(r2);
    double k = MU0 / (4 * PI) / r5, along = 3 * (m.x * at.x + m.y * at.y + m.z * at.z);
    return (Vec3){k * (along * at.x - r2 * m.x), k * (along * at.y - r2 * m.y),
                  k * (along * at.z - r2 * m.z)};
}

/* The flux through the hemisphere below (side = -1) or above the ring: Boole's rule in
 * the angle from the pole, equal steps around the axis. */
static double cap_flux(Vec3 m, Vec3 magnet, double a, int side)
{
    enum { RINGS = 64, AROUND = 64 };
    double sum = 0;
    for (int i = 0; i <= RINGS; i++) {
        /* from the pole to the ring */
        double theta = 0.5 * PI * i / RINGS, part = 0;
        for (int j = 0; j < AROUND; j++) {
            double phi = 2 * PI * j / AROUND;
            Vec3 n = {sin(theta) * cos(phi), sin(theta) * sin(phi), side * cos(theta)};
            Vec3 b = dipole_field(m, (Vec3){a * n.x - magnet.x, a * n.y - magnet.y, a * n.z - magnet.z});
            part += side * (b.x * n.x + b.y * n.y + b.z * n.z);
        }
        sum += (i == 0 || i == RINGS ? 7 : i % 4 == 0 ? 14 : i % 2 ? 32 : 12) * part * sin(theta);
    }
    return sum * 2.0 / 45 * (0.5 * PI / RINGS) * (2 * PI / AROUND) * a * a;
}

double coil_flux(Vec3 m, Vec3 magnet, double a)
{
    return cap_flux(m, magnet, a, magnet.z > 0 ? -1 : 1);
}

double coil_emf(Vec3 m, Vec3 magnet, Vec3 v, double a)
{
    double speed = sqrt(v.x * v.x + v.y * v.y + v.z * v.z), dt = 0.001 * a / speed, flux[4];
    const double at[4] = {-2, -1, 1, 2};
    int side = magnet.z > 0 ? -1 : 1; /* the same surface for all four points */
    for (int i = 0; i < 4; i++) {
        double t = at[i] * dt;
        flux[i] = cap_flux(m, (Vec3){magnet.x + t * v.x, magnet.y + t * v.y, magnet.z + t * v.z}, a, side);
    }
    return -(flux[0] - 8 * flux[1] + 8 * flux[2] - flux[3]) / (12 * dt);
}

double coil_motional_emf(Vec3 m, Vec3 magnet, Vec3 v, double a)
{
    enum { AROUND = 256 };
    double sum = 0;
    for (int j = 0; j < AROUND; j++) {
        double phi = 2 * PI * j / AROUND, c = cos(phi), s = sin(phi);
        Vec3 b = dipole_field(m, (Vec3){a * c - magnet.x, a * s - magnet.y, -magnet.z});
        /* u x b with u = -v, along dl = (-s, c, 0) a dphi */
        double x = -(v.y * b.z - v.z * b.y), y = -(v.z * b.x - v.x * b.z);
        sum += -s * x + c * y;
    }
    return sum * a * 2 * PI / AROUND;
}

double axial_flux(double m, double z, double a)
{
    double r2 = a * a + z * z;
    return 0.5 * MU0 * m * a * a / (r2 * sqrt(r2));
}

double axial_emf(double m, double z, double v, double a)
{
    double r2 = a * a + z * z;
    return 1.5 * MU0 * m * a * a * z * v / (r2 * r2 * sqrt(r2));
}

/* S14 */
double brake_coefficient(const Brake *b, double spacing, double offset)
{
    double resistance = 2 * PI * b->radius / (b->conductivity * b->wall * spacing), sum = 0;
    int n = (int)ceil(20 * b->radius / spacing);
    for (int i = -n; i <= n; i++) {
        double e = axial_emf(b->moment, i * spacing + offset, 1, b->radius);
        sum += e * e;
    }
    return sum / resistance;
}

double brake_terminal_speed(const Brake *b)
{
    double k = MU0 * b->moment / (b->radius * b->radius);
    return b->mass * b->gravity / (45.0 / 1024 * k * k * b->conductivity * b->wall);
}

typedef struct {
    const Brake *b;
    double spacing;
} Fall;

/* y = {speed, distance, heat} */
static void fall_rhs(const void *p, const double *y, double *dy)
{
    const Fall *f = p;
    double k = brake_coefficient(f->b, f->spacing, remainder(y[1], f->spacing));
    dy[0] = f->b->gravity - k * y[0] / f->b->mass;
    dy[1] = y[0];
    dy[2] = k * y[0] * y[0];
}

BrakeState brake_fall(const Brake *b, double spacing, double t, double dt)
{
    Fall f = {b, spacing};
    double y[3] = {0, 0, 0};
    long n = lround(t / dt);
    for (long i = 0; i < n; i++) {
        ode_rk4(fall_rhs, &f, 3, y, t / (double)n);
    }
    return (BrakeState){y[0], y[1], y[2]};
}

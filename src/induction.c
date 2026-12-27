/* A magnet and conducting rings. Theory: docs/theory/04-induction.md. */
#include "induction.h"

Vec3 dipole_field(Vec3 m, Vec3 at)
{
    (void)m, (void)at;
    return (Vec3){0, 0, 0};
}

double coil_flux(Vec3 m, Vec3 magnet, double a)
{
    (void)m, (void)magnet, (void)a;
    return 0;
}

double coil_emf(Vec3 m, Vec3 magnet, Vec3 v, double a)
{
    (void)m, (void)magnet, (void)v, (void)a;
    return 0;
}

double coil_motional_emf(Vec3 m, Vec3 magnet, Vec3 v, double a)
{
    (void)m, (void)magnet, (void)v, (void)a;
    return 0;
}

double axial_flux(double m, double z, double a)
{
    (void)m, (void)z, (void)a;
    return 0;
}

double axial_emf(double m, double z, double v, double a)
{
    (void)m, (void)z, (void)v, (void)a;
    return 0;
}

double brake_coefficient(const Brake *b, double spacing, double offset)
{
    (void)b, (void)spacing, (void)offset;
    return 0;
}

double brake_terminal_speed(const Brake *b)
{
    (void)b;
    return 0;
}

BrakeState brake_fall(const Brake *b, double spacing, double t, double dt)
{
    (void)b, (void)spacing, (void)t, (void)dt;
    return (BrakeState){0, 0, 0};
}

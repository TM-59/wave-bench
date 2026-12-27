/* A small magnet (a point dipole) moving near conducting rings. SI units; the axis of the rings
 * is z. Theory: docs/theory/04-induction.md. */
#ifndef INDUCTION_H
#define INDUCTION_H

typedef struct {
    double x, y, z;
} Vec3;

/* The vacuum permeability in N/A^2 (4 pi 1e-7 to nine digits). */
#define MU0 1.25663706e-6

/* The field at a point relative to a dipole with the moment m (A m^2). */
Vec3 dipole_field(Vec3 m, Vec3 at);

/* The flux in +z through the ring of radius a around the origin in the plane z = 0, by quadrature of
 * the field of the dipole m at the point magnet over the hemisphere that ends in the ring and
 * bulges away from the magnet. */
double coil_flux(Vec3 m, Vec3 magnet, double a);

/* The EMF -dflux/dt while the magnet moves with the velocity v (m/s), from the change of coil_flux
 * over a short way. */
double coil_emf(Vec3 m, Vec3 magnet, Vec3 v, double a);

/* The same EMF from the force on the charges of a ring that moves past the magnet at rest: the
 * line integral of (-v) x B along the ring. */
double coil_motional_emf(Vec3 m, Vec3 magnet, Vec3 v, double a);

/* The flux and the EMF for a magnet on the axis at the height z above the ring, pointing along the
 * axis and moving with dz/dt = v. */
double axial_flux(double m, double z, double a);
double axial_emf(double m, double z, double v, double a);

/* A magnet falling along the axis of a conducting tube with a thin wall. */
typedef struct {
    double moment, mass; /* A m^2, kg */
    double radius, wall; /* of the tube, m */
    double conductivity; /* S/m */
    double gravity;      /* m/s^2 */
} Brake;

/* The braking force over the speed, from the EMFs in rings of the length spacing that make up the
 * tube, with the magnet at the distance offset from the centre of one of them. */
double brake_coefficient(const Brake *b, double spacing, double offset);

/* The speed at which the braking force carries the weight, from the closed form. */
double brake_terminal_speed(const Brake *b);

typedef struct {
    double speed, distance, heat; /* heat: energy lost in the rings, J */
} BrakeState;

/* Let the magnet fall from rest for a time t in steps dt through rings of the length spacing. */
BrakeState brake_fall(const Brake *b, double spacing, double t, double dt);

#endif

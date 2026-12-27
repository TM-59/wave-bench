/* The classical fourth-order Runge-Kutta step for y' = f(y), shared by the models. */
#ifndef ODE_H
#define ODE_H

enum { ODE_MAX = 8 };

/* The right-hand side: dy = f(y) with the model's parameters behind p. */
typedef void (*OdeRhs)(const void *p, const double *y, double *dy);

/* One step of length dt of a system of n <= ODE_MAX equations, in place. */
void ode_rk4(OdeRhs f, const void *p, int n, double *y, double dt);

#endif

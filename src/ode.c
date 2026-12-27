/* The classical fourth-order Runge-Kutta step. */
#include "ode.h"

void ode_rk4(OdeRhs f, const void *p, int n, double *y, double dt)
{
    double k1[ODE_MAX], k2[ODE_MAX], k3[ODE_MAX], k4[ODE_MAX], w[ODE_MAX];
    f(p, y, k1);
    for (int i = 0; i < n; i++) {
        w[i] = y[i] + 0.5 * dt * k1[i];
    }
    f(p, w, k2);
    for (int i = 0; i < n; i++) {
        w[i] = y[i] + 0.5 * dt * k2[i];
    }
    f(p, w, k3);
    for (int i = 0; i < n; i++) {
        w[i] = y[i] + dt * k3[i];
    }
    f(p, w, k4);
    for (int i = 0; i < n; i++) {
        y[i] += dt / 6 * (k1[i] + 2 * k2[i] + 2 * k3[i] + k4[i]);
    }
}

/* The series RLC circuit. Theory: docs/theory/03-rlc.md. */
#include "rlc.h"

#include "ode.h"

#include <math.h>

static const double PI = 3.14159265358979324;
enum { STEPS = 200 }; /* per period of the source, or of the free oscillation */

double rlc_resonance(const Rlc *k)
{
    return 1 / sqrt(k->l * k->c);
}

double rlc_quality(const Rlc *k)
{
    return sqrt(k->l / k->c) / k->r;
}

static double reactance(const Rlc *k)
{
    return k->omega * k->l - 1 / (k->omega * k->c);
}

double rlc_current(const Rlc *k)
{
    return k->v0 / hypot(k->r, reactance(k));
}

double rlc_phase(const Rlc *k)
{
    return atan2(reactance(k), k->r);
}

/* S09 */
void rlc_rhs(const void *p, const double *y, double *dy)
{
    const Rlc *k = p;
    dy[0] = y[1];
    dy[1] = (k->v0 * cos(y[2]) - k->r * y[1] - y[0] / k->c) / k->l;
    dy[2] = k->omega;
}

RlcSteady rlc_measure(const Rlc *k)
{
    double y[3] = {0, 0, 0}, dt = 2 * PI / k->omega / STEPS;
    long wait = (long)ceil(40 * 2 * k->l / k->r / (STEPS * dt));
    for (long i = 0; i < wait * STEPS; i++) {
        ode_rk4(rlc_rhs, k, 3, y, dt);
    }
    double ic = 0, is = 0, qc = 0, qs = 0, power = 0;
    for (int i = 0; i < STEPS; i++) {
        double c = cos(y[2]), s = sin(y[2]);
        ic += y[1] * c;
        is += y[1] * s;
        qc += y[0] * c;
        qs += y[0] * s;
        power += k->v0 * c * y[1];
        ode_rk4(rlc_rhs, k, 3, y, dt);
    }
    return (RlcSteady){2 * hypot(ic, is) / STEPS, atan2(is, ic), 2 * hypot(qc, qs) / STEPS / k->c,
                       power / STEPS};
}

/* S10 */
static double height(const Rlc *k, double omega, int capacitor)
{
    Rlc at = *k;
    at.omega = omega;
    RlcSteady m = rlc_measure(&at);
    return capacitor ? m.capacitor : m.current;
}

double rlc_measured_peak(const Rlc *k, int capacitor)
{
    const double g = 0.61803398874989485;
    double w0 = rlc_resonance(k), lo = 0.5 * w0, hi = 1.5 * w0;
    double a = hi - g * (hi - lo), b = lo + g * (hi - lo);
    double ya = height(k, a, capacitor), yb = height(k, b, capacitor);
    while (hi - lo > 2e-8 * w0) {
        if (ya > yb) {
            hi = b;
            b = a;
            yb = ya;
            a = hi - g * (hi - lo);
            ya = height(k, a, capacitor);
        } else {
            lo = a;
            a = b;
            ya = yb;
            b = lo + g * (hi - lo);
            yb = height(k, b, capacitor);
        }
    }
    return 0.5 * (lo + hi);
}

void rlc_measured_half_power(const Rlc *k, double *below, double *above)
{
    double peak = rlc_measured_peak(k, 0), half = height(k, peak, 0) * sqrt(0.5);
    double width = k->r / k->l;
    for (int side = 0; side < 2; side++) {
        /* in: more than half power, out: less; three widths away the power is below 1/10 */
        double in = peak, out = side ? peak + 3 * width : peak / (1 + 3 * width / peak);
        for (int i = 0; i < 40; i++) {
            double mid = 0.5 * (in + out);
            if (height(k, mid, 0) > half) {
                in = mid;
            } else {
                out = mid;
            }
        }
        *(side ? above : below) = 0.5 * (in + out);
    }
}

/* S11: the time within the step dt after which the current, or its derivative, is zero. */
static double zero_time(const Rlc *k, const double *from, double dt, int derivative)
{
    double lo = 0, hi = dt, y[3], dy[3];
    rlc_rhs(k, from, dy);
    double sign = derivative ? dy[1] : from[1];
    for (int i = 0; i < 60; i++) {
        double mid = 0.5 * (lo + hi);
        y[0] = from[0], y[1] = from[1], y[2] = 0;
        ode_rk4(rlc_rhs, k, 3, y, mid);
        rlc_rhs(k, y, dy);
        if ((derivative ? dy[1] : y[1]) * sign > 0) {
            lo = mid;
        } else {
            hi = mid;
        }
    }
    return 0.5 * (lo + hi);
}

void rlc_ring_down(const Rlc *k, int periods, double *omega, double *decay)
{
    Rlc free = *k;
    free.v0 = free.omega = 0;
    double y[3] = {k->c, 0, 0}, dy[3], dt = 2 * PI / rlc_resonance(k) / STEPS;
    double zero[2] = {0, 0}, top[2] = {0, 0}, size[2] = {0, 0};
    int zeros = 0, tops = 0, last = 2 * periods; /* two of each per period */
    for (long i = 0; zeros <= last || tops <= last; i++) {
        double from[3] = {y[0], y[1], 0};
        rlc_rhs(&free, from, dy);
        double slope = dy[1];
        ode_rk4(rlc_rhs, &free, 3, y, dt);
        rlc_rhs(&free, y, dy);
        if (i > 0 && from[1] * y[1] <= 0) {
            double t = dt * i + zero_time(&free, from, dt, 0);
            zero[zeros > 0] = zeros <= last ? t : zero[1];
            zeros++;
        }
        if (slope * dy[1] <= 0) {
            double at = zero_time(&free, from, dt, 1);
            ode_rk4(rlc_rhs, &free, 3, from, at);
            if (tops <= last) {
                top[tops > 0] = dt * i + at;
                size[tops > 0] = fabs(from[1]);
            }
            tops++;
        }
    }
    *omega = PI * last / (zero[1] - zero[0]);
    *decay = log(size[0] / size[1]) / (top[1] - top[0]);
}

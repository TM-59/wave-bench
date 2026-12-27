/* The series RLC circuit. Theory: docs/theory/03-rlc.md. */
#include "rlc.h"

double rlc_resonance(const Rlc *k)
{
    (void)k;
    return 0;
}

double rlc_quality(const Rlc *k)
{
    (void)k;
    return 0;
}

double rlc_current(const Rlc *k)
{
    (void)k;
    return 0;
}

double rlc_phase(const Rlc *k)
{
    (void)k;
    return 0;
}

void rlc_rhs(const void *k, const double *y, double *dy)
{
    (void)k, (void)y;
    dy[0] = dy[1] = dy[2] = 0;
}

RlcSteady rlc_measure(const Rlc *k)
{
    (void)k;
    return (RlcSteady){0, 0, 0, 0};
}

double rlc_measured_peak(const Rlc *k, int capacitor)
{
    (void)k, (void)capacitor;
    return 0;
}

void rlc_measured_half_power(const Rlc *k, double *below, double *above)
{
    (void)k;
    *below = *above = 0;
}

void rlc_ring_down(const Rlc *k, int periods, double *omega, double *decay)
{
    (void)k, (void)periods;
    *omega = *decay = 0;
}

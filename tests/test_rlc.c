/* The series RLC circuit against theory: docs/theory/03-rlc.md (S09-S11). The runs only know
 * Kirchhoff's law; the formulas are written out here again. */
#include "../src/ode.h"
#include "../src/rlc.h"
#include "check.h"

#include <math.h>

static const double PI = 3.14159265358979324;

/* 10 mH and 1 uF: omega0 = 1e4 rad/s; Q = 50, 10, 2 */
enum { CASES = 3 };
static const double R[CASES] = {2, 10, 50};
static const double L = 0.01, C = 1e-6;

/* The integrator: error of one period of an oscillator, in proportion to dt^4. */
static void test_rk4_order(void)
{
    double error[2];
    for (int k = 0; k < 2; k++) {
        Rlc free = {0, 1, 1, 0, 0};
        double y[3] = {1, 0, 0};
        int n = 100 << k;
        for (int i = 0; i < n; i++) {
            ode_rk4(rlc_rhs, &free, 3, y, 2 * PI / n);
        }
        error[k] = hypot(y[0] - 1, y[1]);
    }
    CHECK_REL(log2(error[0] / error[1]), 4, 0.05);
}

/* S09: amplitude, phase and power below, at and above resonance. */
static void test_rlc_steady_state(void)
{
    const double w[5] = {0.5, 0.98, 1, 1.05, 2};
    for (int i = 0; i < CASES; i++) {
        for (int j = 0; j < 5; j++) {
            Rlc k = {R[i], L, C, 5, w[j] * 1e4};
            double x = k.omega * L - 1 / (k.omega * C), z = sqrt(R[i] * R[i] + x * x);
            RlcSteady m = rlc_measure(&k);
            CHECK_REL(m.current, 5 / z, 1e-5);
            CHECK_LE(fabs(m.phase - atan(x / R[i])), 1e-5);
            CHECK_REL(m.capacitor, 5 / z / (k.omega * C), 1e-5);
            CHECK_REL(m.power, 0.5 * R[i] * (5 / z) * (5 / z), 2e-5);
            CHECK_REL(rlc_current(&k), 5 / z, 1e-12);
            CHECK_LE(fabs(rlc_phase(&k) - atan(x / R[i])), 1e-12);
        }
    }
}

/* S10: the peak lies at 1 / sqrt(LC) for every resistance. */
static void test_rlc_resonance_frequency(void)
{
    for (int i = 0; i < CASES; i++) {
        Rlc k = {R[i], L, C, 5, 0};
        CHECK_REL(rlc_measured_peak(&k, 0), 1e4, 1e-6);
        CHECK_REL(rlc_resonance(&k), 1e4, 1e-14);
    }
}

/* S10: omega0 over the width at half power is Q. */
static void test_rlc_width(void)
{
    for (int i = 0; i < CASES; i++) {
        Rlc k = {R[i], L, C, 5, 0};
        double below = 0, above = 0;
        rlc_measured_half_power(&k, &below, &above);
        CHECK_REL(above - below, R[i] / L, 1e-4);
        CHECK_REL(1e4 / (above - below), sqrt(L / C) / R[i], 1e-4);
        CHECK_REL(sqrt(above * below), 1e4, 1e-5);
        CHECK_REL(rlc_quality(&k), sqrt(L / C) / R[i], 1e-14);
    }
}

/* S10: the voltage on the capacitor peaks lower, and at the resonance it is Q times the source. */
static void test_rlc_capacitor_peak(void)
{
    for (int i = 0; i < CASES; i++) {
        Rlc k = {R[i], L, C, 5, 0};
        double q = 100 / R[i];
        CHECK_REL(rlc_measured_peak(&k, 1), 1e4 * sqrt(1 - 1 / (2 * q * q)), 1e-6);
        k.omega = 1e4;
        CHECK_REL(rlc_measure(&k).capacitor, 5 * q, 1e-5);
    }
}

/* S11: frequency and decay of the free circuit. */
static void test_rlc_ring_down(void)
{
    for (int i = 0; i < CASES; i++) {
        Rlc k = {R[i], L, C, 0, 0};
        double omega = 0, decay = 0, rate = R[i] / (2 * L);
        rlc_ring_down(&k, 5, &omega, &decay);
        CHECK_REL(omega, sqrt(1e8 - rate * rate), 1e-6);
        CHECK_REL(decay, rate, 1e-6);
    }
}

int main(void)
{
    RUN(test_rk4_order);
    RUN(test_rlc_steady_state);
    RUN(test_rlc_resonance_frequency);
    RUN(test_rlc_width);
    RUN(test_rlc_capacitor_peak);
    RUN(test_rlc_ring_down);
    CHECK_DONE();
}

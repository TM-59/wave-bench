/* Figures and measured values of docs/theory/03-rlc.md. */
#include "../src/ode.h"
#include "../src/rlc.h"
#include "../src/svg.h"
#include "figs.h"

#include <math.h>
#include <stdio.h>

enum { CASES = 3 };
static const double R[CASES] = {2, 10, 50};
static const char *const COLOR[CASES] = {"#d62728", "#2ca02c", "#1f77b4"};
static const char *const NAME[CASES] = {"Q = 50", "Q = 10", "Q = 2"};

/* S09, S10: amplitude and phase against the frequency. */
static int curves(void)
{
    enum { M = 401, D = 21 };
    static double x[M], amp[CASES][M], lag[CASES][M];
    double dx[D], da[CASES][D], dl[CASES][D], hx[2] = {0.5, 1.5}, hy[2] = {sqrt(0.5), sqrt(0.5)};
    Series a[2 * CASES + 1], b[2 * CASES + 1];
    for (int i = 0; i < CASES; i++) {
        for (int j = 0; j < M; j++) {
            Rlc k = {R[i], 0.01, 1e-6, R[i], 1e4 * (x[j] = 0.5 + 0.0025 * j)};
            amp[i][j] = rlc_current(&k);
            lag[i][j] = rlc_phase(&k) * 57.29577951308232;
        }
        for (int j = 0; j < D; j++) {
            Rlc k = {R[i], 0.01, 1e-6, R[i], 1e4 * (dx[j] = 0.5 + 0.05 * j)};
            RlcSteady m = rlc_measure(&k);
            da[i][j] = m.current;
            dl[i][j] = m.phase * 57.29577951308232;
        }
        Rlc k = {R[i], 0.01, 1e-6, 5, 0};
        double below, above;
        rlc_measured_half_power(&k, &below, &above);
        fprintf(values, "| rlc resonance | R = %.0f ohm | current peak at %.4f rad/s, half power at %.3f and "
                        "%.3f, omega0 / width = %.6f; capacitor peak at %.3f |\n", R[i],
                rlc_measured_peak(&k, 0), below, above, 1e4 / (above - below), rlc_measured_peak(&k, 1));
        a[i] = (Series){NAME[i], x, amp[i], M, COLOR[i], SVG_LINE};
        a[CASES + i] = (Series){i ? NULL : "runs", dx, da[i], D, COLOR[i], SVG_DOTS};
        b[i] = (Series){NAME[i], x, lag[i], M, COLOR[i], SVG_LINE};
        b[CASES + i] = (Series){i ? NULL : "runs", dx, dl[i], D, COLOR[i], SVG_DOTS};
    }
    a[2 * CASES] = (Series){"half power", hx, hy, 2, "#888888", SVG_LINE};
    Chart ca = {"Resonance of a series RLC circuit", "omega / omega0", "current amplitude / (V0 / R)", 0.5, 1.5,
                0, 1.6, NULL, 0, 4};
    Chart cb = {"Lag of the current behind the source", "omega / omega0", "phase (degrees)", 0.5, 1.5, -100,
                100, NULL, 0, 4};
    return svg_plot(fig_path("rlc-resonance.svg"), &ca, a, 2 * CASES + 1) |
           svg_plot(fig_path("rlc-phase.svg"), &cb, b, 2 * CASES);
}

/* S11: the free circuit. */
static int ringing(void)
{
    enum { M = 1000 };
    static double t[M + 1], y[CASES][M + 1], envelope[2][M + 1];
    Series s[CASES + 2];
    for (int i = 0; i < CASES; i++) {
        Rlc k = {R[i], 0.01, 1e-6, 0, 0};
        double w[3] = {-1e-6, 0, 0}, omega, decay; /* charged to 1 V: I = 10 mA x sin at first */
        for (int j = 0; j <= M; j++) {
            t[j] = 0.005 * j;
            y[i][j] = w[1] * 1e3;
            ode_rk4(rlc_rhs, &k, 3, w, 5e-6);
        }
        rlc_ring_down(&k, 5, &omega, &decay);
        fprintf(values, "| rlc ringing | R = %.0f ohm | omega = %.5f rad/s, decay rate %.6f 1/s |\n", R[i],
                omega, decay);
        s[i] = (Series){NAME[i], t, y[i], M + 1, COLOR[i], SVG_LINE};
    }
    for (int j = 0; j <= M; j++) {
        envelope[0][j] = 10 * exp(-0.5 * t[j]);
        envelope[1][j] = -envelope[0][j];
    }
    s[CASES] = (Series){"envelope for Q = 10", t, envelope[0], M + 1, "#888888", SVG_LINE};
    s[CASES + 1] = (Series){NULL, t, envelope[1], M + 1, "#888888", SVG_LINE};
    Chart c = {"Discharge of 1 uF at 1 V through 10 mH", "t (ms)", "current (mA)", 0, 5, -10, 15, NULL, 0, 5};
    return svg_plot(fig_path("rlc-ringing.svg"), &c, s, CASES + 2);
}

int figs_rlc(void)
{
    return curves() | ringing();
}

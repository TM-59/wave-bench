/* Figures and measured values of docs/theory/04-induction.md. */
#include "../src/induction.h"
#include "../src/svg.h"
#include "figs.h"

#include <math.h>
#include <stdio.h>

static const double M = 0.5, A = 0.02;
static const Brake TUBE = {0.5, 0.00375, 0.008, 0.001, 5.96e7, 9.81};

/* S12: flux against the position. */
static int flux(void)
{
    enum { N = 201, D = 25 };
    static double x[N], y[N];
    double dx[D], on[D], off[D];
    for (int i = 0; i < N; i++) {
        x[i] = -60 + 0.6 * i;
        y[i] = axial_flux(M, x[i] / 1e3, A) * 1e6;
    }
    for (int i = 0; i < D; i++) {
        dx[i] = -60 + 5.0 * i;
        on[i] = coil_flux((Vec3){0, 0, M}, (Vec3){0, 0, dx[i] / 1e3}, A) * 1e6;
        off[i] = coil_flux((Vec3){0, 0, M}, (Vec3){0.008, 0, dx[i] / 1e3}, A) * 1e6;
    }
    fprintf(values, "| induction flux | magnet in the ring | on the axis %.6f uWb, 8 mm beside it %.6f uWb |\n",
            on[D / 2], off[D / 2]);
    Vec3 m = {0.3, 0.2, 0.35}, at = {-0.005, 0.01, 0.02}, v = {0.4, -0.7, 1.1};
    fprintf(values, "| induction flux | tilted magnet on a slanting path | EMF %.9f mV from the flux, %.9f mV "
                    "from the force |\n", coil_emf(m, at, v, A) * 1e3, coil_motional_emf(m, at, v, A) * 1e3);
    Series s[3] = {{"formula, on the axis", x, y, N, "#555555", SVG_LINE},
                   {"integral, on the axis", dx, on, D, "#d62728", SVG_DOTS},
                   {"integral, 8 mm beside it", dx, off, D, "#1f77b4", SVG_DOTS}};
    Chart c = {"Flux of a magnet through a ring of 4 cm", "position z of the magnet (mm)", "flux (uWb)", -60, 60,
               0, 24, NULL, 0, 6};
    return svg_plot(fig_path("induction-flux.svg"), &c, s, 3);
}

/* S13: pulses at three speeds. */
static int pulse(void)
{
    enum { N = 801, D = 41, K = 3 };
    static const double speed[K] = {0.5, 1, 2};
    static const char *const name[K] = {"0.5 m/s", "1 m/s", "2 m/s"};
    static const char *const color[K] = {"#1f77b4", "#2ca02c", "#d62728"};
    static double t[N], y[K][N], dt[D], dy[K][D];
    Series s[2 * K];
    for (int k = 0; k < K; k++) {
        for (int i = 0; i < N; i++) {
            t[i] = -100 + 0.25 * i;
            y[k][i] = axial_emf(M, t[i] / 1e3 * speed[k], speed[k], A) * 1e3;
        }
        for (int i = 0; i < D; i++) {
            dt[i] = -100 + 5.0 * i;
            dy[k][i] = coil_emf((Vec3){0, 0, M}, (Vec3){0, 0, dt[i] / 1e3 * speed[k]},
                                (Vec3){0, 0, speed[k]}, A) * 1e3;
        }
        double top = 0, where = 0, area = 0;
        for (int i = 0; i <= 2000; i++) {
            double z = 1e-4 * i;
            double e = coil_emf((Vec3){0, 0, M}, (Vec3){0, 0, z}, (Vec3){0, 0, speed[k]}, A);
            area += (i == 0 || i == 2000 ? 1 : i % 2 ? 4 : 2) * e * 1e-4 / speed[k] / 3;
            where = e > top ? z : where;
            top = fmax(top, e);
        }
        fprintf(values, "| induction pulse | %s | peak %.6f mV at %.1f mm, area up to 200 mm %.6f uWb |\n",
                name[k], top * 1e3, where * 1e3, area * 1e6);
        s[k] = (Series){name[k], t, y[k], N, color[k], SVG_LINE};
        s[K + k] = (Series){k ? NULL : "from the change of the flux", dt, dy[k], D, color[k], SVG_DOTS};
    }
    Chart c = {"EMF of a passing magnet", "t (ms)", "EMF (mV)", -100, 100, -2, 2, NULL, 0, 4};
    return svg_plot(fig_path("induction-pulse.svg"), &c, s, 2 * K);
}

/* S14: the fall through the tube and where the force comes from. */
static int brake(void)
{
    enum { N = 201, D = 21, RINGS = 61 };
    static double t[N], y[N], fx[2] = {0, 20}, fy[2] = {0, 0.1962};
    double dt[D], v[D], z[RINGS], force[RINGS];
    double terminal = brake_terminal_speed(&TUBE), k = TUBE.mass * TUBE.gravity / terminal;
    double tau = TUBE.mass / k;
    for (int i = 0; i < N; i++) {
        t[i] = 0.5 * i;
        y[i] = terminal * -expm1(-t[i] / 1e3 / tau);
    }
    for (int i = 0; i < D; i++) {
        dt[i] = 5.0 * i;
        BrakeState s = i ? brake_fall(&TUBE, 0.002, dt[i] / 1e3, tau / 50) : (BrakeState){0, 0, 0};
        v[i] = s.speed;
        if (i == D - 1) {
            double kinetic = 0.5 * TUBE.mass * s.speed * s.speed;
            fprintf(values, "| induction fall | after 100 ms | %.6f m/s, %.4f mm; lost height %.7f mJ = heat %.7f "
                            "mJ + motion %.7f mJ |\n", s.speed, s.distance * 1e3,
                    TUBE.mass * TUBE.gravity * s.distance * 1e3, s.heat * 1e3, kinetic * 1e3);
        }
    }
    fprintf(values, "| induction fall | copper tube | k = %.6f kg/s from rings of 2 mm, %.6f from the formula; "
                    "terminal speed %.6f m/s, time constant %.4f ms |\n",
            brake_coefficient(&TUBE, 0.002, 0), k, terminal, tau * 1e3);
    double sum = 0, near = 0;
    for (int i = 0; i < RINGS; i++) {
        z[i] = i - 30;
        double e = axial_emf(TUBE.moment, z[i] / 1e3, terminal, TUBE.radius);
        double resistance = 6.283185307179586 * TUBE.radius / (TUBE.conductivity * TUBE.wall * 0.001);
        force[i] = e * e / resistance / terminal * 1e3;
        sum += force[i];
        near += fabs(z[i]) <= 8 ? force[i] : 0;
    }
    fprintf(values, "| induction rings | rings of 1 mm up to 30 mm | together %.5f mN of the weight %.5f mN, "
                    "%.4f of it within one radius |\n", sum, TUBE.mass * TUBE.gravity * 1e3, near / sum);
    Series s[3] = {{"formula", t, y, N, "#555555", SVG_LINE},
                   {"sum over rings", dt, v, D, "#d62728", SVG_DOTS},
                   {"without the tube", fx, fy, 2, "#aaaaaa", SVG_LINE}};
    Chart c = {"Magnet falling through a copper tube", "t (ms)", "speed (m/s)", 0, 100, 0, 0.2, NULL, 0, 4};
    Series r[1] = {{"rings of 1 mm", z, force, RINGS, "#1f77b4", SVG_DOTS}};
    Chart cr = {"Braking force along the tube", "distance from the magnet (mm)", "force (mN)", -30, 30, 0, 6, NULL,
                0, 6};
    return svg_plot(fig_path("induction-fall.svg"), &c, s, 3) |
           svg_plot(fig_path("induction-rings.svg"), &cr, r, 1);
}

int figs_induction(void)
{
    return flux() | pulse() | brake();
}

/* Figures and measured values of docs/theory/05-charged-particle.md. */
#include "../src/particle.h"
#include "../src/svg.h"
#include "figs.h"

#include <math.h>
#include <stdio.h>

static const double PI = 3.14159265358979324;
static const Particle PROTON = {1.602176634e-19, 1.67262192e-27};
static const char *const COLOR[3] = {"#1f77b4", "#2ca02c", "#d62728"};

/* S15: circles at three speeds. */
static int circles(void)
{
    enum { D = 25, N = 201 };
    static double x[3][N], y[3][N];
    static const char *const name[3] = {"100 km/s", "200 km/s", "300 km/s"};
    double dx[3][D], dy[3][D];
    Series s[6];
    for (int k = 0; k < 3; k++) {
        double speed = 1e5 * (k + 1), w = cyclotron_frequency(&PROTON, 0.1), dt = 2 * PI / w / 1000;
        double r = cyclotron_radius(&PROTON, speed, 0.1), radius, period;
        const Field f = {{0, 0, 0}, {0, 0, 0.1}, 0};
        Motion m = {{0, r, 0}, {speed, 0, 0}}; /* the force points to -y */
        for (int i = 0; i < N; i++) {
            x[k][i] = r * sin(2 * PI * i / (N - 1)) * 1e3;
            y[k][i] = r * cos(2 * PI * i / (N - 1)) * 1e3;
        }
        boris_start(&PROTON, &f, &m, dt);
        for (int i = 0; i < 40 * D; i++) {
            if (i % 40 == 0) {
                dx[k][i / 40] = m.x.x * 1e3;
                dy[k][i / 40] = m.x.y * 1e3;
            }
            boris_step(&PROTON, &f, &m, dt);
        }
        measured_circle(&PROTON, f.b, m.v, dt, &radius, &period);
        fprintf(values, "| particle circles | proton, %s, 0.1 T, 1000 steps per turn | radius %.6f mm (m v / q B = "
                        "%.6f), period %.7f us (%.7f) |\n", name[k], radius * 1e3, r * 1e3, period * 1e6,
                2 * PI / w * 1e6);
        s[k] = (Series){name[k], x[k], y[k], N, COLOR[k], SVG_LINE};
        s[3 + k] = (Series){k ? NULL : "steps", dx[k], dy[k], D, COLOR[k], SVG_DOTS};
    }
    Chart c = {"Proton in 0.1 T", "x (mm)", "y (mm)", -80, 80, -40, 40, NULL, 0, 8};
    return svg_plot(fig_path("particle-circles.svg"), &c, s, 6);
}

/* S15: error of the period against the step. */
static int steps(void)
{
    enum { D = 9, N = 101 };
    double x[D], y[D], lx[N], ly[N];
    double w = cyclotron_frequency(&PROTON, 0.1);
    for (int i = 0; i < N; i++) {
        lx[i] = 0.5 + 0.025 * i;
        double half = PI / pow(10, lx[i]);
        ly[i] = log10(half / atan(half) - 1);
    }
    for (int i = 0; i < D; i++) {
        double n = round(pow(10, 0.75 + 0.25 * i)), radius, period;
        measured_circle(&PROTON, (Vec3){0, 0, 0.1}, (Vec3){2e5, 0, 0}, 2 * PI / w / n, &radius, &period);
        x[i] = log10(n);
        y[i] = log10(period * w / (2 * PI) - 1);
        fprintf(values, "| particle steps | %.0f steps per turn | period too long by %.4e |\n", n,
                period * w / (2 * PI) - 1);
    }
    Series s[2] = {{"(w dt / 2) / arctan(w dt / 2) - 1", lx, ly, N, "#555555", SVG_LINE},
                   {"runs", x, y, D, "#d62728", SVG_DOTS}};
    Chart c = {"Error of the period with Boris's method", "log10 of the steps per turn", "log10 of the error",
               0.5, 3, -6, -1, NULL, 0, 5};
    return svg_plot(fig_path("particle-steps.svg"), &c, s, 2);
}

/* S16: three protons in crossed fields. */
static int drift(void)
{
    enum { N = 601, TURNS = 3 };
    static double x[3][N], y[3][N];
    static const char *const name[3] = {"from rest", "from 300 km/s", "from 500 km/s"};
    const double speed[3] = {0, 3e5, 5e5};
    const Field f = {{0, 2e4, 0}, {0, 0, 0.1}, 0};
    double tx[TURNS + 1], ty[TURNS + 1], lx[2] = {0, 400}, ly[2] = {0, 0};
    double turn = 2 * PI / cyclotron_frequency(&PROTON, 0.1);
    Series s[5];
    for (int k = 0; k < 3; k++) {
        Motion m = {{0, 0, 0}, {speed[k], 0, 0}};
        double dt = turn / 200;
        boris_start(&PROTON, &f, &m, dt);
        for (int i = 0; i < N; i++) {
            x[k][i] = m.x.x * 1e3;
            y[k][i] = m.x.y * 1e3;
            boris_step(&PROTON, &f, &m, dt);
        }
        Vec3 v = measured_drift(&PROTON, &f, (Vec3){speed[k], 0, 0}, 200, 50);
        fprintf(values, "| particle drift | proton %s, E = 20 kV/m, B = 0.1 T | mean velocity (%.6f, %.6f) km/s |"
                        "\n", name[k], v.x / 1e3, fabs(v.y / 1e3) < 5e-7 ? 0 : v.y / 1e3);
        s[1 + k] = (Series){name[k], x[k], y[k], N, COLOR[k], SVG_LINE};
    }
    for (int i = 0; i <= TURNS; i++) {
        tx[i] = i * turn * 2e5 * 1e3;
        ty[i] = 0;
    }
    s[0] = (Series){"drift E / B", lx, ly, 2, "#888888", SVG_LINE};
    s[4] = (Series){"after every turn", tx, ty, TURNS + 1, "#222222", SVG_DOTS};
    Chart c = {"Protons in crossed fields", "x (mm)", "y (mm)", 0, 400, -160, 160, NULL, 0, 8};
    return svg_plot(fig_path("particle-drift.svg"), &c, s, 5);
}

/* S17: opposite charges in a field with a gradient. */
static int gradient(void)
{
    enum { N = 2401 };
    static double x[2][N], y[2][N];
    const double speed = 2e5, r = cyclotron_radius(&PROTON, speed, 0.1);
    Series s[2];
    for (int k = 0; k < 2; k++) {
        const Particle p = {k ? -PROTON.charge : PROTON.charge, PROTON.mass};
        const Field f = {{0, 0, 0}, {0, 0, 0.1}, 10};
        Motion m = {{0, -r, 0}, {k ? speed : -speed, 0, 0}};
        double dt = 2 * PI / cyclotron_frequency(&p, 0.1) / 400;
        boris_start(&p, &f, &m, dt);
        for (int i = 0; i < N; i++) {
            x[k][i] = m.x.x * 1e3;
            y[k][i] = m.x.y * 1e3;
            boris_step(&p, &f, &m, dt);
        }
        s[k] = (Series){k ? "negative" : "positive", x[k], y[k], N, COLOR[2 * k], SVG_LINE};
    }
    for (int i = 0; i < 5; i++) {
        const double ratio[5] = {0.003, 0.01, 0.03, 0.1, 0.3};
        const Field f = {{0, 0, 0}, {0, 0, 0.1}, ratio[i] / r};
        double got = measured_gradient_drift(&PROTON, &f, speed, 1000, 20);
        fprintf(values, "| particle gradient | r / l = %.3f | drift %.4f m/s, %.6f of v r / 2 l |\n", ratio[i],
                got, got / gradient_drift(&PROTON, speed, 0.1, f.gradient));
    }
    Chart c = {"Opposite charges, field growing with y", "x (mm)", "y (mm)", -120, 120, -60, 60, NULL, 0, 6};
    return svg_plot(fig_path("particle-gradient.svg"), &c, s, 2);
}

int figs_particle(void)
{
    return circles() | steps() | drift() | gradient();
}

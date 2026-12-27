/* Figures and measured values of docs/theory/06-standing-waves.md. */
#include "../src/strings.h"
#include "../src/svg.h"
#include "figs.h"

#include <math.h>
#include <stdio.h>

static const double PI = 3.14159265358979324;
static const String A = {0.65, 73.6, 0.0036};
static const char *const COLOR[4] = {"#1f77b4", "#2ca02c", "#d62728", "#9467bd"};

/* S18: four modes, each at ten times of half a period. */
static int modes(void)
{
    enum { N = 120, TIMES = 10, MODES = 4 };
    static double x[N + 1], y[MODES * TIMES][N + 1];
    static const char *const name[MODES] = {"n = 1", "n = 2", "n = 3", "n = 4"};
    Series s[MODES * TIMES];
    static StringRun r;
    for (int n = 1; n <= MODES; n++) {
        double shape[N + 1];
        for (int i = 0; i <= N; i++) {
            x[i] = (double)i / N;
            shape[i] = sin(PI * n * i / N);
        }
        string_start(&r, N, 1, shape);
        for (int k = 0; k < TIMES; k++) {
            double *row = y[(n - 1) * TIMES + k];
            for (int i = 0; i <= N; i++) {
                row[i] = n + 0.4 * r.now[i];
            }
            s[(n - 1) * TIMES + k] = (Series){k ? NULL : name[n - 1], x, row, N + 1, COLOR[n - 1], SVG_LINE};
            /* half a period of mode n is N / n steps, the last picture belongs to its end */
            for (int i = N * k / (n * (TIMES - 1)); i < N * (k + 1) / (n * (TIMES - 1)); i++) {
                string_step(&r);
            }
        }
        fprintf(values, "| strings modes | n = %d | measured %.6f Hz at C = 1, %.6f Hz at C = 0.9 (200 segments), "
                        "n v / 2 L = %.6f Hz |\n", n, measured_mode_frequency(&A, n, 200, 1, 50),
                measured_mode_frequency(&A, n, 200, 0.9, 50), string_mode_frequency(&A, n));
    }
    Chart c = {"Standing waves of a guitar string", "x / L", "mode n + displacement", 0, 1, 0, 8, NULL, 0, 4};
    return svg_plot(fig_path("strings-modes.svg"), &c, s, MODES * TIMES);
}

/* S18: error of the frequency on few points. */
static int dispersion(void)
{
    enum { D = 6, M = 60, K = 3 };
    static const int segments[D] = {5, 10, 20, 40, 80, 160};
    static const double courant[K] = {0.2, 0.7, 0.95};
    static const char *const name[K] = {"C = 0.2", "C = 0.7", "C = 0.95"};
    double x[D], y[K][D], lx[M], ly[K][M], f = string_mode_frequency(&A, 1);
    Series s[2 * K];
    for (int k = 0; k < K; k++) {
        for (int i = 0; i < M; i++) {
            /* the formula also holds between whole numbers of points */
            double points = pow(10, 1 + 1.55 * i / (M - 1)), step = PI / points;
            lx[i] = log10(points);
            ly[k][i] = log10(1 - asin(courant[k] * sin(step)) / (courant[k] * step));
        }
        for (int i = 0; i < D; i++) {
            x[i] = log10(2 * segments[i]);
            double error = 1 - measured_mode_frequency(&A, 1, segments[i], courant[k], 400) / f;
            y[k][i] = log10(error);
            fprintf(values, "| strings dispersion | C = %.2f, %d points per wavelength | too low by %.4e "
                            "(formula %.4e) |\n", courant[k], 2 * segments[i], error,
                    1 - string_lattice_frequency(&A, 1, segments[i], courant[k]) / f);
        }
        s[k] = (Series){name[k], lx, ly[k], M, COLOR[k], SVG_LINE};
        s[K + k] = (Series){k ? NULL : "runs", x, y[k], D, COLOR[k], SVG_DOTS};
    }
    Chart c = {"Error of the frequency on few points", "log10 of the points per wavelength",
               "log10 of the relative error", 1, 3.5, -6, -1, NULL, 0, 5};
    return svg_plot(fig_path("strings-dispersion.svg"), &c, s, 2 * K);
}

/* S19: the plucked string and its overtones. */
static int pluck(void)
{
    enum { N = 240, TIMES = 5, M = 12 };
    static const char *const name[TIMES] = {"t = 0", "T / 8", "T / 4", "3 T / 8", "T / 2"};
    static const char *const color[TIMES] = {"#d62728", "#ff7f0e", "#2ca02c", "#1f77b4", "#9467bd"};
    static double x[N + 1], y[TIMES][N + 1];
    static StringRun r;
    double shape[N + 1], n[M], want[M], got[M];
    Series s[TIMES];
    for (int i = 0; i <= N; i++) {
        x[i] = 65.0 * i / N;
        shape[i] = i < N / 4 ? 4.0 * i / N : 4.0 * (N - i) / (3 * N);
    }
    string_start(&r, N, 1, shape);
    for (int k = 0; k < TIMES; k++) {
        for (int i = 0; i <= N; i++) {
            y[k][i] = r.now[i];
        }
        for (int i = 0; i < N / 4; i++) {
            string_step(&r);
        }
        s[k] = (Series){name[k], x, y[k], N + 1, color[k], SVG_LINE};
    }
    Chart c = {"String plucked at a quarter of its length", "x (cm)", "displacement / h", 0, 65, -1.5, 1.5, NULL,
               0, 5};
    for (int i = 0; i < M; i++) {
        n[i] = i + 1;
        want[i] = fabs(pluck_amplitude(i + 1, 0.25));
        got[i] = fabs(measured_pluck_amplitude(i + 1, 0.25, 0.05, 1000));
        fprintf(values, "| strings spectrum | mode %d | measured %.7f, formula %.7f |\n", i + 1, got[i], want[i]);
    }
    Series t[2] = {{"formula", n, want, M, "#888888", SVG_LINE},
                   {"from the motion of one point", n, got, M, "#d62728", SVG_DOTS}};
    Chart ct = {"Overtones of the plucked string", "mode n", "amplitude / h", 0, 12, 0, 0.9, NULL, 0, 6};
    return svg_plot(fig_path("strings-pluck.svg"), &c, s, TIMES) |
           svg_plot(fig_path("strings-spectrum.svg"), &ct, t, 2);
}

/* S20: the sum of two strings. */
static int beats(void)
{
    enum { N = 100, M = 8001, E = 201 };
    static double t[M], y[M], et[E], up[E], down[E];
    static StringRun a, b;
    const String slow = {0.65, 73.6 * 0.9, 0.0036};
    double f1 = string_mode_frequency(&A, 1), f2 = string_mode_frequency(&slow, 1);
    double shape[N + 1], dt = A.length / N / string_speed(&A);
    for (int i = 0; i <= N; i++) {
        shape[i] = sin(PI * i / N);
    }
    string_start(&a, N, 1, shape);
    string_start(&b, N, string_speed(&slow) / string_speed(&A), shape);
    for (int i = 0; i < M; i++) {
        t[i] = 2 * i * dt * 1e3;
        y[i] = a.now[N / 2] + b.now[N / 2];
        for (int j = 0; j < 2; j++) {
            string_step(&a);
            string_step(&b);
        }
    }
    for (int i = 0; i < E; i++) {
        et[i] = 2.0 * i;
        up[i] = 2 * fabs(cos(PI * (f1 - f2) * et[i] / 1e3));
        down[i] = -up[i];
    }
    const double more[3] = {1.01, 1.03, 0.9};
    for (int i = 0; i < 3; i++) {
        const String other = {0.65, 73.6 * more[i], 0.0036};
        double f = string_mode_frequency(&other, 1);
        fprintf(values, "| strings beats | %.4f Hz and %.4f Hz | measured %.6f s, from the difference %.6f s |\n", f1, f,
                measured_beat_period(&A, &other, N, 10), beat_period(f1, f));
    }
    int shown = 0;
    while (shown < M && t[shown] <= 400) {
        shown++;
    }
    Series s[3] = {{"sum of both strings", t, y, shown, "#1f77b4", SVG_LINE},
                   {"envelope", et, up, E, "#d62728", SVG_LINE},
                   {NULL, et, down, E, "#d62728", SVG_LINE}};
    Chart c = {"Beats of 110.0 Hz and 104.3 Hz", "t (ms)", "displacement", 0, 400, -4, 4, NULL, 0, 4};
    return svg_plot(fig_path("strings-beats.svg"), &c, s, 3);
}

int figs_strings(void)
{
    return modes() | dispersion() | pluck() | beats();
}

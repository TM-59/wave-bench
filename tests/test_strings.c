/* Strings against theory: docs/theory/06-standing-waves.md (S18-S20). The runs only know the wave
 * equation on points; the formulas are written out here again. */
#include "../src/strings.h"
#include "check.h"

#include <math.h>

static const double PI = 3.14159265358979324;

/* the A string of a guitar, 110 Hz */
static const String A = {0.65, 73.6, 0.0036};

/* S18: f = n v / 2 L. */
static void test_mode_frequencies(void)
{
    double v = sqrt(73.6 / 0.0036);
    CHECK_REL(string_speed(&A), v, 1e-14);
    for (int n = 1; n <= 5; n++) {
        double want = n * v / (2 * 0.65);
        CHECK_REL(string_mode_frequency(&A, n), want, 1e-14);
        CHECK_REL(measured_mode_frequency(&A, n, 200, 0.9, 50), want, 1e-4);
        CHECK_REL(measured_mode_frequency(&A, n, 200, 1, 50), want, 1e-7);
    }
}

/* S18: on few points the frequency is lower by a known amount. */
static void test_lattice_dispersion(void)
{
    const int segments[3] = {10, 20, 40};
    for (int i = 0; i < 3; i++) {
        double v = sqrt(73.6 / 0.0036), dx = 0.65 / segments[i], dt = 0.5 * dx / v;
        double want = asin(0.5 * sin(3 * PI / 0.65 * dx / 2)) / (PI * dt);
        CHECK_REL(string_lattice_frequency(&A, 3, segments[i], 0.5), want, 1e-13);
        CHECK_REL(measured_mode_frequency(&A, 3, segments[i], 0.5, 400), want, 1e-5);
    }
}

/* S18: the nodes of a standing wave stay at rest while the antinodes swing. */
static void test_nodes(void)
{
    double shape[301], node = 0, antinode = 0;
    StringRun r;
    for (int i = 0; i <= 300; i++) {
        shape[i] = sin(3 * PI * i / 300);
    }
    string_start(&r, 300, 0.8, shape);
    for (int i = 0; i < 5000; i++) {
        string_step(&r);
        node = fmax(node, fmax(fabs(r.now[100]), fabs(r.now[200])));
        antinode = fmax(antinode, fabs(r.now[50]));
    }
    CHECK_LE(node, 1e-11);
    CHECK_REL(antinode, 1, 1e-3);
}

/* S19: any shape comes back after 2 L / v, and upside down from the other end after half of it. */
static void test_shape_returns(void)
{
    enum { N = 240 };
    double shape[N + 1], half = 0, full = 0;
    StringRun r;
    for (int i = 0; i <= N; i++) {
        shape[i] = i < 60 ? i / 60.0 : (N - i) / 180.0;
    }
    string_start(&r, N, 1, shape);
    for (int i = 1; i <= 2 * N; i++) {
        string_step(&r);
        for (int j = 0; j <= N; j++) {
            if (i == N) {
                half = fmax(half, fabs(r.now[j] + shape[N - j]));
            } else if (i == 2 * N) {
                full = fmax(full, fabs(r.now[j] - shape[j]));
            }
        }
    }
    CHECK_LE(half, 1e-12);
    CHECK_LE(full, 1e-12);
    CHECK(r.now[60] > 0.9);
}

/* S19: the strength of the overtones of a string plucked at a quarter of its length. */
static void test_pluck_spectrum(void)
{
    for (int n = 1; n <= 10; n++) {
        double want = 2 * sin(n * PI / 4) / (n * n * PI * PI * 0.25 * 0.75);
        double got = measured_pluck_amplitude(n, 0.25, 0.05, 1000);
        if (n % 4 == 0) {
            CHECK_LE(fabs(got), 1e-10);
            CHECK_LE(fabs(pluck_amplitude(n, 0.25)), 1e-15);
        } else {
            CHECK_REL(got, want, 1e-3);
            CHECK_REL(pluck_amplitude(n, 0.25), want, 1e-12);
        }
    }
}

/* S20: two strings tuned 1, 3 and 10 % apart in tension. */
static void test_beat_period(void)
{
    const double more[3] = {1.01, 1.03, 0.9};
    for (int i = 0; i < 3; i++) {
        const String b = {0.65, 73.6 * more[i], 0.0036};
        double f1 = sqrt(73.6 / 0.0036) / 1.3, f2 = f1 * sqrt(more[i]);
        CHECK_REL(measured_beat_period(&A, &b, 100, 10), 1 / fabs(f1 - f2), 2e-3);
        CHECK_REL(beat_period(f1, f2), 1 / fabs(f1 - f2), 1e-14);
    }
}

int main(void)
{
    RUN(test_mode_frequencies);
    RUN(test_lattice_dispersion);
    RUN(test_nodes);
    RUN(test_shape_returns);
    RUN(test_pluck_spectrum);
    RUN(test_beat_period);
    CHECK_DONE();
}

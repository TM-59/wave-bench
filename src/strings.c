/* Strings with fixed ends. Theory: docs/theory/06-standing-waves.md. */
#include "strings.h"

double string_speed(const String *s)
{
    (void)s;
    return 0;
}

double string_mode_frequency(const String *s, int n)
{
    (void)s, (void)n;
    return 0;
}

double string_lattice_frequency(const String *s, int n, int segments, double courant)
{
    (void)s, (void)n, (void)segments, (void)courant;
    return 0;
}

void string_start(StringRun *r, int segments, double courant, const double *shape)
{
    (void)shape;
    *r = (StringRun){segments, courant, {0}, {0}};
}

void string_step(StringRun *r)
{
    (void)r;
}

double measured_mode_frequency(const String *s, int n, int segments, double courant, int periods)
{
    (void)s, (void)n, (void)segments, (void)courant, (void)periods;
    return 0;
}

double pluck_amplitude(int n, double at)
{
    (void)n, (void)at;
    return 0;
}

double measured_pluck_amplitude(int n, double at, double observe, int segments)
{
    (void)n, (void)at, (void)observe, (void)segments;
    return 0;
}

double beat_period(double f1, double f2)
{
    (void)f1, (void)f2;
    return 0;
}

double measured_beat_period(const String *a, const String *b, int segments, int beats)
{
    (void)a, (void)b, (void)segments, (void)beats;
    return 0;
}

/* A stretched string with fixed ends, and the beats of two of them. SI units.
 * Theory: docs/theory/06-standing-waves.md. */
#ifndef STRINGS_H
#define STRINGS_H

typedef struct {
    double length, tension, density; /* m, N, kg/m */
} String;

enum { STRING_MAX = 1001 };

/* The wave equation on equally spaced points, at two successive times. */
typedef struct {
    int segments;                              /* points 0 .. segments, the ends stay at 0 */
    double courant;                            /* v dt / dx, at most 1 */
    double now[STRING_MAX], before[STRING_MAX]; /* displacement */
} StringRun;

/* The speed of waves, sqrt(tension / density). */
double string_speed(const String *s);

/* The frequency n v / 2 L of mode n. */
double string_mode_frequency(const String *s, int n);

/* The frequency of mode n on the points of a run, exactly. */
double string_lattice_frequency(const String *s, int n, int segments, double courant);

/* Release the string at rest from the displacement shape[0 .. segments]. */
void string_start(StringRun *r, int segments, double courant, const double *shape);

/* One step of the time courant dx / v. */
void string_step(StringRun *r);

/* The frequency of mode n, from the zeros of the motion of an antinode over the given periods. */
double measured_mode_frequency(const String *s, int n, int segments, double courant, int periods);

/* The amplitude of mode n in a string plucked at the fraction at of its length to the height 1. */
double pluck_amplitude(int n, double at);

/* The same from the motion of the point observe (a fraction of the length) during one period of the
 * fundamental, by a Fourier sum. */
double measured_pluck_amplitude(int n, double at, double observe, int segments);

/* The time between two silences of the sum of two tones. */
double beat_period(double f1, double f2);

/* The same from the summed motion of the middles of two strings in their fundamental modes. */
double measured_beat_period(const String *a, const String *b, int segments, int beats);

#endif

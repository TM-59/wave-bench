/* Strings with fixed ends. Theory: docs/theory/06-standing-waves.md. */
#include "strings.h"

#include <math.h>

static const double PI = 3.14159265358979324;

double string_speed(const String *s)
{
    return sqrt(s->tension / s->density);
}

double string_mode_frequency(const String *s, int n)
{
    return n * string_speed(s) / (2 * s->length);
}

double string_lattice_frequency(const String *s, int n, int segments, double courant)
{
    double dt = courant * s->length / segments / string_speed(s);
    return asin(courant * sin(0.5 * PI * n / segments)) / (PI * dt);
}

/* S18 */
void string_start(StringRun *r, int segments, double courant, const double *shape)
{
    r->segments = segments;
    r->courant = courant;
    for (int i = 0; i <= segments; i++) {
        r->now[i] = i == 0 || i == segments ? 0 : shape[i];
    }
    /* at rest the motion is the same forwards and backwards in time */
    r->before[0] = r->before[segments] = 0;
    for (int i = 1; i < segments; i++) {
        r->before[i] = r->now[i] + 0.5 * courant * courant * (r->now[i - 1] - 2 * r->now[i] + r->now[i + 1]);
    }
}

void string_step(StringRun *r)
{
    double c2 = r->courant * r->courant, left = 0;
    for (int i = 1; i < r->segments; i++) {
        double here = r->now[i];
        r->now[i] = 2 * here - r->before[i] + c2 * (left - 2 * here + r->now[i + 1]);
        r->before[i] = here;
        left = here;
    }
}

static void start_mode(StringRun *r, int n, int segments, double courant)
{
    double shape[STRING_MAX] = {0};
    for (int i = 0; i <= segments; i++) {
        shape[i] = sin(PI * n * i / segments);
    }
    string_start(r, segments, courant, shape);
}

double measured_mode_frequency(const String *s, int n, int segments, double courant, int periods)
{
    StringRun r;
    double dt = courant * s->length / segments / string_speed(s), first = 0;
    start_mode(&r, n, segments, courant);
    int at = 0, zeros = 0; /* the point that swings most */
    for (int i = 1; i < segments; i++) {
        at = fabs(r.now[i]) > fabs(r.now[at]) ? i : at;
    }
    for (long i = 0;; i++) {
        double before = r.now[at];
        string_step(&r);
        if (before * r.now[at] <= 0 && before != 0) {
            double t = dt * (i + before / (before - r.now[at]));
            if (zeros == 0) {
                first = t;
            } else if (zeros == 2 * periods) {
                return periods / (t - first);
            }
            zeros++;
        }
    }
}

/* S19 */
double pluck_amplitude(int n, double at)
{
    return 2 * sin(PI * n * at) / (n * n * PI * PI * at * (1 - at));
}

double measured_pluck_amplitude(int n, double at, double observe, int segments)
{
    StringRun r;
    double shape[STRING_MAX] = {0}, sum = 0;
    for (int i = 0; i <= segments; i++) {
        double x = (double)i / segments;
        shape[i] = x < at ? x / at : (1 - x) / (1 - at);
    }
    string_start(&r, segments, 1, shape);
    int point = (int)lround(observe * segments);
    for (int i = 0; i < 2 * segments; i++) { /* one period of the fundamental */
        sum += r.now[point] * cos(PI * n * i / segments);
        string_step(&r);
    }
    return sum / segments / sin(PI * n * point / segments);
}

/* S20 */
double beat_period(double f1, double f2)
{
    return 1 / fabs(f1 - f2);
}

double measured_beat_period(const String *a, const String *b, int segments, int beats)
{
    enum { WINDOW = 4 * STRING_MAX };
    const String *fast = string_speed(a) > string_speed(b) ? a : b, *slow = fast == a ? b : a;
    double va = string_speed(fast), vb = string_speed(slow);
    double dt = fast->length / segments / va; /* the same for both strings */
    double tone = 0.5 * (string_mode_frequency(a, 1) + string_mode_frequency(b, 1));
    StringRun ra, rb;
    double square[WINDOW], sum = 0, loud = 1, first = 0;
    int window = (int)lround(1 / tone / dt), falls = 0, armed = 0;
    start_mode(&ra, 1, segments, 1);
    start_mode(&rb, 1, segments, vb * dt * segments / slow->length);
    for (long i = 0;; i++) {
        double y = ra.now[segments / 2] + rb.now[segments / 2], last = loud;
        sum += y * y - (i >= window ? square[i % window] : 0);
        square[i % window] = y * y;
        string_step(&ra);
        string_step(&rb);
        if (i < window) {
            continue;
        }
        loud = sum / window - 1; /* the mean square of two tones of amplitude 1 is 1 */
        /* the window is a whole number of steps, not exactly one period, which leaves a ripple: a
         * fall counts only once after the loudness has been well above its mean */
        armed = armed || loud > 0.5;
        if (armed && last > 0 && loud <= 0) {
            armed = 0;
            double t = dt * (i - 1 + last / (last - loud));
            if (falls == 0) {
                first = t;
            } else if (falls == beats) {
                return (t - first) / beats;
            }
            falls++;
        }
    }
}

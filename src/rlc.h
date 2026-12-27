/* A resistor, an inductor and a capacitor in series with a source v0 cos(omega t). SI units.
 * Theory: docs/theory/03-rlc.md. */
#ifndef RLC_H
#define RLC_H

typedef struct {
    double r, l, c; /* ohm, henry, farad */
    double v0;      /* amplitude of the source in volt; 0 for a free circuit */
    double omega;   /* angular frequency of the source in rad/s */
} Rlc;

/* The steady oscillation read off a run. Amplitudes are peak values. */
typedef struct {
    double current;   /* ampere */
    double phase;     /* by which the current lags behind the source, rad */
    double capacitor; /* voltage across the capacitor */
    double power;     /* mean power delivered by the source, watt */
} RlcSteady;

/* omega0 = 1 / sqrt(l c) */
double rlc_resonance(const Rlc *k);

/* Q = sqrt(l / c) / r */
double rlc_quality(const Rlc *k);

/* The amplitude of the current v0 / |Z|. */
double rlc_current(const Rlc *k);

/* The phase angle of Z, by which the current lags behind the source. */
double rlc_phase(const Rlc *k);

/* Right-hand side for ode_rk4: y = {charge, current, phase of the source}. */
void rlc_rhs(const void *k, const double *y, double *dy);

/* Run the circuit from rest until the start has died away to e^-40 and project one more period on
 * cos and sin. */
RlcSteady rlc_measure(const Rlc *k);

/* The frequency where the measured amplitude of the current (or, with capacitor != 0, of the
 * capacitor's voltage) is largest. */
double rlc_measured_peak(const Rlc *k, int capacitor);

/* The two frequencies where the measured power in the resistor is half of that at the peak. */
void rlc_measured_half_power(const Rlc *k, double *below, double *above);

/* Discharge the capacitor through the coil without a source and read off the angular frequency and
 * the decay rate of the amplitude (1/s) from the zeros and the extremes of the current. */
void rlc_ring_down(const Rlc *k, int periods, double *omega, double *decay);

#endif

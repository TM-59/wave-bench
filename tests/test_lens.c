/* The thin lens against theory: docs/theory/02-thin-lens.md (S06-S08). The rays only know Snell's
 * law; the formulas are written out here again. */
#include "../src/lens.h"
#include "check.h"

#include <math.h>

/* Four lenses of glass with n = 1.5 and |f| = 100: biconvex, flat to the left, meniscus, biconcave */
enum { SHAPES = 4 };
static const Lens LENS[SHAPES] = {
    {1.5, 100, -100, 0}, {1.5, INFINITY, -50, 0}, {1.5, 25, 50, 0}, {1.5, -100, 100, 0}};
static const double F[SHAPES] = {100, 100, 100, -100};

/* S06: parallel rays meet in the focus, rays from an object point in the image point. */
static void test_lens_image_position(void)
{
    const double s[5] = {300, 200, 150, 50, 1000};
    for (int k = 0; k < SHAPES; k++) {
        double x;
        CHECK_REL(lens_focal_length(&LENS[k]), F[k], 1e-14);
        CHECK(lens_focus(&LENS[k], 0.02, &x) == 0);
        CHECK_REL(x, F[k], 1e-5);
        for (int i = 0; i < 5; i++) {
            Vec2 image;
            double want = 1 / (1 / F[k] - 1 / s[i]);
            CHECK(lens_image(&LENS[k], (Vec2){-s[i], 0}, 0.02, &image) == 0);
            CHECK_REL(image.x, want, 1e-5);
            CHECK_REL(lens_image_distance(F[k], s[i]), want, 1e-14);
        }
    }
}

/* S07: an object point beside the axis. */
static void test_lens_magnification(void)
{
    const double s[5] = {300, 200, 150, 50, 1000};
    for (int k = 0; k < SHAPES; k++) {
        for (int i = 0; i < 5; i++) {
            Vec2 image;
            double want = -1 / (s[i] / F[k] - 1);
            CHECK(lens_image(&LENS[k], (Vec2){-s[i], 0.02}, 0.02, &image) == 0);
            CHECK_REL(image.y / 0.02, want, 1e-5);
            CHECK_REL(lens_magnification(F[k], s[i]), want, 1e-14);
        }
    }
}

/* S07: a ray towards the middle of the lens is not bent. */
static void test_lens_central_ray(void)
{
    Lens thin = {1.5, 100, -100, 0};
    Vec2 p = {-200, 200 * tan(0.1)}, d = {cos(0.1), -sin(0.1)}, start = d;
    CHECK(lens_trace(&thin, &p, &d, NULL) == 0);
    CHECK_LE(fabs(d.x - start.x) + fabs(d.y - start.y), 1e-12);
}

/* S08: the error of the formula grows as the square of the aperture, by the third-order amount. */
static void test_lens_spherical_aberration(void)
{
    const double q[3] = {-1, 0, 0.7}, s[3] = {150, 300, INFINITY};
    for (int k = 0; k < 3; k++) {
        /* 1/r1 = (1 + q) / (2 (n - 1) f), 1/r2 = (q - 1) / (2 (n - 1) f) */
        Lens lens = {1.5, 100 / (1 + q[k]), 100 / (q[k] - 1), 0};
        for (int i = 0; i < 3; i++) {
            double p = isinf(s[i]) ? -1 : 1 - 2 * 100 / (1 / (1 / 100.0 - 1 / s[i]));
            double n = 1.5, bracket = (n + 2) / (n - 1) * q[k] * q[k] + 4 * (n + 1) * p * q[k] +
                                      (3 * n + 2) * (n - 1) * p * p + n * n * n / (n - 1);
            double want = 1 / (8 * 1e6) * bracket / (n * (n - 1)), x;
            if (isinf(s[i])) {
                CHECK(lens_focus(&lens, 1, &x) == 0);
            } else {
                Vec2 image;
                CHECK(lens_image(&lens, (Vec2){-s[i], 0}, 1, &image) == 0);
                x = image.x;
            }
            double paraxial = isinf(s[i]) ? 1 / 100.0 : 1 / 100.0 - 1 / s[i];
            CHECK_REL(1 / x - paraxial, want, 0.01);
            CHECK_REL(lens_aberration(&lens, s[i], 1), want, 1e-9);
        }
    }
}

/* The focus error of the ray at height 1 for the shape factor q. */
static double focus_error(double q)
{
    Lens lens = {1.5, 100 / (1 + q), 100 / (q - 1), 0};
    double x = NAN;
    return lens_focus(&lens, 1, &x) == 0 ? fabs(1 / x - 0.01) : NAN;
}

/* S08: the best shape for parallel light, found by golden sections on traced rays. */
static void test_lens_best_shape(void)
{
    const double g = 0.61803398874989485;
    double lo = 0, hi = 0.99;
    for (int i = 0; i < 40; i++) {
        double a = hi - g * (hi - lo), b = lo + g * (hi - lo);
        if (focus_error(a) < focus_error(b)) {
            hi = b;
        } else {
            lo = a;
        }
    }
    CHECK_REL(0.5 * (lo + hi), 2 * (1.5 * 1.5 - 1) / (1.5 + 2), 0.01);
    CHECK_REL(lens_best_shape(1.5, -1), 2 * (1.5 * 1.5 - 1) / (1.5 + 2), 1e-12);
}

int main(void)
{
    RUN(test_lens_image_position);
    RUN(test_lens_magnification);
    RUN(test_lens_central_ray);
    RUN(test_lens_spherical_aberration);
    RUN(test_lens_best_shape);
    CHECK_DONE();
}

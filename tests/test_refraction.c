/* Refraction against theory: Fermat's principle, Snell's law, total internal reflection, the
 * Fresnel equations and layered media. Tolerances are those of docs/theory/README.md. */
#include "../src/refraction.h"
#include "check.h"

static const double DEG = 3.14159265358979323846 / 180;
static const double pairs[4][2] = {{1.0, 1.333}, {1.0, 1.5}, {1.5, 1.0}, {1.333, 1.0}};

static int close_to(double got, double want, double tol)
{
    return fabs(got - want) <= tol;
}

static void test_fermat_path_obeys_snell(void)
{
    const Vec2 ends[3][2] = {{{-1, 1}, {1, -1}}, {{-2, 0.5}, {0.3, -1.5}}, {{0, 2}, {1.5, -0.4}}};
    double worst_law = 0, worst_angle = 0;
    for (int p = 0; p < 4; p++) {
        double n1 = pairs[p][0], n2 = pairs[p][1];
        for (int e = 0; e < 3; e++) {
            Vec2 a = ends[e][0], b = ends[e][1];
            double x = fermat_crossing(n1, n2, a, b);
            double s1 = (x - a.x) / hypot(x - a.x, a.y), s2 = (b.x - x) / hypot(b.x - x, b.y);
            double theta2 = 0;
            int ok = snell_angle(n1, n2, asin(s1), &theta2);
            worst_law = fmax(worst_law, fabs(n1 * s1 - n2 * s2));
            worst_angle = fmax(worst_angle, fabs(theta2 - asin(s2)));
            CHECK(ok == 0);
            CHECK(close_to(n1 * s1, n2 * s2, 1e-7));
            CHECK(close_to(theta2, asin(s2), 1e-6));
            /* the minimum really is a minimum */
            CHECK(optical_path(n1, n2, a, b, x) <= optical_path(n1, n2, a, b, x + 1e-4));
            CHECK(optical_path(n1, n2, a, b, x) <= optical_path(n1, n2, a, b, x - 1e-4));
        }
    }
    printf("  worst |n1 sin1 - n2 sin2| = %.3g, worst angle error = %.3g rad\n", worst_law,
           worst_angle);
}

static void test_vector_refraction_matches_snell(void)
{
    const Vec2 normal = {0, 1}, down = {0, -1};
    double worst_length = 0, worst_angle = 0;
    for (int p = 0; p < 4; p++) {
        double n1 = pairs[p][0], n2 = pairs[p][1];
        for (int deg = 0; deg <= 89; deg++) {
            double t1 = deg * DEG;
            if (n1 * sin(t1) >= n2) {
                break;
            }
            Vec2 d = {sin(t1), -cos(t1)}, t;
            CHECK(refract_vector(d, normal, n1, n2, &t) == 0);
            double want = asin(n1 * sin(t1) / n2);
            worst_length = fmax(worst_length, fabs(hypot(t.x, t.y) - 1));
            worst_angle = fmax(worst_angle, fabs(vec2_angle(t, down) - want));
            CHECK(close_to(hypot(t.x, t.y), 1, 1e-14));
            CHECK(close_to(vec2_angle(t, down), want, 1e-12));
            CHECK(t.x >= 0 && t.y < 0); /* forward, same side of the normal as d */
        }
    }
    printf("  worst length error = %.3g, worst angle error = %.3g rad\n", worst_length,
           worst_angle);
}

static void test_total_internal_reflection_beyond_critical_angle(void)
{
    const Vec2 normal = {0, 1}, up = {0, 1}, down = {0, -1};
    double tc = critical_angle(1.5, 1.0);
    printf("  glass -> air critical angle = %.7f deg\n", tc / DEG);
    CHECK(close_to(tc, 41.8103149 * DEG, 1e-9));
    double theta2 = 0;
    CHECK(snell_angle(1.5, 1.0, tc - 1e-6, &theta2) == 0);
    CHECK(snell_angle(1.5, 1.0, tc + 1e-6, &theta2) == -1);
    Vec2 below = {sin(tc - 1e-6), -cos(tc - 1e-6)}, above = {sin(tc + 1e-6), -cos(tc + 1e-6)};
    Vec2 out;
    CHECK(refract_vector(below, normal, 1.5, 1.0, &out) == 0);
    CHECK(vec2_angle(out, down) > 89 * DEG);
    for (int deg = 42; deg <= 89; deg++) {
        Vec2 d = {sin(deg * DEG), -cos(deg * DEG)};
        CHECK(refract_vector(d, normal, 1.5, 1.0, &out) == 1);
        CHECK(close_to(vec2_angle(out, up), deg * DEG, 1e-12));
        CHECK(out.x > 0); /* keeps going along the surface */
    }
    CHECK(refract_vector(above, normal, 1.5, 1.0, &out) == 1);
    for (int deg = 0; deg <= 89; deg++) {
        Vec2 d = {sin(deg * DEG), -cos(deg * DEG)};
        CHECK(refract_vector(d, normal, 1.0, 1.5, &out) == 0);
    }
    CHECK(isnan(critical_angle(1.0, 1.5)));
    CHECK(isnan(critical_angle(1.2, 1.2)));
}

static void test_fresnel_energy_and_limits(void)
{
    double worst = 0;
    for (int p = 0; p < 4; p++) {
        double n1 = pairs[p][0], n2 = pairs[p][1];
        for (int k = 0; k <= 899; k++) {
            double t1 = 0.1 * k * DEG;
            Fresnel f = fresnel(n1, n2, t1);
            worst = fmax(worst, fmax(fabs(f.rs + f.ts - 1), fabs(f.rp + f.tp - 1)));
            CHECK(close_to(f.rs + f.ts, 1, 1e-12));
            CHECK(close_to(f.rp + f.tp, 1, 1e-12));
            CHECK(f.rs >= 0 && f.rs <= 1 && f.rp >= 0 && f.rp <= 1);
            if (n1 > n2 && t1 > critical_angle(n1, n2)) {
                CHECK(f.rs == 1 && f.rp == 1 && f.ts == 0 && f.tp == 0);
            }
        }
        Fresnel b = fresnel(n1, n2, brewster_angle(n1, n2));
        printf("  n1 = %.3f, n2 = %.3f: Rp at Brewster %.3g\n", n1, n2, b.rp);
        CHECK(b.rp < 1e-20);
    }
    printf("  worst |R + T - 1| = %.3g\n", worst);
    Fresnel normal = fresnel(1.0, 1.5, 0);
    CHECK_REL(normal.rs, 0.04, 1e-12);
    CHECK_REL(normal.rp, 0.04, 1e-12);
    CHECK(close_to(brewster_angle(1.0, 1.5), atan(1.5), 1e-15));
}

static void test_layered_ray_keeps_invariant(void)
{
    enum { MAX = 64 };
    Vec2 pts[MAX];
    int seg[MAX];
    /* A stack: the exit angle depends only on the first and last index. */
    const double n[5] = {1.0, 1.5, 1.2, 1.8, 1.333}, h[5] = {0, 0.4, 0.7, 0.3, 0};
    for (int deg = 10; deg <= 80; deg += 10) {
        double t0 = deg * DEG;
        RayPath r = trace_layers(n, h, 5, t0, pts, seg, MAX);
        CHECK(r.exit_layer == 4 && r.reflections == 0 && r.points == 6);
        for (int i = 0; i + 1 < r.points; i++) {
            Vec2 d = {pts[i + 1].x - pts[i].x, pts[i + 1].y - pts[i].y};
            double len = hypot(d.x, d.y);
            CHECK(close_to(n[seg[i]] * fabs(d.x) / len, n[0] * sin(t0), 1e-12));
        }
        Vec2 down = {0, -1};
        CHECK(close_to(vec2_angle(r.exit_direction, down), asin(n[0] * sin(t0) / n[4]), 1e-12));
    }
    /* A slab between equal media: exit parallel, shifted by h sin(t0 - t1) / cos t1. */
    const double ns[3] = {1.0, 1.5, 1.0}, hs[3] = {0, 2.0, 0};
    double t0 = 50 * DEG, t1 = asin(sin(t0) / 1.5);
    RayPath r = trace_layers(ns, hs, 3, t0, pts, seg, MAX);
    Vec2 down = {0, -1};
    CHECK(r.exit_layer == 2);
    CHECK(close_to(vec2_angle(r.exit_direction, down), t0, 1e-12));
    /* distance from the exit point to the straight continuation of the incident ray */
    Vec2 exit = pts[2], dir = {sin(t0), -cos(t0)};
    double shift = fabs(exit.x * dir.y - exit.y * dir.x);
    CHECK_REL(shift, 2.0 * sin(t0 - t1) / cos(t1), 1e-12);
    /* Total internal reflection at the n = 1.0 layer: the ray comes back out at t0. */
    const double nt[4] = {1.6, 1.4, 1.0, 1.4}, ht[4] = {0, 0.5, 0.5, 0};
    t0 = 50 * DEG; /* 1.6 sin 50 deg = 1.226 > 1.0 but < 1.4 */
    r = trace_layers(nt, ht, 4, t0, pts, seg, MAX);
    Vec2 up = {0, 1};
    CHECK(r.exit_layer == 0 && r.reflections == 1);
    CHECK(close_to(vec2_angle(r.exit_direction, up), t0, 1e-12));
}

int main(void)
{
    RUN(test_fermat_path_obeys_snell);
    RUN(test_vector_refraction_matches_snell);
    RUN(test_total_internal_reflection_beyond_critical_angle);
    RUN(test_fresnel_energy_and_limits);
    RUN(test_layered_ray_keeps_invariant);
    CHECK_DONE();
}

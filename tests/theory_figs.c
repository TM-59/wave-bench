/* Regenerates the figures of docs/theory and the measured values quoted there:
 *   ./theory_figs docs/theory/figures
 * Every curve and ray is computed by src/refraction.c; nothing is drawn by hand. */
#include "../src/refraction.h"
#include "../src/svg.h"
#include "figs.h"

#include <math.h>
#include <stdio.h>

static const double DEG = 3.14159265358979323846 / 180;
static char dir[512];
FILE *values;

const char *fig_path(const char *name)
{
    static char buf[600];
    snprintf(buf, sizeof buf, "%s/%s", dir, name);
    return buf;
}

/* Crossing predicted by Snell's law: bisection on n1 sin t1 - n2 sin t2, independent of the
 * golden-section search of fermat_crossing. */
static double snell_crossing(double n1, double n2, Vec2 a, Vec2 b)
{
    double lo = fmin(a.x, b.x), hi = fmax(a.x, b.x);
    for (int i = 0; i < 200; i++) {
        double x = 0.5 * (lo + hi);
        double g = n1 * (x - a.x) / hypot(x - a.x, a.y) - n2 * (b.x - x) / hypot(b.x - x, b.y);
        if (g > 0) {
            hi = x;
        } else {
            lo = x;
        }
    }
    return 0.5 * (lo + hi);
}

static int fermat(void)
{
    const double pairs[3][2] = {{1.0, 1.0}, {1.0, 1.5}, {1.5, 1.0}};
    const char *colors[3] = {"#7f7f7f", "#1f77b4", "#d62728"};
    const char *names[3] = {"n1 = n2 = 1 (straight line)", "air to glass, 1 to 1.5",
                            "glass to air, 1.5 to 1"};
    const Vec2 a = {-1, 1}, b = {1, -1};
    static double x[201], l[3][201], mx[3][1], ml[3][1];
    Series s[6];
    for (int p = 0; p < 3; p++) {
        double n1 = pairs[p][0], n2 = pairs[p][1];
        for (int i = 0; i <= 200; i++) {
            x[i] = -1 + 0.01 * i;
            l[p][i] = optical_path(n1, n2, a, b, x[i]);
        }
        mx[p][0] = fermat_crossing(n1, n2, a, b);
        ml[p][0] = optical_path(n1, n2, a, b, mx[p][0]);
        double xs = snell_crossing(n1, n2, a, b);
        fprintf(values, "| Fermat | n1 = %.3f, n2 = %.3f | least-path crossing x = %.9f, Snell "
                        "crossing x = %.9f, difference %.2g |\n",
                n1, n2, mx[p][0], xs, fabs(mx[p][0] - xs));
        s[p] = (Series){names[p], x, l[p], 201, colors[p], SVG_LINE};
        s[3 + p] = (Series){NULL, mx[p], ml[p], 1, colors[p], SVG_DOTS};
    }
    Chart c = {"Optical path from A = (-1, 1) to B = (1, -1)", "crossing point x",
               "optical path n1 |AP| + n2 |PB|", -1, 1, 2.5, 4.5, NULL, 0, 4};
    return svg_plot(fig_path("fermat.svg"), &c, s, 6);
}

static int refraction(void)
{
    const double pairs[4][2] = {{1.0, 1.333}, {1.0, 1.5}, {1.5, 1.0}, {1.333, 1.0}};
    const char *names[4] = {"air to water", "air to glass", "glass to air", "water to air"};
    const char *colors[4] = {"#17becf", "#1f77b4", "#d62728", "#ff7f0e"};
    static double lx[4][901], ly[4][901], dx[4][19], dy[4][19];
    Series s[8];
    for (int p = 0; p < 4; p++) {
        double n1 = pairs[p][0], n2 = pairs[p][1];
        int nl = 0, nd = 0;
        for (int i = 0; i <= 900; i++) {
            double t2;
            if (snell_angle(n1, n2, 0.1 * i * DEG, &t2) == 0) {
                lx[p][nl] = 0.1 * i;
                ly[p][nl++] = t2 / DEG;
            }
        }
        for (int deg = 0; deg <= 90; deg += 5) {
            Vec2 d = {sin(deg * DEG), -cos(deg * DEG)}, normal = {0, 1}, down = {0, -1}, t;
            if (deg < 90 && refract_vector(d, normal, n1, n2, &t) == 0) {
                dx[p][nd] = deg;
                dy[p][nd++] = vec2_angle(t, down) / DEG;
            }
        }
        if (n1 > n2) {
            fprintf(values, "| refraction | %s | critical angle %.7f deg |\n", names[p],
                    critical_angle(n1, n2) / DEG);
        } else {
            double t2;
            snell_angle(n1, n2, 89.999999 * DEG, &t2);
            fprintf(values, "| refraction | %s | largest refraction angle %.4f deg |\n", names[p],
                    t2 / DEG);
        }
        s[p] = (Series){names[p], lx[p], ly[p], nl, colors[p], SVG_LINE};
        s[4 + p] = (Series){NULL, dx[p], dy[p], nd, colors[p], SVG_DOTS};
    }
    Chart c = {"Refraction angle (lines: Snell's law, dots: vector tracer)",
               "angle of incidence (degrees)", "angle of refraction (degrees)", 0, 90, 0, 90, NULL,
               0, 6};
    return svg_plot(fig_path("refraction.svg"), &c, s, 8);
}

static int rays(void)
{
    enum { RAYS = 7 };
    static double sx[2] = {0, 4.2}, sy[2] = {0, 0}, rx[RAYS][3], ry[RAYS][3];
    Series s[RAYS + 1];
    s[0] = (Series){"surface: glass (below), air (above)", sx, sy, 2, "#444", SVG_LINE};
    int transmitted = 0, reflected = 0;
    for (int k = 0; k < RAYS; k++) {
        double t = (10 + 10 * k) * DEG;
        Vec2 d = {sin(t), cos(t)}, normal = {0, -1}, out; /* going up from glass into air */
        int tir = refract_vector(d, normal, 1.5, 1.0, &out);
        Vec2 hit = {tan(t), 0};
        rx[k][0] = 0;
        ry[k][0] = -1;
        rx[k][1] = hit.x;
        ry[k][1] = 0;
        rx[k][2] = hit.x + 1.2 * out.x;
        ry[k][2] = 1.2 * out.y;
        if (tir) {
            reflected++;
        } else {
            transmitted++;
        }
        s[1 + k] = (Series){k == 0 ? "transmitted (below critical angle)"
                            : (tir && k == 4) ? "totally reflected (beyond it)"
                                              : NULL,
                            rx[k], ry[k], 3, tir ? "#d62728" : "#1f77b4", SVG_LINE};
        fprintf(values, "| rays | incidence %2d deg | %s, leaves at %.4f deg from the normal |\n",
                10 + 10 * k, tir ? "reflected" : "transmitted",
                vec2_angle(out, tir ? (Vec2){0, -1} : (Vec2){0, 1}) / DEG);
    }
    fprintf(values, "| rays | glass to air | %d transmitted, %d reflected; critical angle %.4f deg |\n",
            transmitted, reflected, critical_angle(1.5, 1.0) / DEG);
    Chart c = {"Rays from a point in glass (n = 1.5) to air: critical angle 41.8 degrees", "x",
               "y", 0, 4.2, -1.05, 1.05, NULL, 0, 6};
    return svg_plot(fig_path("rays.svg"), &c, s, 1 + RAYS);
}

static int fresnel_figure(void)
{
    static double t[901], r[4][901];
    for (int i = 0; i <= 900; i++) {
        t[i] = 0.1 * i;
        Fresnel in = fresnel(1.0, 1.5, t[i] * DEG), out = fresnel(1.5, 1.0, t[i] * DEG);
        r[0][i] = in.rs;
        r[1][i] = in.rp;
        r[2][i] = out.rs;
        r[3][i] = out.rp;
    }
    Fresnel n0 = fresnel(1.0, 1.5, 0);
    fprintf(values, "| Fresnel | air to glass | normal incidence R = %.6f; Brewster angle %.4f deg, "
                    "Rp there %.2g |\n",
            n0.rs, brewster_angle(1.0, 1.5) / DEG,
            fresnel(1.0, 1.5, brewster_angle(1.0, 1.5)).rp);
    fprintf(values, "| Fresnel | glass to air | Brewster angle %.4f deg, Rp there %.2g; R = 1 "
                    "from %.4f deg |\n",
            brewster_angle(1.5, 1.0) / DEG, fresnel(1.5, 1.0, brewster_angle(1.5, 1.0)).rp,
            critical_angle(1.5, 1.0) / DEG);
    Series s[4] = {{"Rs, air to glass", t, r[0], 901, "#1f77b4", SVG_LINE},
                   {"Rp, air to glass", t, r[1], 901, "#17becf", SVG_LINE},
                   {"Rs, glass to air", t, r[2], 901, "#d62728", SVG_LINE},
                   {"Rp, glass to air", t, r[3], 901, "#ff7f0e", SVG_LINE}};
    Chart c = {"Fresnel reflectance, n = 1.5", "angle of incidence (degrees)",
               "fraction of power reflected", 0, 90, 0, 1, NULL, 0, 6};
    return svg_plot(fig_path("fresnel.svg"), &c, s, 4);
}

static int layers(void)
{
    enum { MAX = 32, LINES = 7 };
    const double n[5] = {1.0, 1.5, 1.2, 1.8, 1.333}, h[5] = {0, 0.4, 0.7, 0.3, 0};
    const double nt[4] = {1.6, 1.4, 1.0, 1.4}, ht[4] = {0, 0.5, 0.5, 0};
    static double ix[LINES][2], iy[LINES][2], px[4][MAX], py[4][MAX];
    Series s[LINES + 4];
    const double depth[4] = {0, -0.4, -1.1, -1.4}, tdepth[3] = {0, -0.5, -1.0};
    for (int k = 0; k < 4; k++) {
        ix[k][0] = -2.5;
        ix[k][1] = 2.6;
        iy[k][0] = iy[k][1] = depth[k];
        s[k] = (Series){k == 0 ? "interfaces" : NULL, ix[k], iy[k], 2, "#999", SVG_LINE};
    }
    for (int k = 0; k < 3; k++) {
        ix[4 + k][0] = 3.0;
        ix[4 + k][1] = 9.5;
        iy[4 + k][0] = iy[4 + k][1] = tdepth[k];
        s[4 + k] = (Series){NULL, ix[4 + k], iy[4 + k], 2, "#999", SVG_LINE};
    }
    const double angles[3] = {20, 40, 60};
    const char *colors[3] = {"#1f77b4", "#2ca02c", "#9467bd"};
    const char *names[3] = {"20 degrees", "40 degrees", "60 degrees"};
    Vec2 pts[MAX];
    for (int a = 0; a < 3; a++) {
        RayPath r = trace_layers(n, h, 5, angles[a] * DEG, pts, NULL, MAX);
        for (int i = 0; i < r.points; i++) {
            px[a][i] = pts[i].x;
            py[a][i] = pts[i].y;
        }
        Vec2 down = {0, -1};
        fprintf(values, "| layers | 1.0, 1.5, 1.2, 1.8, 1.333 at %.0f deg | exit %.6f deg, "
                        "arcsin(n0 sin t0 / n4) = %.6f deg |\n",
                angles[a], vec2_angle(r.exit_direction, down) / DEG,
                asin(sin(angles[a] * DEG) / 1.333) / DEG);
        s[LINES + a] = (Series){names[a], px[a], py[a], r.points, colors[a], SVG_LINE_DOTS};
    }
    RayPath r = trace_layers(nt, ht, 4, 50 * DEG, pts, NULL, MAX);
    for (int i = 0; i < r.points; i++) {
        px[3][i] = pts[i].x + 4.2;
        py[3][i] = pts[i].y;
    }
    Vec2 up = {0, 1};
    fprintf(values, "| layers | 1.6, 1.4, 1.0, 1.4 at 50 deg | %d reflection, returns at %.6f deg |\n",
            r.reflections, vec2_angle(r.exit_direction, up) / DEG);
    s[LINES + 3] = (Series){"50 degrees, reflected at n = 1.0", px[3], py[3], r.points, "#d62728",
                            SVG_LINE_DOTS};
    Chart c = {"Rays through two stacks of layers", "x", "y", -2.5, 9.5, -3, 3, NULL, 0, 6};
    return svg_plot(fig_path("layers.svg"), &c, s, LINES + 4);
}

int main(int argc, char **argv)
{
    if (argc != 2) {
        fprintf(stderr, "usage: %s <figure directory>\n", argv[0]);
        return 2;
    }
    snprintf(dir, sizeof dir, "%s", argv[1]);
    values = fopen(fig_path("values.md"), "w");
    if (!values) {
        return 1;
    }
    fprintf(values, "# Measured values\n\nWritten by `make theory-figs` (tests/theory_figs.c); "
                    "do not edit by hand.\n\n| Figure | Case | Value |\n|---|---|---|\n");
    int rc = fermat() | refraction() | rays() | fresnel_figure() | layers() |
             figs_lens() | figs_rlc() | figs_induction() | figs_particle() | figs_strings();
    fclose(values);
    if (rc != 0) {
        fprintf(stderr, "theory_figs: could not write a figure\n");
        return 1;
    }
    printf("theory_figs: wrote the figures and values.md to %s\n", dir);
    return 0;
}

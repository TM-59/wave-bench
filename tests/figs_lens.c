/* Figures and measured values of docs/theory/02-thin-lens.md. */
#include "../src/lens.h"
#include "../src/svg.h"
#include "figs.h"

#include <math.h>
#include <stdio.h>

static const Lens CONVEX = {1.5, 100, -100, 0}, CONCAVE = {1.5, -100, 100, 0};

/* S06: rays from two object points through a lens of 5 mm. */
static int rays(void)
{
    enum { R = 5 };
    const Lens lens = {1.5, 100, -100, 5};
    static double x[2 * R][4], y[2 * R][4];
    double sx[2][41], sy[41], ax[2] = {-160, 340}, ay[2] = {0, 0};
    Series s[2 * R + 5];
    int n = 0;
    for (int k = 0; k < 2; k++) {
        const Vec2 object = {-150, k ? 8 : 0};
        for (int i = 0; i < R; i++) {
            double length = hypot(150, 6.0 * (i - 2) - object.y);
            Vec2 p = object, d = {150 / length, (6.0 * (i - 2) - object.y) / length}, in;
            if (lens_trace(&lens, &p, &d, &in) != 0) {
                return -1;
            }
            double end = 330, *px = x[n], *py = y[n];
            px[0] = object.x, py[0] = object.y;
            px[1] = in.x, py[1] = in.y;
            px[2] = p.x, py[2] = p.y;
            px[3] = end, py[3] = p.y + (end - p.x) * d.y / d.x;
            s[n] = (Series){i ? NULL : k ? "from a point 8 mm above it" : "from a point on the axis", px, py,
                            4, k ? "#1f77b4" : "#d62728", SVG_LINE};
            n++;
        }
        Vec2 image;
        if (lens_image(&lens, object, 1, &image) != 0) {
            return -1;
        }
        fprintf(values, "| lens rays | object at (-150, %.0f), 5 mm lens | image at (%.4f, %.4f) mm |\n",
                object.y, image.x, image.y);
    }
    for (int i = 0; i <= 40; i++) {
        sy[i] = -18 + 0.9 * i;
        sx[0][i] = 100 - sqrt(1e4 - sy[i] * sy[i]);
        sx[1][i] = 5 - sx[0][i];
    }
    s[n++] = (Series){"surfaces of the lens", sx[0], sy, 41, "#555555", SVG_LINE};
    s[n++] = (Series){NULL, sx[1], sy, 41, "#555555", SVG_LINE};
    s[n++] = (Series){NULL, ax, ay, 2, "#bbbbbb", SVG_LINE};
    Chart c = {"Rays through a biconvex lens, f = 100 mm", "x (mm)", "y (mm), stretched", -160, 340, -20,
               20, NULL, 0, 10};
    return svg_plot(fig_path("lens-rays.svg"), &c, s, n);
}

/* S06, S07: image distance and magnification against the object distance. */
static int image(void)
{
    enum { M = 200, D = 14 };
    static double lx[3][M], ly[3][M], mx[3][M], my[3][M];
    double x[2][D], y[2][D], ux[2][D], m[2][D];
    double worst_position = 0, worst_size = 0;
    int count[2] = {0, 0};
    for (int i = 0; i < M; i++) {
        /* the converging lens on both sides of s = f, then the diverging one */
        double at[3] = {5 + 92.0 * i / (M - 1), 103 + 397.0 * i / (M - 1), 5 + 495.0 * i / (M - 1)};
        for (int k = 0; k < 3; k++) {
            double f = k == 2 ? -100 : 100;
            lx[k][i] = at[k];
            ly[k][i] = lens_image_distance(f, at[k]);
            mx[k][i] = at[k] / 100;
            my[k][i] = lens_magnification(f, at[k]);
        }
    }
    for (int k = 0; k < 2; k++) {
        for (int i = 0; i < D; i++) {
            double s = 25 + 35.0 * i, f = k ? -100 : 100;
            Vec2 at;
            if (lens_image(k ? &CONCAVE : &CONVEX, (Vec2){-s, 0.02}, 0.02, &at) != 0) {
                return -1;
            }
            worst_position = fmax(worst_position, fabs(at.x / lens_image_distance(f, s) - 1));
            worst_size = fmax(worst_size, fabs(at.y / 0.02 / lens_magnification(f, s) - 1));
            if (fabs(at.x) <= 500) {
                x[k][count[k]] = s;
                y[k][count[k]] = at.x;
                ux[k][count[k]] = s / 100;
                m[k][count[k]++] = at.y / 0.02;
            }
        }
    }
    fprintf(values, "| lens image | 28 traced images, h = 0.0002 f | largest relative error of s' %.2e, of "
                    "the magnification %.2e |\n", worst_position, worst_size);
    double zx[2] = {0, 500}, zy[2] = {0, 0}, vx[2] = {0, 5};
    Series a[6] = {{"f = 100 mm", lx[0], ly[0], M, "#d62728", SVG_LINE},
                   {NULL, lx[1], ly[1], M, "#d62728", SVG_LINE},
                   {"f = -100 mm", lx[2], ly[2], M, "#1f77b4", SVG_LINE},
                   {"traced rays", x[0], y[0], count[0], "#d62728", SVG_DOTS},
                   {NULL, x[1], y[1], count[1], "#1f77b4", SVG_DOTS},
                   {NULL, zx, zy, 2, "#888888", SVG_LINE}};
    Chart ca = {"Image distance", "object distance s (mm)", "image distance s' (mm)", 0, 500, -500, 500,
                NULL, 0, 5};
    Series b[6] = {{"f = 100 mm", mx[0], my[0], M, "#d62728", SVG_LINE},
                   {NULL, mx[1], my[1], M, "#d62728", SVG_LINE},
                   {"f = -100 mm", mx[2], my[2], M, "#1f77b4", SVG_LINE},
                   {"traced rays", ux[0], m[0], count[0], "#d62728", SVG_DOTS},
                   {NULL, ux[1], m[1], count[1], "#1f77b4", SVG_DOTS},
                   {NULL, vx, zy, 2, "#888888", SVG_LINE}};
    Chart cb = {"Magnification", "object distance s / |f|", "magnification M", 0, 5, -5, 5, NULL, 0, 5};
    return svg_plot(fig_path("lens-image.svg"), &ca, a, 6) |
           svg_plot(fig_path("lens-magnification.svg"), &cb, b, 6);
}

/* S08: 1/s' - 1/f in units of h^2 / f^3 against the shape. */
static int shape(void)
{
    enum { M = 101, D = 17 };
    double lx[M], ly[M], x[D], y[D];
    for (int i = 0; i < M; i++) {
        double q = -2 + 0.04 * i;
        /* q = +-1 has a flat side, so the radii come from the curvatures */
        Lens lens = {1.5, 100 / (1 + q), 100 / (q - 1), 0};
        lx[i] = q;
        ly[i] = lens_aberration(&lens, INFINITY, 1) * 1e6;
    }
    for (int i = 0; i < D; i++) {
        double q = -2 + 0.25 * i, focus;
        Lens lens = {1.5, 100 / (1 + q), 100 / (q - 1), 0};
        if (lens_focus(&lens, 1, &focus) != 0) {
            return -1;
        }
        x[i] = q;
        y[i] = (1 / focus - 0.01) * 1e6;
        fprintf(values, "| lens shape | q = %.2f, h = f / 100 | (1/s' - 1/f) f^3 / h^2 = %.5f, third order %.5f "
                        "|\n", q, y[i], lens_aberration(&lens, INFINITY, 1) * 1e6);
    }
    Series s[2] = {{"third-order theory", lx, ly, M, "#555555", SVG_LINE},
                   {"traced rays", x, y, D, "#d62728", SVG_DOTS}};
    Chart c = {"Spherical aberration against the shape", "shape factor q", "(1/s' - 1/f) f^3 / h^2", -2, 2, 0,
               12, "least", lens_best_shape(1.5, -1), 4};
    return svg_plot(fig_path("lens-aberration.svg"), &c, s, 2);
}

/* S08: growth with the aperture. */
static int aperture(void)
{
    enum { D = 13 };
    double x[D], y[D], lx[2] = {-3, 0}, ly[2];
    for (int i = 0; i < D; i++) {
        double h = 100 * pow(10, -3 + 0.2 * i), focus;
        if (lens_focus(&CONVEX, h, &focus) != 0) {
            return -1;
        }
        x[i] = log10(h / 100);
        y[i] = log10((1 / focus - 0.01) * 100);
        fprintf(values, "| lens aperture | h / f = %.5f | f / s' - 1 = %.4e, third order %.4e |\n", h / 100,
                (1 / focus - 0.01) * 100, lens_aberration(&CONVEX, INFINITY, h) * 100);
    }
    for (int i = 0; i < 2; i++) {
        ly[i] = log10(lens_aberration(&CONVEX, INFINITY, 100 * pow(10, lx[i])) * 100);
    }
    Series s[2] = {{"third-order theory", lx, ly, 2, "#555555", SVG_LINE},
                   {"traced rays", x, y, D, "#d62728", SVG_DOTS}};
    Chart c = {"Focus error of a biconvex lens", "log10 of h / f", "log10 of f / s' - 1", -3, 0, -6, 0, NULL, 0,
               6};
    return svg_plot(fig_path("lens-aperture.svg"), &c, s, 2);
}

int figs_lens(void)
{
    return rays() | image() | shape() | aperture();
}

/* Self-contained SVG line and point charts. */
#include "svg.h"

#include <stdio.h>

#define W 720
#define H 420
#define ML 70
#define MR 20
#define MT 44
#define MB 56

/* Write text with the XML special characters escaped. */
static void text(FILE *fp, const char *s)
{
    for (; *s; s++) {
        if (*s == '<') {
            fputs("&lt;", fp);
        } else if (*s == '>') {
            fputs("&gt;", fp);
        } else if (*s == '&') {
            fputs("&amp;", fp);
        } else {
            fputc(*s, fp);
        }
    }
}

static void extend(const Series *s, int axis, double *lo, double *hi, int *first)
{
    const double *v = axis ? s->y : s->x;
    for (int i = 0; i < s->count; i++) {
        if (*first || v[i] < *lo) {
            *lo = v[i];
        }
        if (*first || v[i] > *hi) {
            *hi = v[i];
        }
        *first = 0;
    }
}

int svg_plot(const char *path, const Chart *chart, const Series *series, int nseries)
{
    if (nseries < 1) {
        return -1;
    }
    double x0 = chart->xmin, x1 = chart->xmax, y0 = chart->ymin, y1 = chart->ymax;
    if (x1 <= x0) {
        int first = 1;
        for (int s = 0; s < nseries; s++) {
            extend(&series[s], 0, &x0, &x1, &first);
        }
        if (x1 <= x0) {
            x1 = x0 + 1;
        }
    }
    if (y1 <= y0) {
        int first = 1;
        for (int s = 0; s < nseries; s++) {
            extend(&series[s], 1, &y0, &y1, &first);
        }
        if (y1 <= y0) {
            y0 -= 0.5;
            y1 += 0.5;
        }
        double pad = 0.05 * (y1 - y0);
        y0 -= pad;
        y1 += pad;
    }
    FILE *fp = fopen(path, "w");
    if (!fp) {
        return -1;
    }
    double pw = W - ML - MR, ph = H - MT - MB;
#define PX(v) (ML + ((v) - x0) / (x1 - x0) * pw)
#define PY(v) (MT + ph - ((v) - y0) / (y1 - y0) * ph)
    fprintf(fp,
            "<svg xmlns=\"http://www.w3.org/2000/svg\" viewBox=\"0 0 %d %d\" width=\"%d\" "
            "height=\"%d\" font-family=\"sans-serif\" font-size=\"12\">\n",
            W, H, W, H);
    fprintf(fp, "<rect width=\"%d\" height=\"%d\" fill=\"#ffffff\"/>\n", W, H);
    fprintf(fp, "<text x=\"%d\" y=\"26\" font-size=\"16\" font-weight=\"bold\" fill=\"#222\">",
            ML);
    text(fp, chart->title);
    fputs("</text>\n", fp);
    int ticks = chart->ticks > 0 ? chart->ticks : 5;
    for (int k = 0; k <= ticks; k++) {
        double f = (double)k / ticks, px = ML + f * pw, py = MT + ph - f * ph;
        fprintf(fp, "<line x1=\"%.1f\" y1=\"%d\" x2=\"%.1f\" y2=\"%.0f\" stroke=\"#e3e3e3\"/>\n", px,
                MT, px, MT + ph);
        fprintf(fp, "<line x1=\"%d\" y1=\"%.1f\" x2=\"%.0f\" y2=\"%.1f\" stroke=\"#e3e3e3\"/>\n", ML,
                py, ML + pw, py);
        fprintf(fp, "<text x=\"%.1f\" y=\"%.0f\" text-anchor=\"middle\" fill=\"#444\">%.3g</text>\n",
                px, MT + ph + 18, x0 + f * (x1 - x0));
        fprintf(fp, "<text x=\"%d\" y=\"%.1f\" text-anchor=\"end\" fill=\"#444\">%.3g</text>\n",
                ML - 8, py + 4, y0 + f * (y1 - y0));
    }
    fprintf(fp, "<rect x=\"%d\" y=\"%d\" width=\"%.0f\" height=\"%.0f\" fill=\"none\" stroke=\"#888\"/>\n",
            ML, MT, pw, ph);
    fprintf(fp, "<text x=\"%.0f\" y=\"%d\" text-anchor=\"middle\" fill=\"#222\">", ML + pw / 2,
            H - 12);
    text(fp, chart->xlabel);
    fprintf(fp,
            "</text>\n<text transform=\"translate(16 %.0f) rotate(-90)\" text-anchor=\"middle\" "
            "fill=\"#222\">",
            MT + ph / 2);
    text(fp, chart->ylabel);
    fputs("</text>\n", fp);
    if (chart->vlabel && chart->vline >= x0 && chart->vline <= x1) {
        fprintf(fp,
                "<line x1=\"%.1f\" y1=\"%d\" x2=\"%.1f\" y2=\"%.0f\" stroke=\"#666\" "
                "stroke-dasharray=\"5 4\"/>\n<text x=\"%.1f\" y=\"%.0f\" fill=\"#444\">",
                PX(chart->vline), MT, PX(chart->vline), MT + ph, PX(chart->vline) + 4, MT + ph - 8);
        text(fp, chart->vlabel);
        fputs("</text>\n", fp);
    }
    fprintf(fp, "<defs><clipPath id=\"plot\"><rect x=\"%d\" y=\"%d\" width=\"%.0f\" height=\"%.0f\"/>"
                "</clipPath></defs>\n<g clip-path=\"url(#plot)\">\n",
            ML, MT, pw, ph);
    for (int s = 0; s < nseries; s++) {
        const Series *sr = &series[s];
        if (sr->style != SVG_DOTS) {
            fprintf(fp, "<polyline fill=\"none\" stroke=\"%s\" stroke-width=\"2\" points=\"",
                    sr->color);
            for (int i = 0; i < sr->count; i++) {
                fprintf(fp, "%.1f,%.1f ", PX(sr->x[i]), PY(sr->y[i]));
            }
            fprintf(fp, "\"/>\n");
        }
        if (sr->style != SVG_LINE) {
            for (int i = 0; i < sr->count; i++) {
                fprintf(fp, "<circle cx=\"%.1f\" cy=\"%.1f\" r=\"3.5\" fill=\"%s\"/>\n",
                        PX(sr->x[i]), PY(sr->y[i]), sr->color);
            }
        }
    }
    fprintf(fp, "</g>\n");
    /* Legend on a white card, in the first corner that covers the least of the data. */
    int named = 0;
    for (int s = 0; s < nseries; s++) {
        named += series[s].name != NULL;
    }
    double lh = 18 * named + 8, lx = 0, ly = 0;
    long least = -1;
    for (int corner = 0; corner < 4 && named > 0; corner++) {
        double cx = corner % 2 ? ML + 6 : ML + pw - 230, cy = corner / 2 ? MT + ph - lh - 4 : MT + 4;
        long covered = 0;
        for (int s = 0; s < nseries; s++) {
            const Series *sr = &series[s];
            for (int i = 0; i < sr->count; i++) {
                /* 20 points along each segment, so that long straight lines count too */
                int parts = i + 1 < sr->count && sr->style != SVG_DOTS ? 20 : 1;
                for (int k = 0; k < parts; k++) {
                    double f = k / 20.0, x = PX(sr->x[i]), y = PY(sr->y[i]);
                    if (parts > 1) {
                        x += f * (PX(sr->x[i + 1]) - x);
                        y += f * (PY(sr->y[i + 1]) - y);
                    }
                    covered += x > cx - 6 && x < cx + 230 && y > cy - 6 && y < cy + lh + 6;
                }
            }
        }
        if (least < 0 || covered < least) {
            least = covered;
            lx = cx;
            ly = cy;
        }
    }
    if (named > 0) {
        fprintf(fp,
                "<rect x=\"%.0f\" y=\"%.0f\" width=\"224\" height=\"%.0f\" fill=\"#ffffff\" "
                "fill-opacity=\"0.9\" stroke=\"#ccc\"/>\n",
                lx, ly, lh);
    }
    for (int s = 0, row = 0; s < nseries; s++) {
        if (!series[s].name) {
            continue;
        }
        double ky = ly + 12 + 18 * row++;
        if (series[s].style == SVG_DOTS) {
            fprintf(fp, "<circle cx=\"%.0f\" cy=\"%.0f\" r=\"4\" fill=\"%s\"/>", lx + 14, ky,
                    series[s].color);
        } else {
            fprintf(fp,
                    "<line x1=\"%.0f\" y1=\"%.0f\" x2=\"%.0f\" y2=\"%.0f\" stroke=\"%s\" "
                    "stroke-width=\"2\"/>",
                    lx + 6, ky, lx + 22, ky, series[s].color);
        }
        fprintf(fp, "<text x=\"%.0f\" y=\"%.0f\" fill=\"#222\">", lx + 28, ky + 4);
        text(fp, series[s].name);
        fputs("</text>\n", fp);
    }
#undef PX
#undef PY
    fprintf(fp, "</svg>\n");
    return fclose(fp) == 0 ? 0 : -1;
}

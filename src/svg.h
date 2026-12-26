/* Self-contained SVG line and point charts for the figures of docs/theory. */
#ifndef SVG_H
#define SVG_H

enum { SVG_LINE = 0, SVG_DOTS = 1, SVG_LINE_DOTS = 2 };

typedef struct {
    const char *name;  /* legend text; NULL leaves the series out of the legend */
    const double *x;   /* count abscissae */
    const double *y;   /* count ordinates */
    int count;
    const char *color; /* any SVG colour */
    int style;         /* SVG_LINE, SVG_DOTS or SVG_LINE_DOTS */
} Series;

typedef struct {
    const char *title;
    const char *xlabel;
    const char *ylabel;
    double xmin, xmax; /* axis range; taken from the data when xmax <= xmin */
    double ymin, ymax; /* axis range; taken from the data when ymax <= ymin */
    const char *vlabel; /* when not NULL, a dashed vertical line at x = vline with this label */
    double vline;
    int ticks; /* divisions of each axis; 5 when 0 */
} Chart;

/* Write the chart to path. Returns 0 on success. */
int svg_plot(const char *path, const Chart *chart, const Series *series, int nseries);

#endif

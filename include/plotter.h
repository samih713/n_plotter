#ifndef PLOTTER_H
#define PLOTTER_H

#include <stddef.h>

typedef struct {
    double x;
    double y;
} point_t;

/* Options for plotting */
typedef struct {
    const char *title;      /* Optional title */
    int show_axes;          /* 1 to show axes, 0 to hide */
    int draw_box;           /* 1 to draw outer bounding box */
    int auto_margin;        /* if true compute margins for labels */
    double padding_frac;    /* fractional padding (0.05 default) */
    int menu_style;         /* 1 for menuconfig-like framed UI */
    int use_color;          /* enable color pairs if terminal supports */
    char point_char;        /* character to draw points (default 'o') */
    char line_char;         /* character to draw line (default '#') */
    int interactive;        /* 1 for interactive (pan/zoom/toggle) */
} plot_options_t;

/* Initialize default options */
plot_options_t plot_default_options(void);

/* Plot a set of points. If line_slope/line_intercept are not NaN, also plot the line y = m x + c. */
int plot_points(const point_t *pts, size_t n,
                double line_slope, double line_intercept,
                const plot_options_t *opt);

/* Convenience: plot only a line y = m x + c across a given x-range (min_x,max_x). */
int plot_line(double m, double c, double min_x, double max_x, const plot_options_t *opt);

#endif /* PLOTTER_H */

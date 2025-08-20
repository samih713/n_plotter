# n_plotter

A minimal terminal-based 2D scatter + line plotter using ncurses in C. Suitable for visualizing linear regression results (scatter of data points plus fitted line) directly in the terminal.

## Features

- Provide an array of `point_t { double x; double y; }` to plot scatter points.
- Optionally overlay a line `y = m x + c`.
- Automatic axis range detection with padding.
- Draws axes (only if they intersect the plotting region) and optional bounding box.
- Tick labels (coarse, 4 intervals each axis) with scientific-style formatting.
- Simple API: `plot_points` and `plot_line`.

## Build

Requires ncurses development headers.

```
make
```

## Run demo

```
make run
```
Press `q` to quit the plot view.

## Usage

```
#include "plotter.h"

int main() {
    point_t pts[] = {{0,2},{0.5,2.9},{1,3.4},{1.5,4.1}};
    plot_options_t opt = plot_default_options();
    opt.title = "Regression";
    plot_points(pts, sizeof(pts)/sizeof(pts[0]), /* slope */ 1.5, /* intercept */ 2.0, &opt);
    return 0;
}
```

To plot only points (no line) pass `NAN` (or `0.0/0.0`) for slope & intercept.

```
plot_points(pts, n, NAN, NAN, &opt);
```

To just plot a line over a chosen x-range:

```
plot_line(m, c, x_min, x_max, &opt);
```

## Limitations / Next Steps

- Adaptive tick spacing could be improved (currently fixed number of ticks).
- No zoom/pan interactivity yet.
- Overlapping labels may occur in very small terminals.
- Only one line overlay supported; could be extended for multiple.

PRs / improvements welcome.

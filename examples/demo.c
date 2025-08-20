/* Demo: generate a large noisy dataset resembling a linear regression scenario */
#include "plotter.h"
#include <math.h>
#include <stdlib.h>
#include <time.h>
#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

static double rand_uniform(void) { return (double)rand() / (double)RAND_MAX; }

/* Approximate Gaussian using Box-Muller */
static double rand_normal(void) {
    double u1 = rand_uniform();
    double u2 = rand_uniform();
    if (u1 < 1e-12) u1 = 1e-12;
    double r = sqrt(-2.0 * log(u1));
    double theta = 2.0 * M_PI * u2;
    return r * cos(theta); /* one sample */
}

int main(void) {
    srand((unsigned)time(NULL));
    const size_t N = 600;          /* many points */
    const double m = 1.7;          /* true slope */
    const double c = 5.0;          /* true intercept */
    const double x_min = -50.0;
    const double x_max =  50.0;
    const double noise_sigma = 8.0; /* noise scale */

    point_t *pts = (point_t*)malloc(sizeof(point_t)*N);
    if (!pts) return 1;

    for (size_t i=0;i<N;i++) {
        double x = x_min + (x_max - x_min) * (double)i / (double)(N-1); /* evenly spaced */
        /* Add some jitter to x to avoid perfect spacing */
        x += (rand_uniform() - 0.5) * 0.8;
        double noise = rand_normal() * noise_sigma;
        double y = m * x + c + noise;
        pts[i].x = x; pts[i].y = y;
    }

    plot_options_t opt = plot_default_options();
    opt.title = "Noisy Linear Regression Cloud";
    /* Thinner line already '.' by default; keep axes & box */
    plot_points(pts, N, m, c, &opt);
    free(pts);
    return 0;
}

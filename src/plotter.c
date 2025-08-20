// Raylib-based plotting implementation
#include "plotter.h"
#include <raylib.h>
#include <math.h>
#include <float.h>
#include <stdlib.h>
#include <string.h>
#include <stdio.h>

#ifndef NAN
#define NAN (0.0/0.0)
#endif

plot_options_t plot_default_options(void) {
    plot_options_t o;
    o.title = "n_plotter";
    o.show_axes = 1;
    o.draw_box = 1;
    o.auto_margin = 1;
    o.padding_frac = 0.05;
    o.menu_style = 1;      // not really used now but kept for API stability
    o.use_color = 1;
    o.point_char = 'o';
    o.line_char = '.';
    o.interactive = 1;
    return o;
}

static int is_nan(double v) { return v != v; }

static void compute_bounds(const point_t *pts, size_t n, double *min_x, double *max_x, double *min_y, double *max_y) {
    *min_x = DBL_MAX; *max_x = -DBL_MAX; *min_y = DBL_MAX; *max_y = -DBL_MAX;
    for (size_t i=0;i<n;i++) {
        if (pts[i].x < *min_x) *min_x = pts[i].x;
        if (pts[i].x > *max_x) *max_x = pts[i].x;
        if (pts[i].y < *min_y) *min_y = pts[i].y;
        if (pts[i].y > *max_y) *max_y = pts[i].y;
    }
}

static void apply_padding(double *min_v, double *max_v, double frac) {
    if (*max_v - *min_v <= 0) {
        double mid = (*max_v + *min_v)/2.0;
        double pad = (fabs(mid) + 1.0) * frac;
        *min_v = mid - pad;
        *max_v = mid + pad;
    } else {
        double span = *max_v - *min_v;
        double pad = span * frac;
        *min_v -= pad;
        *max_v += pad;
    }
}

// Transform world -> screen (inside plotting rectangle)
static float map_x(double x, double min_x, double max_x, float left, float width) {
    if (max_x - min_x == 0) return left;
    double t = (x - min_x)/(max_x - min_x);
    return (float)(left + t * width);
}
static float map_y(double y, double min_y, double max_y, float top, float height) {
    if (max_y - min_y == 0) return top + height/2.0f;
    double t = (y - min_y)/(max_y - min_y);
    return (float)(top + (1.0 - t) * height); // invert
}

int plot_points(const point_t *pts, size_t n,
                double line_slope, double line_intercept,
                const plot_options_t *opt) {
    if (!opt) { static plot_options_t d; d = plot_default_options(); opt = &d; }

    int screenW = 1200;
    int screenH = 800;
    SetConfigFlags(FLAG_WINDOW_RESIZABLE | FLAG_VSYNC_HINT);
    InitWindow(screenW, screenH, opt->title ? opt->title : "n_plotter");
    SetTargetFPS(60);

    // Determine initial bounds
    double min_x, max_x, min_y, max_y;
    if (n > 0) {
        compute_bounds(pts, n, &min_x, &max_x, &min_y, &max_y);
    } else if (!is_nan(line_slope) && !is_nan(line_intercept)) {
        min_x = -10; max_x = 10;
        min_y = line_slope*min_x + line_intercept;
        max_y = line_slope*max_x + line_intercept;
        if (min_y > max_y) { double t=min_y; min_y=max_y; max_y=t; }
    } else {
        min_x = -1; max_x = 1; min_y = -1; max_y = 1;
    }
    if (!is_nan(line_slope) && !is_nan(line_intercept)) {
        double y1 = line_slope*min_x + line_intercept;
        double y2 = line_slope*max_x + line_intercept;
        if (y1 < min_y) min_y = y1; if (y1 > max_y) max_y = y1;
        if (y2 < min_y) min_y = y2; if (y2 > max_y) max_y = y2;
    }
    apply_padding(&min_x,&max_x,opt->padding_frac);
    apply_padding(&min_y,&max_y,opt->padding_frac);
    double orig_min_x=min_x, orig_max_x=max_x, orig_min_y=min_y, orig_max_y=max_y;

    int show_axes = opt->show_axes;
    int draw_box_local = opt->draw_box;
    int show_line = !(is_nan(line_slope) || is_nan(line_intercept));

    const float sidePanelWidth = 240.0f; // legend/info
    const float margin = 15.0f;

    while (!WindowShouldClose()) {
        if (IsWindowResized()) { screenW = GetScreenWidth(); screenH = GetScreenHeight(); }

        // Input
        if (IsKeyPressed(KEY_Q) || IsKeyPressed(KEY_ESCAPE)) break;
        if (IsKeyPressed(KEY_A)) show_axes = !show_axes;
        if (IsKeyPressed(KEY_B)) draw_box_local = !draw_box_local;
        if (IsKeyPressed(KEY_L)) show_line = !show_line;
        if (IsKeyPressed(KEY_R)) { min_x=orig_min_x; max_x=orig_max_x; min_y=orig_min_y; max_y=orig_max_y; }
    if (IsKeyPressed(KEY_EQUAL) || IsKeyPressed(KEY_KP_ADD)) { /* zoom in */
            double zx=(max_x-min_x)*0.1, zy=(max_y-min_y)*0.1; min_x+=zx; max_x-=zx; min_y+=zy; max_y-=zy;
            if (min_x>=max_x||min_y>=max_y){min_x=orig_min_x;max_x=orig_max_x;min_y=orig_min_y;max_y=orig_max_y;}
        }
        if (IsKeyPressed(KEY_MINUS) || IsKeyPressed(KEY_KP_SUBTRACT)) {
            double zx=(max_x-min_x)*0.1, zy=(max_y-min_y)*0.1; min_x-=zx; max_x+=zx; min_y-=zy; max_y+=zy; }
        double panFrac = 0.1;
        if (IsKeyDown(KEY_LEFT)  || IsKeyDown(KEY_H)) { double dx=(max_x-min_x)*panFrac; min_x-=dx; max_x-=dx; }
        if (IsKeyDown(KEY_RIGHT) || IsKeyDown(KEY_L)) { double dx=(max_x-min_x)*panFrac; min_x+=dx; max_x+=dx; }
        if (IsKeyDown(KEY_UP)    || IsKeyDown(KEY_K)) { double dy=(max_y-min_y)*panFrac; min_y+=dy; max_y+=dy; }
        if (IsKeyDown(KEY_DOWN)  || IsKeyDown(KEY_J)) { double dy=(max_y-min_y)*panFrac; min_y-=dy; max_y-=dy; }

        BeginDrawing();
        ClearBackground((Color){18,18,22,255});

        // Layout rectangles
        float plotLeft = margin;
        float plotTop = margin + 30.0f; // space for title
        float plotWidth = screenW - sidePanelWidth - margin*3.0f;
        float plotHeight = screenH - plotTop - margin;
        if (plotWidth < 50) plotWidth = 50;
        if (plotHeight < 50) plotHeight = 50;
        float legendLeft = plotLeft + plotWidth + margin;
        Rectangle plotRect = { plotLeft, plotTop, plotWidth, plotHeight };
        Rectangle legendRect = { legendLeft, plotTop, sidePanelWidth, plotHeight };

        // Title
        if (opt->title) DrawText(opt->title, (int)plotLeft, (int)(margin*0.5f), 20, RAYWHITE);

        // Box
        if (draw_box_local) DrawRectangleLinesEx(plotRect, 1.0f, (Color){120,120,160,255});

        // Axes
        if (show_axes) {
            if (min_x <= 0 && max_x >= 0) {
                float x0 = map_x(0, min_x, max_x, plotRect.x, plotRect.width);
                DrawLine((int)x0, (int)plotRect.y, (int)x0, (int)(plotRect.y+plotRect.height), (Color){160,160,200,180});
            }
            if (min_y <= 0 && max_y >= 0) {
                float y0 = map_y(0, min_y, max_y, plotRect.y, plotRect.height);
                DrawLine((int)plotRect.x, (int)y0, (int)(plotRect.x+plotRect.width), (int)y0, (Color){160,160,200,180});
            }
        }

        // Regression line
        if (show_line && !is_nan(line_slope) && !is_nan(line_intercept)) {
            float xA = (float)min_x;
            float yA = (float)(line_slope*min_x + line_intercept);
            float xB = (float)max_x;
            float yB = (float)(line_slope*max_x + line_intercept);
            float sxA = map_x(xA, min_x, max_x, plotRect.x, plotRect.width);
            float syA = map_y(yA, min_y, max_y, plotRect.y, plotRect.height);
            float sxB = map_x(xB, min_x, max_x, plotRect.x, plotRect.width);
            float syB = map_y(yB, min_y, max_y, plotRect.y, plotRect.height);
            DrawLineEx((Vector2){sxA, syA}, (Vector2){sxB, syB}, 2.0f, (Color){230,80,80,255});
        }

        // Points (adaptive alpha if many)
        Color ptColor = (Color){120,220,120,255};
        if (n > 2000) ptColor = (Color){120,220,120,80};
        else if (n > 1000) ptColor = (Color){120,220,120,140};
        for (size_t i=0;i<n;i++) {
            float sx = map_x(pts[i].x, min_x, max_x, plotRect.x, plotRect.width);
            float sy = map_y(pts[i].y, min_y, max_y, plotRect.y, plotRect.height);
            if (sx < plotRect.x || sx > plotRect.x+plotRect.width || sy < plotRect.y || sy > plotRect.y+plotRect.height) continue;
            DrawPixelV((Vector2){sx, sy}, ptColor);
        }

        // Legend / side panel
        DrawRectangleLinesEx(legendRect, 1.0f, (Color){90,90,120,255});
        int ly = (int)legendRect.y + 8;
        int lx = (int)legendRect.x + 8;
        char buf[128];
        DrawText("View", lx, ly, 18, RAYWHITE); ly += 24;
        snprintf(buf,sizeof(buf),"X:[%.3g, %.3g]", min_x, max_x); DrawText(buf, lx, ly, 16, RAYWHITE); ly += 20;
        snprintf(buf,sizeof(buf),"Y:[%.3g, %.3g]", min_y, max_y); DrawText(buf, lx, ly, 16, RAYWHITE); ly += 20;
        snprintf(buf,sizeof(buf),"Pts: %zu", n); DrawText(buf, lx, ly, 16, RAYWHITE); ly += 20;
        snprintf(buf,sizeof(buf),"Line: %s", show_line?"on":"off"); DrawText(buf, lx, ly, 16, RAYWHITE); ly += 20;
        snprintf(buf,sizeof(buf),"Axes: %s", show_axes?"on":"off"); DrawText(buf, lx, ly, 16, RAYWHITE); ly += 20;
        snprintf(buf,sizeof(buf),"Box:  %s", draw_box_local?"on":"off"); DrawText(buf, lx, ly, 16, RAYWHITE); ly += 28;
        DrawText("Keys:", lx, ly, 18, (Color){200,200,255,255}); ly += 22;
        DrawText("Arrows/HJKL pan", lx, ly, 14, RAYWHITE); ly += 16;
        DrawText("+/= zoom in", lx, ly, 14, RAYWHITE); ly += 16;
        DrawText("- zoom out", lx, ly, 14, RAYWHITE); ly += 16;
        DrawText("A axes  B box", lx, ly, 14, RAYWHITE); ly += 16;
        DrawText("L line  R reset", lx, ly, 14, RAYWHITE); ly += 16;
        DrawText("Q/Esc quit", lx, ly, 14, RAYWHITE); ly += 16;

        EndDrawing();
    }

    CloseWindow();
    return 0;
}

int plot_line(double m, double c, double minx, double maxx, const plot_options_t *opt) {
    point_t pts[2];
    pts[0].x = minx; pts[0].y = m*minx + c;
    pts[1].x = maxx; pts[1].y = m*maxx + c;
    return plot_points(pts, 2, m, c, opt);
}

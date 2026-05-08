#include <math.h>



#include "tjplot_charts.h"


#define PI 3.1415926535f

// 1. 直方图
void plot_histogram(Canvas* c, float* data, int count, Color color) {
    int margin = 60;
    int plot_w = c->width - 2 * margin;
    int plot_h = c->height - 2 * margin;
    int bar_w = plot_w / count;

    for (int i = 0; i < count; i++) {
        int bar_h = (int)(data[i] * plot_h);
        draw_rect_filled(c, margin + i * bar_w + 5, c->height - margin - bar_h, 
                         bar_w - 10, bar_h, color);
    }
}

// 2. 复杂雷达图 (带网格)
void plot_radar_detailed(Canvas* c, float* data, int count, Color color) {
    int cx = c->width / 2, cy = c->height / 2;
    int max_radius = (c->width < c->height ? c->width : c->height) / 3;
    Color grid_color = {200, 200, 200, 255};

    for (int level = 1; level <= 5; level++) {
        float r = max_radius * (level / 5.0f);
        for (int i = 0; i < count; i++) {
            float a1 = i * (2 * PI / count) - PI / 2;
            float a2 = (i + 1) * (2 * PI / count) - PI / 2;
            draw_line(c, cx + cos(a1)*r, cy + sin(a1)*r, cx + cos(a2)*r, cy + sin(a2)*r, grid_color);
            if (level == 5) { // 绘制轴线
                draw_line(c, cx, cy, cx + cos(a1)*max_radius, cy + sin(a1)*max_radius, grid_color);
            }
        }
    }

    for (int i = 0; i < count; i++) {
        float a1 = i * (2 * PI / count) - PI / 2;
        float a2 = ((i + 1) % count) * (2 * PI / count) - PI / 2;
        int x1 = cx + cos(a1) * max_radius * data[i];
        int y1 = cy + sin(a1) * max_radius * data[i];
        int x2 = cx + cos(a2) * max_radius * data[(i + 1) % count];
        int y2 = cy + sin(a2) * max_radius * data[(i + 1) % count];
        draw_line(c, x1, y1, x2, y2, color);
    }
}

// 3. 平滑折线图 (Catmull-Rom 插值)
static float catmull_rom(float p0, float p1, float p2, float p3, float t) {
    return 0.5f * ((2 * p1) + (-p0 + p2) * t + 
           (2 * p0 - 5 * p1 + 4 * p2 - p3) * t * t + 
           (-p0 + 3 * p1 - 3 * p2 + p3) * t * t * t);
}

void plot_smooth_curve(Canvas* c, float* data, int count, Color color) {
    int margin = 80;
    float x_step = (float)(c->width - 2 * margin) / (count - 1);
    float h_scale = (float)(c->height - 2 * margin);

    for (int i = 0; i < count - 1; i++) {
        float p0 = data[i == 0 ? 0 : i - 1];
        float p1 = data[i];
        float p2 = data[i + 1];
        float p3 = data[i + 2 >= count ? count - 1 : i + 2];

        for (float t = 0; t < 1.0f; t += 0.02f) {
            float v1 = catmull_rom(p0, p1, p2, p3, t);
            float v2 = catmull_rom(p0, p1, p2, p3, t + 0.02f);
            int x1 = margin + (i + t) * x_step;
            int y1 = c->height - margin - v1 * h_scale;
            int x2 = margin + (i + t + 0.02f) * x_step;
            int y2 = c->height - margin - v2 * h_scale;
            draw_line(c, x1, y1, x2, y2, color);
        }
    }
}
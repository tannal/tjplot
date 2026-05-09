#include "tjplot_charts.h"
#include "tjplot_text.h"

#include <math.h>

#define PI 3.1415926535f

void plot_radar(Canvas* c, Font* f, Viewport* v, float* data, const char** labels, int count, RadarConfig config) {
    int cx = v->screen_x + v->screen_w / 2;
    int cy = v->screen_y + v->screen_h / 2;
    int max_r = (v->screen_w < v->screen_h ? v->screen_w : v->screen_h) / 2;
    Color grid_c = {200, 200, 200, 255};

    // 1. 绘制多边形背景网格
    for (int l = 1; l <= config.levels; l++) {
        float r = max_r * ((float)l / config.levels);
        for (int i = 0; i < count; i++) {
            float angle1 = i * (2 * PI / count) - PI / 2;
            float angle2 = (i + 1) * (2 * PI / count) - PI / 2;
            draw_line(c, cx + cos(angle1) * r, cy + sin(angle1) * r,
                         cx + cos(angle2) * r, cy + sin(angle2) * r, grid_c);
        }
    }

    // 2. 绘制轴线与标签
    for (int i = 0; i < count; i++) {
        float angle = i * (2 * PI / count) - PI / 2;
        draw_line(c, cx, cy, cx + cos(angle) * max_r, cy + sin(angle) * max_r, grid_c);
        
        if (f && labels) {
            float lx = cx + cos(angle) * (max_r + 20);
            float ly = cy + sin(angle) * (max_r + 20);
            draw_text(c, f, lx - 20, ly, labels[i], 16, (Color){50, 50, 50, 255});
        }
    }

    // 3. 绘制数据区域 (此处可复用 plot_area_chart 的扫描线思想做填充，简单起见先连线)
    for (int i = 0; i < count; i++) {
        float a1 = i * (2 * PI / count) - PI / 2;
        float a2 = ((i + 1) % count) * (2 * PI / count) - PI / 2;
        float r1 = max_r * (data[i] / v->y_max);
        float r2 = max_r * (data[(i + 1) % count] / v->y_max);
        
        draw_line(c, cx + cos(a1) * r1, cy + sin(a1) * r1, 
                     cx + cos(a2) * r2, cy + sin(a2) * r2, config.line_color);
    }
}
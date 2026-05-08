#include "tjplot_scatter.h"
#include <math.h>

// 内部辅助函数：坐标转换（可考虑移至 tjplot_core.c 公用）
static void get_px_internal(Viewport* v, float x_val, float y_val, int* px, int* py) {
    *px = v->screen_x + (int)((x_val - v->x_min) / (v->x_max - v->x_min) * v->screen_w);
    *py = v->screen_y + v->screen_h - (int)((y_val - v->y_min) / (v->y_max - v->y_min) * v->screen_h);
}

// 辅助函数：绘制填充圆（像素级，支持Alpha混合）
static void draw_circle_filled(Canvas* c, int cx, int cy, float r, Color col) {
    int r_int = (int)ceil(r);
    for (int y = -r_int; y <= r_int; y++) {
        for (int x = -r_int; x <= r_int; x++) {
            if (x*x + y*y <= r*r) {
                put_pixel(c, cx + x, cy + y, col, col.a / 255.0f);
            }
        }
    }
}

// 辅助函数：绘制填充三角形（等边，像素级）
static void draw_triangle_filled(Canvas* c, int cx, int cy, float s, Color col) {
    float h = s * sinf(3.14159f / 3.0f);
    int top_y = cy - (int)(h / 2.0f);
    int bot_y = cy + (int)(h / 2.0f);
    int l_x = cx - (int)(s / 2.0f);
    int r_x = cx + (int)(s / 2.0f);

    for (int y = top_y; y <= bot_y; y++) {
        float ratio = (float)(y - top_y) / h;
        int current_half_w = (int)((s / 2.0f) * ratio);
        int start_x = cx - current_half_w;
        int end_x = cx + current_half_w;
        for (int x = start_x; x <= end_x; x++) {
            put_pixel(c, x, y, col, col.a / 255.0f);
        }
    }
}

void plot_scatter(Canvas* c, Font* f, Viewport* v, float* data_x, float* data_y, int count, ScatterConfig config) {
    for (int i = 0; i < count; i++) {
        int px, py;
        get_px_internal(v, data_x[i], data_y[i], &px, &py);

        // 根据配置调用不同的 Marker 渲染器
        switch (config.marker_type) {
            case MARKER_CIRCLE:
                draw_circle_filled(c, px, py, config.point_size / 2.0f, config.point_color);
                break;
            case MARKER_SQUARE:
                draw_rect_filled(c, px - (int)(config.point_size/2), py - (int)(config.point_size/2),
                                (int)config.point_size, (int)config.point_size, config.point_color);
                break;
            case MARKER_TRIANGLE:
                draw_triangle_filled(c, px, py, config.point_size, config.point_color);
                break;
        }
    }
}

#include <stdio.h>

#include "tjplot.h"
#include "tjplot_text.h"


void draw_axis_with_ticks(Canvas* c, Font* f, Viewport* v, int ticks_count) {
    Color gray = {180, 180, 180, 255};
    char buf[32];
    
    // 绘制 X 轴刻度
    for (int i = 0; i <= ticks_count; i++) {
        float val = v->x_min + i * (v->x_max - v->x_min) / ticks_count;
        int px, py;
        transform_point(v, val, v->y_min, &px, &py);
        
        draw_line(c, px, py, px, py + 5, gray); // 刻度线
        sprintf(buf, "%.1f", val);
        draw_text(c, f, px - 10, py + 15, buf, 14, gray); // 刻度文字
    }
    
    // 绘制 Y 轴刻度以此类推...
}

void draw_axis_full(Canvas* c, Font* f, Viewport* v, 
                    const char* x_label, const char* y_label,
                    int x_ticks, int y_ticks) {
    Color axis_color = {50, 50, 50, 255};
    Color grid_color = {220, 220, 220, 255}; // 浅灰色网格
    char buf[64];

    // 1. 绘制 X 轴和 Y 轴主线
    int origin_px, origin_py;
    // 映射数据 0,0 点或最小值点
    int x_axis_y = v->screen_y + v->screen_h;
    int y_axis_x = v->screen_x;
    
    // X轴线
    draw_line(c, v->screen_x, x_axis_y, v->screen_x + v->screen_w, x_axis_y, axis_color);
    // Y轴线
    draw_line(c, y_axis_x, v->screen_y, y_axis_x, v->screen_y + v->screen_h, axis_color);

    // 2. 绘制 Y 轴刻度和水平网格
    for (int i = 0; i <= y_ticks; i++) {
        float val = v->y_min + (v->y_max - v->y_min) * i / y_ticks;
        int px, py;
        // 辅助映射函数（假设已在 tjplot_core.c 实现）
        // py = v->screen_y + v->screen_h - ((val - v->y_min) / (v->y_max - v->y_min) * v->screen_h)
        py = v->screen_y + v->screen_h - (int)((val - v->y_min) / (v->y_max - v->y_min) * v->screen_h);
        
        // 绘制刻度线
        draw_line(c, y_axis_x - 5, py, y_axis_x, py, axis_color);
        // 绘制水平背景网格（可选）
        draw_line(c, y_axis_x, py, v->screen_x + v->screen_w, py, grid_color);
        
        // 绘制刻度数值
        sprintf(buf, "%.1f", val);
        draw_text(c, f, y_axis_x - 60, py - 10, buf, 16, axis_color);
    }

    // 3. 绘制 X 轴刻度
    for (int i = 0; i <= x_ticks; i++) {
        float val = v->x_min + (v->x_max - v->x_min) * i / x_ticks;
        int px = v->screen_x + (int)((val - v->x_min) / (v->x_max - v->x_min) * v->screen_w);
        
        draw_line(c, px, x_axis_y, px, x_axis_y + 5, axis_color);
        
        sprintf(buf, "%.0f", val);
        draw_text(c, f, px - 10, x_axis_y + 20, buf, 16, axis_color);
    }

    // 4. 绘制轴标题 (Axis Labels)
    if (f) {
        // X 轴标题
        draw_text(c, f, v->screen_x + v->screen_w / 2 - 40, x_axis_y + 50, x_label, 20, axis_color);
        // Y 轴标题
        draw_text(c, f, v->screen_x - 60, v->screen_y - 30, y_label, 20, axis_color);
    }
}
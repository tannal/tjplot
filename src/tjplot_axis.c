
#include <stdio.h>

#include "tjplot.h"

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
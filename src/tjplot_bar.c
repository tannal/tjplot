#include <stdio.h>

#include "tjplot_charts.h"
#include "tjplot_text.h"


void plot_histogram(Canvas* c, Font* f, Viewport* v, float* data, int count, BarConfig config) {
    float total_w = v->screen_w;
    float slot_w = total_w / count; // 每个柱子占用的空间宽度
    float actual_bar_w = slot_w * config.bar_width_ratio;
    float offset = (slot_w - actual_bar_w) / 2.0f;

    for (int i = 0; i < count; i++) {
        // 计算柱子的矩形范围
        int x_start = v->screen_x + i * slot_w + offset;
        int bar_h = (int)((data[i] / v->y_max) * v->screen_h);
        int y_start = v->screen_y + v->screen_h - bar_h;

        // 绘制填充矩形
        draw_rect_filled(c, x_start, y_start, (int)actual_bar_w, bar_h, config.bar_color);

        // 如果开启了数值标注
        if (config.show_value_label && f) {
            char buf[16];
            sprintf(buf, "%.1f", data[i]);
            draw_text(c, f, x_start, y_start - 20, buf, 14, config.bar_color);
        }
    }
}
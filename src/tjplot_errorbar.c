#include "tjplot.h"
#include "tjplot_errorbar.h"

void plot_errorbar_v(Canvas* c, Viewport* v, float* x_data, float* y_data, float* y_err, int count, ErrorBarConfig config) {
    if (!c || !v || !x_data || !y_data || !y_err) return;

    for (int i = 0; i < count; i++) {
        int px, py_mid, py_top, py_bot;
        
        // 1. 映射中心点、最高点和最低点的像素位置
        transform_point(v, x_data[i], y_data[i], &px, &py_mid);
        transform_point(v, x_data[i], y_data[i] + y_err[i], &px, &py_top);
        transform_point(v, x_data[i], y_data[i] - y_err[i], &px, &py_bot);

        // 2. 绘制主干垂直线
        // 使用循环绘制厚度，或调用加强版 draw_line
        for(int t=0; t < (int)config.thickness; t++) {
            draw_line(c, px + t, py_top, px + t, py_bot, config.color);
        }

        // 3. 绘制端点横线 (Caps)
        if (config.cap_size > 0) {
            int half_cap = (int)(config.cap_size / 2);
            // 顶部 Cap
            draw_line(c, px - half_cap, py_top, px + half_cap, py_top, config.color);
            // 底部 Cap
            draw_line(c, px - half_cap, py_bot, px + half_cap, py_bot, config.color);
        }
    }
}
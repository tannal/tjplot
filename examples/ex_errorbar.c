#include "tjplot.h"
#include "tjplot_errorbar.h"
#include "tjplot_axis.h"
#include "tjplot_text.h"


int main() {
    Canvas* cv = canvas_create(800, 600);
    canvas_clear(cv, (Color){255, 255, 255, 255});
    Font* f = font_load("assets/simhei.ttf");

    Viewport v = {
        .x_min = 0, .x_max = 5,
        .y_min = 0, .y_max = 50,
        .screen_x = 80, .screen_y = 60,
        .screen_w = 640, .screen_h = 440
    };

    draw_axis_full(cv, f, &v, "时间 (s)", "测量值", 5, 5);

    float x[] = {1, 2, 3, 4, 5};
    float y[] = {15, 35, 20, 42, 45};
    float err[] = {3, 5, 2, 10, 10}; // 每个点的误差范围

    // 1. 先绘制折线图 (复用之前的 plot_line)
    // plot_line(cv, &v, x, y, 4, (Color){100, 100, 250, 255});

    // 2. 叠加误差棒
    ErrorBarConfig err_cfg = {
        .color = {50, 50, 50, 255}, // 深灰色误差棒
        .cap_size = 10.0f,           // 10像素宽的端点横线
        .thickness = 1.2f
    };
    plot_errorbar_v(cv, &v, x, y, err, 4, err_cfg);

    canvas_save(cv, "output_errorbar.png");
    return 0;
}
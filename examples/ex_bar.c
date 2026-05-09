#include "tjplot.h"
#include "tjplot_charts.h"
#include "tjplot_axis.h"
#include "tjplot_text.h"


int main() {
    Canvas* cv = canvas_create(800, 600);
    canvas_clear(cv, (Color){255, 255, 255, 255});
    Font* f = font_load("assets/simhei.ttf");

    Viewport v = {
        .x_min = 0, .x_max = 5,      // 6个分类
        .y_min = 0, .y_max = 100,
        .screen_x = 100, .screen_y = 80,
        .screen_w = 600, .screen_h = 400
    };

    float data[] = {45, 70, 30, 85, 60, 95};
    
    // 1. 绘制坐标系统
    draw_axis_full(cv, f, &v, "项目类别", "评分 (pts)", 5, 5);

    // 2. 绘制直方图
    BarConfig cfg = {
        .bar_color = {70, 130, 180, 255}, // 钢蓝色
        .bar_width_ratio = 0.7f,
        .show_value_label = 1
    };
    plot_histogram(cv, f, &v, data, 6, cfg);

    canvas_save(cv, "output_bar.png");
    font_free(f); canvas_free(cv);
    return 0;
}
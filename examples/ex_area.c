#include "tjplot.h"
#include "tjplot_charts.h"
#include "tjplot_axis.h"
#include "tjplot_text.h"


int main() {
    Canvas* cv = canvas_create(800, 600);
    canvas_clear(cv, (Color){255, 255, 255, 255});
    Font* f = font_load("assets/simhei.ttf");

    Viewport v = {
        .x_min = 0, .x_max = 10,
        .y_min = 0, .y_max = 120,
        .screen_x = 100, .screen_y = 80,
        .screen_w = 600, .screen_h = 400
    };

    float data[] = {10, 25, 45, 50, 40, 70, 90, 85, 100, 110, 95};
    
    // 1. 绘制背景网格与轴
    draw_axis_full(cv, f, &v, "观测时间 (h)", "传感器数值", 10, 6);

    // 2. 绘制填充图 (阴影+线条)
    Color line_c = {220, 20, 60, 255}; // 猩红色
    Color fill_c = {220, 20, 60, 50};  // 极浅填充
    plot_area_chart(cv, &v, data, 11, line_c, fill_c);

    canvas_save(cv, "output_area.png");
    font_free(f); canvas_free(cv);
    return 0;
}
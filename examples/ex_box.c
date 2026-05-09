#include "tjplot.h"
#include "tjplot_box.h"
#include "tjplot_axis.h"
#include "tjplot_text.h"


int main() {
    Canvas* cv = canvas_create(800, 600);
    canvas_clear(cv, (Color){255, 255, 255, 255});
    Font* f = font_load("assets/simhei.ttf");

    Viewport v = {
        .x_min = 0, .x_max = 2,      // 画两个箱子，分别在 0.5 和 1.5 位置
        .y_min = 0, .y_max = 100,
        .screen_x = 100, .screen_y = 50,
        .screen_w = 600, .screen_h = 500
    };

    draw_axis_full(cv, f, &v, "实验组", "响应时间 (ms)", 2, 5);

    // 模拟数据：均值为 50，带有一些离群值
    float groupA[] = {45, 48, 52, 55, 42, 58, 50, 49, 10, 95}; // 10, 95 是离群值
    float groupB[] = {45, 48, 52, 55, 42, 58, 50, 49, 10, 95}; // 10, 95 是离群值
    BoxPlotConfig cfg = {
        .box_color = {70, 130, 180, 255}, 
        .median_color = {255, 255, 255, 255}, // 中位线设为白色
        .box_width = 80.0f,
        .show_outliers = 1
    };

    plot_boxplot(cv, &v, groupA, 10, 0.5f, cfg);
    plot_boxplot(cv, &v, groupB, 10, 1.5f, cfg);

    canvas_save(cv, "output_box.png");
    font_free(f); canvas_free(cv);
    return 0;
}
#include "tjplot.h"
#include "tjplot_charts.h"

int main() {
    Canvas* cv = canvas_create(800, 600);
    canvas_clear(cv, (Color){255, 255, 255, 255});

    // 定义视口：留出 80 像素的边距给 Label
    Viewport v = {
        .x_min = 0, .x_max = 9,
        .y_min = 0, .y_max = 100,
        .screen_x = 80, .screen_y = 50,
        .screen_w = 640, .screen_h = 450
    };

    float data[] = {10, 30, 25, 60, 45, 80, 70, 95, 40, 50};
    
    Color line_blue = {0, 120, 215, 255};
    Color fill_blue = {0, 120, 215, 80}; // Alpha 为 80，实现半透明

    // 绘制面积图
    plot_area_chart(cv, &v, data, 10, line_blue, fill_blue);

    canvas_save(cv, "area_chart.png");
    canvas_free(cv);
    return 0;
}
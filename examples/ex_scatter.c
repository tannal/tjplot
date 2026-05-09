#include "tjplot.h"
#include "tjplot_scatter.h"
#include "tjplot_axis.h"
#include "tjplot_text.h"


int main() {
    Canvas* cv = canvas_create(800, 600);
    canvas_clear(cv, (Color){255, 255, 255, 255});
    Font* f = font_load("assets/simhei.ttf");

    Viewport v = {
        .x_min = 0, .x_max = 10,
        .y_min = 0, .y_max = 100,
        .screen_x = 100, .screen_y = 80,
        .screen_w = 600, .screen_h = 400
    };

    // 绘制坐标系统（自动完成数据空间映射）
    draw_axis_full(cv, f, &v, "特征 X", "特征 Y", 10, 5);

    // 模拟数据1 (圆点，蓝色)
    float x1[] = {0, 1.5, 3.0, 4.5, 6.0, 7.5};
    float y1[] = {0, 10, 40, 25, 80, 50};
    ScatterConfig cfg1 = {{0, 0, 255, 200}, 10.0f, MARKER_CIRCLE};
    plot_scatter(cv, f, &v, x1, y1, 5, cfg1);

    // 模拟数据2 (三角形，绿色)
    float x2[] = {2.0, 4.0, 6.0, 8.0, 9.5};
    float y2[] = {70, 95, 45, 20, 5};
    ScatterConfig cfg2 = {{0, 200, 0, 200}, 12.0f, MARKER_TRIANGLE};
    plot_scatter(cv, f, &v, x2, y2, 5, cfg2);

    if (f) draw_text(cv, f, 300, 30, "散点图演示 (Markers)", 24, (Color){0,0,0,255});

    canvas_save(cv, "output_scatter.png");
    font_free(f); canvas_free(cv);
    return 0;
}
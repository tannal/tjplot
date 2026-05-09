#include "tjplot.h"

#include "tjplot_axis.h"
#include "tjplot_charts.h"
#include "tjplot_text.h"


int main() {
    Canvas* cv = canvas_create(1000, 800);
    canvas_clear(cv, (Color){255, 255, 255, 255});
    Font* f = font_load("assets/simhei.ttf");

    Viewport v = {
        .x_min = 0, .x_max = 10,
        .y_min = 0, .y_max = 100,
        .screen_x = 100, .screen_y = 100,
        .screen_w = 800,  .screen_h = 500
    };

    // 1. 先画坐标轴和网格
    draw_axis_full(cv, f, &v, "时间 (s)", "吞吐量 (MB/s)", 10, 5);

    // 2. 准备数据
    float data[] = {5, 25, 45, 30, 60, 85, 70, 90, 40, 55, 65};
    Color line_c = {0, 100, 200, 255};
    Color fill_c = {0, 100, 200, 50}; // 浅蓝色半透明填充

    // 3. 绘制填充折线图
    plot_area_chart(cv, &v, data, 11, line_c, fill_c);

    // 4. 添加图表标题
    draw_text(cv, f, 350, 40, "系统性能监控统计", 30, (Color){0, 0, 0, 255});

    canvas_save(cv, "full_area_plot.png");
    font_free(f);
    canvas_free(cv);
    return 0;
}
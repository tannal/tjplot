#include "tjplot.h"
#include "tjplot_axis.h"
#include "tjplot_text.h"
#include "tjplot_colormap.h"
#include "tjplot_contour.h"
#include "tjplot_heatmap.h"
#include <math.h>
#include <stdio.h>
#include <stdlib.h>

int main() {
    // 1. 初始化画布 (1080p 比例)
    Canvas *cv = canvas_create(1200, 900);
    canvas_clear(cv, (Color){255, 255, 255, 255});
    Font *f = font_load("assets/simhei.ttf");

    // 2. 配置数据视口
    // 留出边距给左侧 Y 轴标签和右侧 Colorbar
    Viewport v = {.x_min = -2.0f,
                  .x_max = 2.0f,
                  .y_min = -2.0f,
                  .y_max = 2.0f,
                  .screen_x = 100,
                  .screen_y = 120,
                  .screen_w = 800,
                  .screen_h = 650};

    // 3. 生成模拟地形数据 (Peaks Function)
    int rows = 50, cols = 50;
    float *data = malloc(rows * cols * sizeof(float));
    for (int r = 0; r < rows; r++) {
        // 将此处修改为 cc，或者将内部所有的 cc 改为 c
        for (int cc = 0; cc < cols; cc++) {
            float x = v.x_min + (v.x_max - v.x_min) * (float)cc / (cols - 1);
            float y = v.y_min + (v.y_max - v.y_min) * (float)r / (rows - 1);

            // 确保这里的索引也是 cc
            data[r * cols + cc] = 3 * powf(1 - x, 2) * expf(-(x * x) - (y + 1) * (y + 1)) -
                                  10 * (x / 5 - powf(x, 3) - powf(y, 5)) * expf(-x * x - y * y) -
                                  1 / 3.0f * expf(-(x + 1) * (x + 1) - y * y);
        }
    }

    // 4. 渲染流程 (由底层到顶层)

    // A. 绘制坐标轴
    draw_axis_full(cv, f, &v, "经度 (Longitude)", "纬度 (Latitude)", 8, 8);

    // B. 绘制热力填充图
    plot_heatmap(cv, &v, data, rows, cols, &CMAP_VIRIDIS);

    // C. 叠加等高线
    // 设定 8 个等高线级别
    float levels[] = {-4.0f, -2.0f, -0.5f, 0.0f, 0.5f, 2.0f, 4.0f, 6.0f};
    ContourConfig c_cfg = {.line_color = {50, 50, 50, 200},
                           .thickness = 1.0f,
                           .show_labels = 1,    // 开启标注
                           .label_spacing = 15, // 密度控制
                           .text_color = {30, 30, 30, 255}};
    plot_contour(cv, &v, f, data, rows, cols, levels, 8, c_cfg);

    // D. 绘制颜色条
    // 这里需要知道数据的真实极值，通常在生成数据时统计
    draw_colorbar(cv, f, &v, -6.5f, 8.0f, &CMAP_VIRIDIS, "海拔 (m)");

    // E. 标题
    if (f) {
        draw_text(cv, f, 450, 40, "地形高度势能分析图", 32, (Color){0, 0, 0, 255});
        draw_text(cv, f, 450, 80, "tjPlot 科学绘图引擎 - Contour & Heatmap 示例", 18,
                  (Color){100, 100, 100, 255});
    }

    // 5. 保存结果
    printf("Exporting professional plot to peaks_contour.png...\n");
    canvas_save(cv, "peaks_contour.png");

    // 6. 清理
    free(data);
    if (f)
        font_free(f);
    canvas_free(cv);

    return 0;
}
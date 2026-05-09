#include "tjplot.h"
#include "tjplot_heatmap.h"
#include "tjplot_colormap.h"
#include "tjplot_axis.h"
#include "tjplot_text.h"

#include <stdlib.h>
#include <stdio.h>
#include <math.h>

int main() {
    printf("Rendering professional Heatmap with tjPlot...\n");
    
    Canvas* cv = canvas_create(1000, 800);
    canvas_clear(cv, (Color){255, 255, 255, 255});
    Font* f = font_load("assets/simhei.ttf"); // 必须使用中文字体

    // 1. 定义数据映射视口 (留出足够的边距)
    Viewport v = {
        .x_min = -1.0f, .x_max = 1.0f, // X方向范围
        .y_min = -1.0f, .y_max = 1.0f, // Y方向范围
        .screen_x = 120, .screen_y = 120, // 屏幕起始点
        .screen_w = 600, .screen_h = 600   // 数据视口大小
    };

    // 2. 绘制专业的笛卡尔坐标系统和标签
    // 这里我们直接调用之前实现的 tjplot_axis.c 中的函数
    draw_axis_full(cv, f, &v, "特征维度 X", "特征维度 Y", 10, 10);

    // 3. 准备复刻的模拟数据：20x20 中心热源
    int rows = 20, cols = 20;
    float* data = malloc(rows * cols * sizeof(float));
    for (int r = 0; r < rows; r++) {
        for (int c = 0; c < cols; c++) {
            // 计算归一化的 [r, c] 数据空间坐标
            float map_y = v.y_max - (v.y_max - v.y_min) * (float)r / rows;
            float map_x = v.x_min + (v.x_max - v.x_min) * (float)c / cols;
            
            // 创建一个中心在 [0, 0] 的热源效果
            data[r * cols + c] = 50.0f / (sqrtf(map_x*map_x + map_y*map_y) + 0.1f);
        }
    }

    // 4. 绘制核心热力网格
    plot_heatmap(cv, &v, data, rows, cols, &CMAP_JET);

    // 5. 绘制专业的颜色条 (Colorbar)
    // 需要传入数据的真实极值用于标注刻度
    draw_colorbar(cv, f, &v, 0.0f, 150.0f, &CMAP_JET, "强度 (Intensity)");

    // 6. 绘制图表大标题
    if (f) {
        draw_text(cv, f, 380, 50, "多维特征分布热力图", 36, (Color){20, 20, 20, 255});
    }

    printf("Saving to output_heatmap.png...\n");
    canvas_save(cv, "output_heatmap.png");
    
    free(data);
    if(f) font_free(f);
    canvas_free(cv);
    return 0;
}
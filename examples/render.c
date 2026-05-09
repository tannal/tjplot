#include "tjplot.h"
#include "tjplot_charts.h"
#include "tjplot_axis.h"
#include "tjplot_text.h"

#include <stdio.h>

int main() {
    printf("Initializing tjPlot Industrial Framework...\n");
    
    // 1. 创建画布并加载字体
    Canvas* cv = canvas_create(1000, 1000);
    canvas_clear(cv, (Color){250, 250, 250, 255});
    
    // 注意：请确保 assets 目录下有中文字体，或者指向系统字体路径
    Font* f = font_load("assets/simhei.ttf"); 
    if (!f) {
        printf("Warning: Font not found, text rendering will be skipped.\n");
    }

    // 2. 准备模拟数据
    float data[] = {15.0f, 40.0f, 32.0f, 85.0f, 50.0f, 92.0f, 66.0f};
    const char* labels[] = {"速度", "力量", "智力", "耐力", "技巧", "防御", "敏捷"};
    int n = sizeof(data) / sizeof(data[0]);

    // 3. 定义一个通用的 Viewport (留出边距)
    Viewport v = {
        .x_min = 0, .x_max = 6,      // 7个数据点，索引 0-6
        .y_min = 0, .y_max = 100,    // 数据量程 0-100
        .screen_x = 100, .screen_y = 100,
        .screen_w = 800, .screen_h = 700
    };

    // --- 绘制开始 ---

    // A. 绘制坐标轴与背景网格
    draw_axis_full(cv, f, &v, "维度索引", "数值表现", 6, 5);

    // B. 绘制直方图 (Bar Chart)
    BarConfig bar_cfg = {
        .bar_color = {50, 150, 250, 150}, // 半透明蓝
        .bar_width_ratio = 0.6f,
        .show_value_label = 1
    };
    plot_histogram(cv, f, &v, data, n, bar_cfg);

    // C. 绘制带阴影填充的折线图 (Area/Smooth Curve)
    // 这里我们直接调用之前实现的 plot_area_chart
    Color line_red = {255, 50, 50, 255};
    Color fill_red = {255, 50, 50, 40}; // 极浅的红色填充
    plot_area_chart(cv, &v, data, n, line_red, fill_red);

    // D. 绘制雷达图 (Radar Chart) - 叠加在中间
    RadarConfig radar_cfg = {
        .line_color = {60, 60, 60, 255},
        .fill_color = {60, 60, 60, 30},
        .levels = 5,
        .label_margin = 20.0f
    };
    plot_radar(cv, f, &v, data, labels, n, radar_cfg);

    // E. 绘制大标题
    if (f) {
        draw_text(cv, f, 350, 40, "综合性能评估多维图表", 36, (Color){30, 30, 30, 255});
    }

    // --- 结束并保存 ---

    printf("Saving to complex_render.png...\n");
    canvas_save(cv, "complex_render.png");
    
    if (f) font_free(f);
    canvas_free(cv);
    
    printf("Successfully rendered. Done.\n");
    return 0;
}
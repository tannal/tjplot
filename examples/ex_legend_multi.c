#include "tjplot.h"
#include "tjplot_axis.h"
#include "tjplot_legend.h"
#include "tjplot_text.h"

#include <stdio.h>
#include <string.h>

int main() {
    // 1. 初始化
    Canvas* cv = canvas_create(1000, 700);
    canvas_clear(cv, (Color){245, 245, 245, 255}); // 淡灰色背景更有质感
    Font* f = font_load("assets/simhei.ttf");

    Viewport v = {
        .x_min = 1, .x_max = 7,     // 周一到周日
        .y_min = 0, .y_max = 40,    // 气温范围
        .screen_x = 100, .screen_y = 100,
        .screen_w = 700, .screen_h = 500
    };

    // 2. 绘制基础坐标轴
    draw_axis_full(cv, f, &v, "日期 (周)", "摄氏度 (°C)", 7, 8);

    // 3. 准备两组模拟数据
    float days[] = {1, 2, 3, 4, 5, 6, 7};
    float city_a[] = {22, 25, 28, 24, 30, 33, 31}; // 北京
    float city_b[] = {18, 20, 22, 21, 25, 24, 23}; // 昆明

    Color col_a = {230, 50, 50, 255};  // 暖红色
    Color col_b = {50, 120, 230, 255}; // 宝蓝色

    // 4. 绘制数据序列
    // 绘制北京线
    plot_line(cv, &v, days, city_a, 7, col_a);
    // 绘制昆明线
    plot_line(cv, &v, days, city_b, 7, col_b);

    // 5. 配置并绘制图例 (Legend)
    // 工业级做法：图例通常放在图表右上角的空白处
    LegendConfig leg = {
        .x = 650, 
        .y = 120, 
        .font_size = 16,
        .count = 0
    };

    // 填充图例条目
    strcpy(leg.items[leg.count].label, "北京 (Beijing)");
    leg.items[leg.count].color = col_a;
    leg.items[leg.count].type = LEGEND_LINE;
    leg.count++;

    strcpy(leg.items[leg.count].label, "昆明 (Kunming)");
    leg.items[leg.count].color = col_b;
    leg.items[leg.count].type = LEGEND_LINE;
    leg.count++;

    // 渲染图例
    draw_legend(cv, f, &leg);

    // 6. 添加大标题
    if (f) {
        draw_text(cv, f, 350, 40, "跨城市周气温对比分析", 32, (Color){30, 30, 30, 255});
    }

    // 7. 输出
    printf("Exporting plot with legend to output_legend.png...\n");
    canvas_save(cv, "output_legend.png");

    // 8. 释放资源
    if (f) font_free(f);
    canvas_free(cv);

    return 0;
}
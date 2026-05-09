#include "tjplot.h"
#include "tjplot_hist.h"
#include "tjplot_axis.h"
#include "tjplot_text.h"

#include <stdlib.h>

int main() {
    Canvas* cv = canvas_create(1000, 600);
    canvas_clear(cv, (Color){255, 255, 255, 255});
    Font* f = font_load("assets/simhei.ttf");

    // 模拟 1000 个正态分布数据（中央极限定理模拟）
    int n = 1000;
    float* samples = malloc(n * sizeof(float));
    for(int i=0; i<n; i++) {
        float val = 0;
        for(int j=0; j<12; j++) val += (float)rand()/RAND_MAX;
        samples[i] = val; // 大致分布在 0-12 之间，均值为 6
    }

    Viewport v = {
        .x_min = 0, .x_max = 12,
        .y_min = 0, .y_max = 200, // 这里的 y_max 根据预期频数设置
        .screen_x = 80, .screen_y = 60,
        .screen_w = 840, .screen_h = 450
    };

    // 绘制坐标系
    draw_axis_full(cv, f, &v, "样本数值", "频数 (Count)", 12, 5);

    // 绘制直方图
    HistConfig cfg = {
        .bar_color = {100, 150, 240, 200}, // 柔和蓝
        .edge_color = {255, 255, 255, 255}, // 白色细边框
        .bins = 30  // 分 30 个组
    };
    plot_hist(cv, f, &v, samples, n, cfg);

    canvas_save(cv, "output_hist.png");
    
    free(samples);
    font_free(f);
    canvas_free(cv);
    return 0;
}
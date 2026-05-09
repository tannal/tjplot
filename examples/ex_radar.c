#include "tjplot.h"
#include "tjplot_charts.h"
#include "tjplot_text.h"

int main() {
    Canvas* cv = canvas_create(800, 800);
    canvas_clear(cv, (Color){255, 255, 255, 255});
    Font* f = font_load("assets/simhei.ttf");

    // 雷达图通常使用正方形 Viewport 效果最好
    Viewport v = {
        .x_min = 0, .x_max = 1,      
        .y_min = 0, .y_max = 100,    // 百分比制
        .screen_x = 150, .screen_y = 150,
        .screen_w = 500, .screen_h = 500
    };

    float data[] = {80, 90, 70, 60, 85};
    const char* labels[] = {"代码质量", "开发速度", "团队协作", "文档规范", "创新能力"};

    // 1. 绘制雷达图核心逻辑 (自带背景环)
    RadarConfig cfg = {
        .line_color = {46, 139, 87, 255}, // 海绿色
        .fill_color = {46, 139, 87, 60},
        .levels = 5,
        .label_margin = 30.0f
    };
    plot_radar(cv, f, &v, data, labels, 5, cfg);

    // 2. 独立标题绘制
    if (f) draw_text(cv, f, 280, 50, "个人能力画像 (Radar)", 28, (Color){0, 0, 0, 255});

    canvas_save(cv, "output_radar.png");
    font_free(f); canvas_free(cv);
    return 0;
}
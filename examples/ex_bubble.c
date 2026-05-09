#include "tjplot.h"
#include "tjplot_bubble.h"
#include "tjplot_axis.h"
#include "tjplot_text.h"


int main() {
    Canvas* cv = canvas_create(1000, 700);
    canvas_clear(cv, (Color){255, 255, 255, 255});
    Font* f = font_load("assets/simhei.ttf");

    // 定义视口，留出充足边距给大模型气泡
    Viewport v = {
        .x_min = 0, .x_max = 100,
        .y_min = 0, .y_max = 1000,
        .screen_x = 100, .screen_y = 100,
        .screen_w = 800, .screen_h = 500
    };

    // 绘制标准笛卡尔坐标系
    draw_axis_full(cv, f, &v, "特征 X (研发投入)", "特征 Y (销售额)", 10, 5);

    // 模拟数据：(X, Y, Z-MarketShare)
    int n = 6;
    float x_data[] = {15, 30, 45, 60, 80, 95};
    float y_data[] = {100, 400, 250, 800, 600, 920};
    float z_data[] = {10, 50, 30, 100, 80, 20}; // Z 值映射为气泡面积

    // 配置：柔和的半透明蓝色填充 + 深蓝色边框
    BubbleConfig cfg = {
        .bubble_color = {70, 130, 180, 150}, // Alpha 为 150，支持重叠
        .edge_color = {30, 70, 120, 255},    // 实心深蓝色边框
        .max_radius = 40.0f                  // 最大气泡的半径为 40 像素
    };

    // 绘制气泡图
    plot_bubble(cv, f, &v, x_data, y_data, z_data, n, cfg);

    // 添加大标题
    if (f) draw_text(cv, f, 380, 40, "多维气泡图数据分析", 32, (Color){0,0,0,255});

    canvas_save(cv, "output_bubble.png");
    font_free(f); canvas_free(cv);
    return 0;
}
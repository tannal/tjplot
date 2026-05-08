#include "tjplot.h"
#include "tjplot_bubble.h"

#include <math.h>
#include <float.h>

void plot_bubble(Canvas* c, Font* f, Viewport* v, 
                 float* data_x, float* data_y, float* data_z, 
                 int count, BubbleConfig config) {
    if (count <= 0 || !data_x || !data_y || !data_z) return;

    // 1. 预处理：找到 Z 轴数据的最大值，用于归一化面积
    float z_max = -FLT_MAX;
    for (int i = 0; i < count; i++) {
        if (data_z[i] > z_max) z_max = data_z[i];
    }
    
    // 如果数据全为0或负数，稍微处理一下
    if (z_max <= 0) z_max = 1.0f;

    // 2. 遍历数据点
    for (int i = 0; i < count; i++) {
        // A. 坐标映射 (Data -> Screen)
        int px, py;
        transform_point(v, data_x[i], data_y[i], &px, &py);

        // B. 科学的面积映射算法 (Data -> Radius)
        // 核心公式：Radius = max_radius * sqrt(data_z / z_max)
        // 这样可以确保：数值加倍，气泡面积加倍，而非半径加倍。
        float radius = config.max_radius * sqrtf(data_z[i] / z_max);

        // 如果数据太小导致半径为0，跳过绘制
        if (radius < 0.5f) continue;

        // C. 渲染
        // 工业级技巧：先画透明填充，再画实心边框。
        // 这可以让重叠的气泡清晰可见，同时边缘锐利。
        
        // 我们复用之前为离群点修复的抗锯齿 draw_circle_outline 函数
        // 这里我们需要一个 draw_circle_filled 函数 (假设已在 tjplot_core.c 实现)
        draw_circle_filled(c, px, py, radius, config.bubble_color);
        
        // 绘制边框
        if (config.edge_color.a > 0) {
            // 边框粗细通常设为固定的 1.0~1.5 像素
            draw_circle_outline(c, px, py, radius, 1.2f, config.edge_color);
        }
    }
}
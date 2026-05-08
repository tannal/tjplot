#ifndef TJPLOT_BUBBLE_H
#define TJPLOT_BUBBLE_H

#include "tjplot.h"

// 气泡图配置
typedef struct {
    Color bubble_color;   // 基础颜色（支持 Alpha 混合）
    Color edge_color;     // 气泡边框颜色
    float max_radius;     // Viewport 中最大数据对应的像素半径（例如 30.0f）
    int use_color_map;    // 是否开启颜色映射（根据 Z 值改变颜色）
} BubbleConfig;

/**
 * 绘制气泡图
 * @param data_x X轴数据数组
 * @param data_y Y轴数据数组
 * @param data_z 气泡大小数据数组（映射为面积）
 */
void plot_bubble(Canvas* c, Font* f, Viewport* v, 
                 float* data_x, float* data_y, float* data_z, 
                 int count, BubbleConfig config);

#endif
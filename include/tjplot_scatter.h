#ifndef TJPLOT_SCATTER_H
#define TJPLOT_SCATTER_H

#include "tjplot.h"

// 散点图 Marker 样式枚举
typedef enum {
    MARKER_CIRCLE,    // 圆点 (Matplotlib 'o')
    MARKER_SQUARE,    // 方块 (Matplotlib 's')
    MARKER_TRIANGLE,  // 三角形 (Matplotlib '^')
} MarkerType;

// 散点图配置
typedef struct {
    Color point_color;  // 点颜色
    float point_size;   // 点大小（直径/边长像素）
    MarkerType marker_type; // 点样式
} ScatterConfig;

/**
 * 绘制散点图
 * @param data_x X轴数据数组
 * @param data_y Y轴数据数组
 */
void plot_scatter(Canvas* c, Font* f, Viewport* v, float* data_x, float* data_y, int count, ScatterConfig config);

#endif
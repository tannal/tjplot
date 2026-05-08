#ifndef TJPLOT_CONTOUR_H
#define TJPLOT_CONTOUR_H

#include "tjplot.h"

// 等高线图配置
typedef struct {
    Color line_color;     // 线条颜色
    float thickness;      // 线条粗细
    int show_labels;      // 是否显示线条上的数值标签
} ContourConfig;

/**
 * 绘制等高线图
 * @param grid_matrix 2D 数据网格（扁平化的一维数组）
 * @param rows 网格行数
 * @param cols 网格列数
 * @param levels 预设的等高线数值数组
 * @param level_count 等高线的数量
 */
void plot_contour(Canvas* c, Viewport* v, float* grid_matrix, int rows, int cols, 
                  float* levels, int level_count, ContourConfig config);

#endif
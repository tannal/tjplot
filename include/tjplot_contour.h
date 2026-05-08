#ifndef TJPLOT_CONTOUR_H
#define TJPLOT_CONTOUR_H

#include "tjplot.h"

// 等高线图配置
typedef struct {
    Color line_color;     // 线条颜色
    float thickness;      // 线条粗细
    int show_labels;      // 是否显示线条上的数值标签
    int label_spacing;    // 标注密度（每隔多少个网格画一个）
    Color text_color;     // 文字颜色
} ContourConfig;

void plot_contour(Canvas* c, Viewport* v, Font* f, float* grid, int rows, int cols, 
                  float* levels, int level_count, ContourConfig config);

#endif
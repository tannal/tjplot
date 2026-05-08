#ifndef TJPLOT_BOX_H
#define TJPLOT_BOX_H

#include "tjplot.h"

// 箱线图配置
typedef struct {
    Color box_color;     // 箱体颜色
    Color median_color;  // 中位数线颜色
    float box_width;     // 箱体宽度（像素或比例）
    int show_outliers;   // 是否绘制离群值
} BoxPlotConfig;

/**
 * 绘制箱线图
 * @param data 原始观测数据数组（内部会进行排序和统计计算）
 * @param count 数据点数量
 * @param x_pos 在 Viewport 中的 X轴位置索引
 */
void plot_boxplot(Canvas* c, Viewport* v, float* data, int count, float x_pos, BoxPlotConfig config);

#endif
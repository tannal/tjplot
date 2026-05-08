#ifndef TJPLOT_CHARTS_H
#define TJPLOT_CHARTS_H

#include "tjplot.h"

// 柱状图
void plot_histogram(Canvas* c, float* data, int count, Color color);

// 复杂雷达图
void plot_radar_detailed(Canvas* c, float* data, int count, Color color);

// 平滑曲线图
void plot_smooth_curve(Canvas* c, float* data, int count, Color color);

// 散点图 (Matplotlib 风格预留)
void plot_scatter(Canvas* c, float* x, float* y, int count, Color color);

/**
 * @param data_y Y轴数据数组
 * @param count 数据点数量
 * @param line_color 折线颜色
 * @param fill_color 阴影填充颜色（通常带透明度）
 */
void plot_area_chart(Canvas* c, Viewport* v, float* data_y, int count, 
                    Color line_color, Color fill_color);



#endif
#ifndef TJPLOT_ERRORBAR_H
#define TJPLOT_ERRORBAR_H

#include "tjplot.h"


// 误差棒配置
typedef struct {
    Color color;        // 误差棒颜色
    float cap_size;     // 末端横线的宽度（像素）
    float thickness;    // 线条粗细
} ErrorBarConfig;

/**
 * 绘制垂直误差棒
 * @param x_data, y_data 原始数据点
 * @param y_err 误差值数组（对应每个 Y 点的 +/- 范围）
 */
void plot_errorbar_v(Canvas* c, Viewport* v, float* x_data, float* y_data, float* y_err, int count, ErrorBarConfig config);
#endif
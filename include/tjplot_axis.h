#ifndef TJPLOT_AXIS_H
#define TJPLOT_AXIS_H

#include "tjplot.h"


// 在 include/tjplot.h 中添加
/**
 * 绘制坐标轴、刻度和标签
 * @param v 视口信息，决定了坐标轴的位置和比例
 * @param x_label x轴描述文字
 * @param y_label y轴描述文字
 * @param x_ticks x轴刻度数量
 * @param y_ticks y轴刻度数量
 */
void draw_axis_full(Canvas* c, Font* f, Viewport* v, 
                    const char* x_label, const char* y_label,
                    int x_ticks, int y_ticks);


#endif
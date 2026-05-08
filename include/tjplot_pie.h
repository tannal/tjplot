#ifndef TJPLOT_pie_H
#define TJPLOT_pie_H

#include "tjplot.h"


// 饼状图配置
typedef struct {
    Color* colors;      // 颜色数组
    int colors_count;   // 颜色数量（循环使用）
    float start_angle;  // 起始角度（弧度，默认-PI/2即12点钟方向）
    float label_offset; // 标签距离圆心的比例 (1.2 表示在圆外)
} PieConfig;

/**
 * @param data 原始数据，内部会自动归一化为百分比
 */
void plot_pie(Canvas* c, Font* f, Viewport* v, float* data, const char** labels, int count, PieConfig config);

#endif
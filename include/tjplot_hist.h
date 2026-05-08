#ifndef TJPLOT_HIST_H
#define TJPLOT_HIST_H

#include "tjplot.h"

// 直方图配置
typedef struct {
    Color bar_color;
    Color edge_color;    // 柱子边框颜色，方便区分密集的柱子
    int bins;            // 分箱数量（等宽分箱）
    int is_normalized;   // 是否归一化（显示频率而非频数）
} HistConfig;

/**
 * 自动分箱并绘制直方图
 * @param data 原始观测数据（未处理的原始序列）
 */
void plot_hist(Canvas* c, Font* f, Viewport* v, float* data, int count, HistConfig config);

#endif
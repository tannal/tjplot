#ifndef TJPLOT_LEGEND_H
#define TJPLOT_LEGEND_H

#include "tjplot.h"

typedef enum {
    LEGEND_LINE,    // 线条
    LEGEND_RECT,    // 矩形（用于柱状图、饼图）
    LEGEND_CIRCLE   // 圆形（用于散点图）
} LegendType;

typedef struct {
    char label[32];
    Color color;
    LegendType type;
} LegendItem;

typedef struct {
    LegendItem items[10]; // 最多支持 10 个序列
    int count;
    int x, y;             // 图例框左上角位置
    int font_size;
} LegendConfig;

/**
 * 绘制图例框
 */
void draw_legend(Canvas* c, Font* f, LegendConfig* config);

#endif
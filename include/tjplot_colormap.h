#ifndef TJPLOT_COLORMAP_H
#define TJPLOT_COLORMAP_H

#include "tjplot.h"

// 颜色控制点
typedef struct {
    float pos;   // 0.0 - 1.0
    Color color;
} ColorStop;

// 渐变方案 (ColorMap)
typedef struct {
    ColorStop* stops;
    int count;
} ColorMap;

// 预设方案：Jet (蓝-青-黄-红)
extern ColorMap CMAP_JET;
// 预设方案：Viridis (深紫-绿-黄) - 工业标准，色盲友好
extern ColorMap CMAP_VIRIDIS;

/**
 * 根据数值获取颜色
 * @param val 归一化后的数值 [0, 1]
 */
Color colormap_get(ColorMap* cmap, float val);

#endif
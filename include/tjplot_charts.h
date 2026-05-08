#ifndef TJPLOT_CHARTS_H
#define TJPLOT_CHARTS_H

#include "tjplot.h"

// 直方图配置
typedef struct {
    Color bar_color;
    float bar_width_ratio; // 0.0 ~ 1.0，控制柱子间距
    int show_value_label;  // 是否在柱子上显示数值
} BarConfig;

// 雷达图配置
typedef struct {
    Color line_color;
    Color fill_color;
    int levels;           // 背景网格圈数
    float label_margin;   // 标签距离中心的偏移
} RadarConfig;

// 接口声明
void plot_histogram(Canvas* c, Font* f, Viewport* v, float* data, int count, BarConfig config);

void plot_radar(Canvas* c, Font* f, Viewport* v, float* data, const char** labels, int count, RadarConfig config);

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
#include "tjplot_heatmap.h"
#include "tjplot_colormap.h"
#include "tjplot_text.h"

#include <float.h>
#include <math.h>
#include <stdio.h>

/**
 * @param matrix 二维数组指针
 * @param rows 矩阵行数
 * @param cols 矩阵列数
 */
void plot_heatmap(Canvas* c, Viewport* v, float* matrix, int rows, int cols, ColorMap* cmap) {
    // 1. 归一化：找到矩阵中的极值
    float m_min = FLT_MAX, m_max = -FLT_MAX;
    for (int i = 0; i < rows * cols; i++) {
        if (matrix[i] < m_min) m_min = matrix[i];
        if (matrix[i] > m_max) m_max = matrix[i];
    }
    float range = m_max - m_min;
    if (range == 0) range = 1.0f;

    // 2. 计算格子像素大小
    float cell_w = (float)v->screen_w / cols;
    float cell_h = (float)v->screen_h / rows;

    // 3. 渲染循环
    for (int r = 0; r < rows; r++) {
        for (int cc = 0; cc < cols; cc++) {
            float val = matrix[r * cols + cc];
            float norm_val = (val - m_min) / range;
            
            Color color = colormap_get(cmap, norm_val);

            // 映射到屏幕位置 (Y轴翻转处理，热力图通常从左上角 0,0 开始)
            int px = v->screen_x + (int)(cc * cell_w);
            int py = v->screen_y + (int)(r * cell_h);
            
            // 绘制填充矩形（这里稍微增加 1 像素重叠以消除网格缝隙）
            draw_rect_filled(c, px, py, (int)ceilf(cell_w), (int)ceilf(cell_h), color);
        }
    }
}

void draw_colorbar(Canvas* c, Font* f, Viewport* v, float m_min, float m_max, ColorMap* cmap, const char* unit_label) {
    // 1. Colorbar 布局规划
    int cb_margin = 40; // 距离主图表的距离
    int cb_w = 20;     // 颜色条宽度
    int cb_x = v->screen_x + v->screen_w + cb_margin;
    int cb_y = v->screen_y;
    int cb_h = v->screen_h;
    
    // 边界检查：如果 Colorbar 超出画布，则不绘制
    if (cb_x + cb_w + 60 >= c->width) return;

    // 2. 绘制连续的颜色渐变（逐像素绘制）
    for (int h = 0; h < cb_h; h++) {
        // 计算当前像素位置对应的数据归一化值 (注意这里是垂直反向的，顶部是 max，底部是 min)
        float t = 1.0f - (float)h / cb_h;
        Color color = colormap_get(cmap, t);
        
        // 绘制一横行像素
        draw_line(c, cb_x, cb_y + h, cb_x + cb_w, cb_y + h, color);
    }
    
    // 3. 绘制刻度和标签
    draw_rect_outline(c, cb_x, cb_y, cb_w, cb_h, 1, (Color){50, 50, 50, 255});
    
    if (f) {
        int ticks = 5; // 标注 5 个刻度
        char buf[16];
        for (int i = 0; i <= ticks; i++) {
            // 计算数据值
            float val = m_max - (m_max - m_min) * (float)i / ticks;
            int px = cb_x + cb_w + 10;
            int py = cb_y + (int)((float)i / ticks * cb_h);
            
            sprintf(buf, "%.1f", val);
            // 简单的文本偏移补偿
            draw_text(c, f, px, py - 6, buf, 14, (Color){50, 50, 50, 255});
        }
        
        // 绘制单位标题 (Y轴垂直对齐)
        if (unit_label) {
            draw_text(c, f, cb_x - 5, cb_y - 25, unit_label, 16, (Color){30, 30, 30, 255});
        }
    }
}
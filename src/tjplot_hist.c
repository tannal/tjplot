#include "tjplot.h"
#include "tjplot_hist.h"
#include <stdlib.h>
#include <float.h>

void plot_hist(Canvas* c, Font* f, Viewport* v, float* data, int count, HistConfig config) {
    if (count <= 0 || config.bins <= 0) return;

    // 1. 统计预处理：找到数据的范围
    float d_min = FLT_MAX;
    float d_max = -FLT_MAX;
    for (int i = 0; i < count; i++) {
        if (data[i] < d_min) d_min = data[i];
        if (data[i] > d_max) d_max = data[i];
    }
    
    // 如果数据全部相等，稍微偏移一下防止除以0
    if (d_max == d_min) d_max += 1.0f;

    // 2. 创建分箱（Bins）
    int* bin_counts = (int*)calloc(config.bins, sizeof(int));
    float bin_width = (d_max - d_min) / config.bins;

    for (int i = 0; i < count; i++) {
        int bin_idx = (int)((data[i] - d_min) / bin_width);
        if (bin_idx >= config.bins) bin_idx = config.bins - 1;
        if (bin_idx < 0) bin_idx = 0;
        bin_counts[bin_idx]++;
    }

    // 3. 计算纵轴比例
    // 找到频数最高的箱子，作为 Y 轴 100% 的参考
    int max_freq = 0;
    for (int i = 0; i < config.bins; i++) {
        if (bin_counts[i] > max_freq) max_freq = bin_counts[i];
    }

    // 4. 开始绘制
    float slot_w = (float)v->screen_w / config.bins;
    for (int i = 0; i < config.bins; i++) {
        // 计算当前柱子的高度（像素）
        float freq_ratio = (float)bin_counts[i] / max_freq;
        int bar_h = (int)(freq_ratio * v->screen_h);
        
        int x = v->screen_x + (int)(i * slot_w);
        int y = v->screen_y + v->screen_h - bar_h;
        int w = (int)slot_w;

        // 绘制填充
        draw_rect_filled(c, x, y, w, bar_h, config.bar_color);
        
        // 绘制边框（可选，工业级图表通常会有细边框以增加辨识度）
        if (config.edge_color.a > 0) {
            // draw_rect_outline 是我们之前的核心函数
            draw_line(c, x, y, x, y + bar_h, config.edge_color); // 左边线
            draw_line(c, x, y, x + w, y, config.edge_color);     // 顶边线
        }
    }

    // 5. 自动更新坐标轴标签 (可选辅助)
    // 实际应用中，我们需要把 d_min 到 d_max 映射到 X 轴刻度上
    
    free(bin_counts);
}
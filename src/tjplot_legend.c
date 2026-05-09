#include "tjplot_legend.h"
#include "tjplot_text.h"

#include <string.h>

void draw_legend(Canvas* c, Font* f, LegendConfig* config) {
    if (config->count == 0 || !f) return;

    int padding = 10;
    int item_height = config->font_size + 8;
    int icon_size = config->font_size - 2;
    
    // 1. 自动计算外框宽度 (基于最长文字长度)
    int max_text_w = 0;
    for (int i = 0; i < config->count; i++) {
        int w = strlen(config->items[i].label) * (config->font_size / 2);
        if (w > max_text_w) max_text_w = w;
    }
    int box_w = max_text_w + icon_size + padding * 3;
    int box_h = config->count * item_height + padding * 2;

    // 2. 绘制背景框 (半透明白色背景 + 深色边框)
    draw_rect_filled(c, config->x, config->y, box_w, box_h, (Color){255, 255, 255, 200});
    draw_rect_outline(c, config->x, config->y, box_w, box_h, 1, (Color){100, 100, 100, 255});

    // 3. 逐行绘制图标和文字
    for (int i = 0; i < config->count; i++) {
        int curr_y = config->y + padding + i * item_height;
        int icon_x = config->x + padding;
        int text_x = icon_x + icon_size + padding;

        // 根据类型绘制缩微图标
        if (config->items[i].type == LEGEND_LINE) {
            draw_line(c, icon_x, curr_y + item_height/2, icon_x + icon_size, curr_y + item_height/2, config->items[i].color);
        } else if (config->items[i].type == LEGEND_RECT) {
            draw_rect_filled(c, icon_x, curr_y + 2, icon_size, icon_size, config->items[i].color);
        } else if (config->items[i].type == LEGEND_CIRCLE) {
            draw_circle_filled(c, icon_x + icon_size/2, curr_y + item_height/2, icon_size/2, config->items[i].color);
        }

        // 绘制标签文字
        draw_text(c, f, text_x, curr_y + 2, config->items[i].label, config->font_size, (Color){0, 0, 0, 255});
    }
}
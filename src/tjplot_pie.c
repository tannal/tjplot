#include <math.h>

#include "tjplot_pie.h"
#include "tjplot_text.h"


#define PI 3.1415926535f

// 辅助函数：绘制扇形填充（像素级）
static void draw_filled_arc(Canvas* c, int cx, int cy, int r, float start_ang, float end_ang, Color col) {
    for (int y = -r; y <= r; y++) {
        for (int x = -r; x <= r; x++) {
            if (x*x + y*y <= r*r) {
                float ang = atan2f((float)y, (float)x);
                // 将 atan2 的范围 [-PI, PI] 映射到顺时针逻辑
                if (ang < start_ang && start_ang > PI && ang + 2*PI <= end_ang) ang += 2*PI;
                if (ang >= start_ang && ang <= end_ang) {
                    put_pixel(c, cx + x, cy + y, col, col.a / 255.0f);
                }
            }
        }
    }
}

void plot_pie(Canvas* c, Font* f, Viewport* v, float* data, const char** labels, int count, PieConfig config) {
    int cx = v->screen_x + v->screen_w / 2;
    int cy = v->screen_y + v->screen_h / 2;
    int radius = (v->screen_w < v->screen_h ? v->screen_w : v->screen_h) / 3;

    float total = 0;
    for (int i = 0; i < count; i++) total += data[i];

    float current_angle = config.start_angle;

    for (int i = 0; i < count; i++) {
        float slice_angle = (data[i] / total) * 2 * PI;
        Color col = config.colors[i % config.colors_count];

        // 1. 绘制扇形
        draw_filled_arc(c, cx, cy, radius, current_angle, current_angle + slice_angle, col);

        // 2. 绘制标签
        if (f && labels && labels[i]) {
            float mid_angle = current_angle + slice_angle / 2.0f;
            int lx = cx + cosf(mid_angle) * radius * config.label_offset;
            int ly = cy + sinf(mid_angle) * radius * config.label_offset;
            
            // 简单的文本中心对齐补偿
            draw_text(c, f, lx - 20, ly, labels[i], 16, (Color){50, 50, 50, 255});
        }

        current_angle += slice_angle;
    }
}
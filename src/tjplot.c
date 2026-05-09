#define STB_IMAGE_WRITE_IMPLEMENTATION
#include "stb_image_write.h"

#include "tjplot_text.h"

#include "tjplot.h"
#include <math.h>
#include <stdlib.h>

Canvas* canvas_create(int w, int h) {
    Canvas* c = (Canvas*)malloc(sizeof(Canvas));
    c->width = w;
    c->height = h;
    c->pixels = (Color*)calloc(w * h, sizeof(Color));
    return c;
}

void canvas_free(Canvas* c) {
    if (c) {
        free(c->pixels);
        free(c);
    }
}

void canvas_clear(Canvas* c, Color color) {
    for (int i = 0; i < c->width * c->height; i++) {
        c->pixels[i] = color;
    }
}

void canvas_save(Canvas* c, const char* filename) {
    stbi_write_png(filename, c->width, c->height, 4, c->pixels, c->width * 4);
}

// 工业级 Alpha 混合实现
void put_pixel(Canvas* c, int x, int y, Color color, float alpha) {
    if (x >= 0 && x < c->width && y >= 0 && y < c->height) {
        Color* target = &c->pixels[y * c->width + x];
        float normalized_alpha = (color.a / 255.0f) * alpha;
        
        target->r = (uint8_t)(color.r * normalized_alpha + target->r * (1.0f - normalized_alpha));
        target->g = (uint8_t)(color.g * normalized_alpha + target->g * (1.0f - normalized_alpha));
        target->b = (uint8_t)(color.b * normalized_alpha + target->b * (1.0f - normalized_alpha));
        target->a = 255; // 保持背景不透明
    }
}



// --- 坐标轴实现 ---

void draw_axis(Canvas* c, Font* f, const char* x_label, const char* y_label) {
    int m = 80; // Margin
    Color black = {0, 0, 0, 255};
    
    // 绘制坐标轴线
    draw_line(c, m, c->height - m, c->width - m, c->height - m, black); // X轴
    draw_line(c, m, m, m, c->height - m, black);                       // Y轴

    // 绘制箭头
    draw_line(c, c->width - m, c->height - m, c->width - m - 10, c->height - m - 5, black);
    draw_line(c, m, m, m - 5, m + 10, black);

    // 绘制标签
    if (f) {
        draw_text(c, f, c->width / 2, c->height - 30, x_label, 20, black);
        draw_text(c, f, 10, m - 20, y_label, 20, black);
    }
}

void draw_line(Canvas* c, int x0, int y0, int x1, int y1, Color color) {
    int dx = abs(x1 - x0), sx = x0 < x1 ? 1 : -1;
    int dy = -abs(y1 - y0), sy = y0 < y1 ? 1 : -1;
    int err = dx + dy, e2;
    while (1) {
        put_pixel(c, x0, y0, color, 1.0f);
        if (x0 == x1 && y0 == y1) break;
        e2 = 2 * err;
        if (e2 >= dy) { err += dy; x0 += sx; }
        if (e2 <= dx) { err += dx; y0 += sy; }
    }
}

void draw_rect_filled(Canvas* c, int x, int y, int w, int h, Color color) {
    for (int i = y; i < y + h; i++) {
        for (int j = x; j < x + w; j++) {
            put_pixel(c, j, i, color, 1.0f);
        }
    }
}

/**
 * 绘制带抗锯齿效果的圆环
 * 修复：确保参数与头文件声明一致
 */
void draw_circle_outline(Canvas* c, int cx, int cy, float r, float thickness, Color col) {
    int min_x = cx - (int)(r + thickness);
    int max_x = cx + (int)(r + thickness);
    int min_y = cy - (int)(r + thickness);
    int max_y = cy + (int)(r + thickness);

    if (min_x < 0) min_x = 0;
    if (max_x >= c->width) max_x = c->width - 1;
    if (min_y < 0) min_y = 0;
    if (max_y >= c->height) max_y = c->height - 1;

    float inner_r2 = (r - thickness / 2.0f) * (r - thickness / 2.0f);
    float outer_r2 = (r + thickness / 2.0f) * (r + thickness / 2.0f);

    for (int y = min_y; y <= max_y; y++) {
        for (int x = min_x; x <= max_x; x++) {
            float dx = (float)(x - cx);
            float dy = (float)(y - cy);
            float dist2 = dx * dx + dy * dy;

            if (dist2 <= outer_r2 && dist2 >= inner_r2) {
                float dist = sqrtf(dist2);
                float diff = fabsf(dist - r);
                float edge_alpha = 1.0f;
                
                // 边缘 1 像素内进行平滑淡出
                if (diff > (thickness / 2.0f - 1.0f)) {
                    edge_alpha = 1.0f - (diff - (thickness / 2.0f - 1.0f));
                }
                
                if (edge_alpha > 0) {
                    put_pixel(c, x, y, col, (col.a / 255.0f) * edge_alpha);
                }
            }
        }
    }
}


void draw_circle_filled(Canvas* c, int cx, int cy, float r, Color col) {
    if (!c || r <= 0) return;

    // 1. 确定计算区域（Bounding Box），避免全屏扫描
    int min_x = cx - (int)ceilf(r + 1);
    int max_x = cx + (int)ceilf(r + 1);
    int min_y = cy - (int)ceilf(r + 1);
    int max_y = cy + (int)ceilf(r + 1);

    // 2. 边界裁剪：防止超出画布导致崩溃
    if (min_x < 0) min_x = 0;
    if (max_x >= c->width) max_x = c->width - 1;
    if (min_y < 0) min_y = 0;
    if (max_y >= c->height) max_y = c->height - 1;

    float r2 = r * r;
    float base_alpha = col.a / 255.0f;

    for (int y = min_y; y <= max_y; y++) {
        for (int x = min_x; x <= max_x; x++) {
            // 计算像素中心点到圆心的距离平方
            float dx = (float)x - (float)cx;
            float dy = (float)y - (float)cy;
            float dist2 = dx * dx + dy * dy;

            if (dist2 < r2) {
                float dist = sqrtf(dist2);
                float final_alpha = base_alpha;

                // 3. 工业级抗锯齿逻辑：边缘 1 像素淡出
                // 如果距离在 [r-1, r] 之间，进行线性插值
                if (dist > r - 1.0f) {
                    final_alpha *= (r - dist);
                }

                if (final_alpha > 0.001f) {
                    put_pixel(c, x, y, col, final_alpha);
                }
            }
        }
    }
}

void draw_rect_outline(Canvas* c, int x, int y, int w, int h, int thickness, Color col) {
    if (!c || w <= 0 || h <= 0 || thickness <= 0) return;

    // 为了让边框看起来是对称的，我们将线条分布在边缘两侧
    // 但在像素绘图中，简单的做法是分四次绘制加粗的直线
    
    // 1. 顶边 (Top)
    // 从 (x, y) 到 (x + w, y)，高度覆盖 thickness
    for (int i = 0; i < thickness; i++) {
        draw_line(c, x, y + i, x + w, y + i, col);
    }

    // 2. 底边 (Bottom)
    for (int i = 0; i < thickness; i++) {
        draw_line(c, x, y + h - i, x + w, y + h - i, col);
    }

    // 3. 左边 (Left)
    // 注意：为了防止拐角重复绘制导致的 Alpha 叠加过深，
    // 纵向线段可以缩短一点，或者直接覆盖（如果 col.a == 255 则无所谓）
    for (int i = 0; i < thickness; i++) {
        draw_line(c, x + i, y, x + i, y + h, col);
    }

    // 4. 右边 (Right)
    for (int i = 0; i < thickness; i++) {
        draw_line(c, x + w - i, y, x + w - i, y + h, col);
    }
}

void plot_line(Canvas* c, Viewport* v, float* data_x, float* data_y, int count, Color col) {
    if (!c || !v || !data_x || !data_y || count < 2) return;

    for (int i = 0; i < count - 1; i++) {
        int x1, y1, x2, y2;

        // 1. 将数据点 A 转换为屏幕坐标
        transform_point(v, data_x[i], data_y[i], &x1, &y1);

        // 2. 将数据点 B 转换为屏幕坐标
        transform_point(v, data_x[i+1], data_y[i+1], &x2, &y2);

        // 3. 绘制线段
        // 注意：这里的 draw_line 是我们在基础绘图层实现的（带边界裁剪和抗锯齿）
        draw_line(c, x1, y1, x2, y2, col);

        // 4. 工业级加粗技巧（可选）：
        // 如果需要加粗，可以在 y+1 或 x+1 的位置重画一次，或者实现带宽度的线段算法
    }
}


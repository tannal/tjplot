#define STB_IMAGE_WRITE_IMPLEMENTATION
#include "stb_image_write.h"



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


#ifndef TJPLOT_H
#define TJPLOT_H

#include <stdint.h>

typedef struct {
    uint8_t r, g, b, a;
} Color;

typedef struct {
    int width;
    int height;
    Color* pixels;
} Canvas;

// 字体结构体
typedef struct {
    unsigned char* ttf_buffer;
    void* info; // 内部存 stbtt_fontinfo
} Font;

// 画布生命周期
Canvas* canvas_create(int w, int h);
void canvas_free(Canvas* c);
void canvas_clear(Canvas* c, Color color);
void canvas_save(Canvas* c, const char* filename);

// 基础绘图接口 (支持 alpha：0.0f - 1.0f)
void put_pixel(Canvas* c, int x, int y, Color color, float alpha);
void draw_line(Canvas* c, int x0, int y0, int x1, int y1, Color color);
void draw_rect_filled(Canvas* c, int x, int y, int w, int h, Color color);

// 字体支持
Font* font_load(const char* path);
void font_free(Font* f);
void draw_text(Canvas* c, Font* f, float x, float y, const char* text, float size, Color color);

// 坐标轴支持
void draw_axis(Canvas* c, Font* f, const char* x_label, const char* y_label);

// 高级图表 API
void plot_histogram(Canvas* c, float* data, int count, Color color);
void plot_radar_detailed(Canvas* c, float* data, int count, Color color);
void plot_smooth_curve(Canvas* c, float* data, int count, Color color);

#endif
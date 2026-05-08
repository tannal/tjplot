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

typedef struct {
    float x_min, x_max;
    float y_min, y_max;
    int screen_x, screen_y; // 绘图区起点
    int screen_w, screen_h; // 绘图区宽高
} Viewport;

// 将数据点的 (x, y) 转换为像素坐标 (px, py)
static inline void transform_point(Viewport* v, float x, float y, int* px, int* py) {
    *px = v->screen_x + (int)((x - v->x_min) / (v->x_max - v->x_min) * v->screen_w);
    *py = v->screen_y + v->screen_h - (int)((y - v->y_min) / (v->y_max - v->y_min) * v->screen_h);
}

// 画布生命周期
Canvas* canvas_create(int w, int h);
void canvas_free(Canvas* c);
void canvas_clear(Canvas* c, Color color);
void canvas_save(Canvas* c, const char* filename);

// 基础绘图接口 (支持 alpha：0.0f - 1.0f)
void put_pixel(Canvas* c, int x, int y, Color color, float alpha);
void draw_line(Canvas* c, int x0, int y0, int x1, int y1, Color color);
/**
 * 绘制基础折线图
 * @param data_x X轴数据数组
 * @param data_y Y轴数据数组
 * @param count 数据点数量
 * @param col 线条颜色
 */
void plot_line(Canvas* c, Viewport* v, float* data_x, float* data_y, int count, Color col);

void draw_rect_filled(Canvas* c, int x, int y, int w, int h, Color color);

// 字体支持
Font* font_load(const char* path);
void font_free(Font* f);
void draw_text(Canvas* c, Font* f, float x, float y, const char* text, float size, Color color);

// 坐标轴支持
void draw_axis(Canvas* c, Font* f, const char* x_label, const char* y_label);

void draw_circle_outline(Canvas* c, int cx, int cy, float r, float thickness, Color col);

/**
 * 绘制实心圆（带抗锯齿）
 * @param cx, cy 圆心坐标
 * @param r 半径
 * @param col 颜色
 */
void draw_circle_filled(Canvas* c, int cx, int cy, float r, Color col);

/**
 * 绘制矩形边框
 * @param x, y 矩形左上角坐标
 * @param w, h 宽度和高度
 * @param thickness 线条粗细
 * @param col 颜色
 */
void draw_rect_outline(Canvas* c, int x, int y, int w, int h, int thickness, Color col);

#endif
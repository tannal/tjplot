#define STB_IMAGE_WRITE_IMPLEMENTATION
#include "stb_image_write.h"

#define STB_TRUETYPE_IMPLEMENTATION
#include "stb_truetype.h"

#include "tjplot.h"
#include <math.h>
#include <stdlib.h>
#include <string.h>

#define PI 3.1415926535f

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

// --- 字体引擎实现 ---

Font* font_load(const char* path) {
    FILE* fp = fopen(path, "rb");
    if (!fp) return NULL;
    fseek(fp, 0, SEEK_END);
    long size = ftell(fp);
    fseek(fp, 0, SEEK_SET);

    Font* f = malloc(sizeof(Font));
    f->ttf_buffer = malloc(size);
    fread(f->ttf_buffer, 1, size, fp);
    fclose(fp);

    f->info = malloc(sizeof(stbtt_fontinfo));
    if (!stbtt_InitFont((stbtt_fontinfo*)f->info, f->ttf_buffer, 0)) {
        free(f->ttf_buffer);
        free(f->info);
        free(f);
        return NULL;
    }
    return f;
}

void font_free(Font* f) {
    if (f) {
        if (f->ttf_buffer) free(f->ttf_buffer);
        if (f->info) free(f->info);
        free(f);
    }
}

// 工业级 UTF-8 解码器
static const char* utf8_to_codepoint(const char* s, uint32_t* codepoint) {
    unsigned char c = (unsigned char)*s;
    if (c < 0x80) {
        *codepoint = c;
        return s + 1;
    } else if ((c & 0xE0) == 0xC0) {
        *codepoint = ((c & 0x1F) << 6) | (s[1] & 0x3F);
        return s + 2;
    } else if ((c & 0xF0) == 0xE0) {
        *codepoint = ((c & 0x0F) << 12) | ((s[1] & 0x3F) << 6) | (s[2] & 0x3F);
        return s + 3;
    } else if ((c & 0xF8) == 0xF0) {
        *codepoint = ((c & 0x07) << 18) | ((s[1] & 0x3F) << 12) | ((s[2] & 0x3F) << 6) | (s[3] & 0x3F);
        return s + 4;
    }
    *codepoint = 0;
    return s + 1;
}

void draw_text(Canvas* c, Font* f, float x, float y, const char* text, float size, Color color) {
    if (!f || !text) return;
    stbtt_fontinfo* info = (stbtt_fontinfo*)f->info;
    float scale = stbtt_ScaleForPixelHeight(info, size);
    
    int ascent, descent, lineGap;
    stbtt_GetFontVMetrics(info, &ascent, &descent, &lineGap);
    float baseline = y + ascent * scale;

    const char* p = text;
    while (*p) {
        uint32_t codepoint;
        p = utf8_to_codepoint(p, &codepoint); // 关键：解码 UTF-8

        int advance, lsb;
        stbtt_GetCodepointHMetrics(info, codepoint, &advance, &lsb);

        int out_w, out_h, out_xoff, out_yoff;
        unsigned char* bitmap = stbtt_GetCodepointBitmap(info, 0, scale, codepoint, &out_w, &out_h, &out_xoff, &out_yoff);

        if (bitmap) {
            for (int j = 0; j < out_h; j++) {
                for (int i = 0; i < out_w; i++) {
                    int px = (int)x + out_xoff + i;
                    int py = (int)baseline + out_yoff + j;
                    
                    if (px >= 0 && px < c->width && py >= 0 && py < c->height) {
                        float intensity = bitmap[j * out_w + i] / 255.0f;
                        // 工业级：使用之前定义的 put_pixel 进行 Alpha 混合，实现抗锯齿
                        put_pixel(c, px, py, color, intensity);
                    }
                }
            }
            stbtt_FreeBitmap(bitmap, NULL);
        }
        
        // 处理字距 (Kerning) - 进阶工业级需求
        if (*p) {
            uint32_t next_cp;
            utf8_to_codepoint(p, &next_cp);
            int kern = stbtt_GetCodepointKernAdvance(info, codepoint, next_cp);
            x += (advance + kern) * scale;
        } else {
            x += advance * scale;
        }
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

// 1. 直方图
void plot_histogram(Canvas* c, float* data, int count, Color color) {
    int margin = 60;
    int plot_w = c->width - 2 * margin;
    int plot_h = c->height - 2 * margin;
    int bar_w = plot_w / count;

    for (int i = 0; i < count; i++) {
        int bar_h = (int)(data[i] * plot_h);
        draw_rect_filled(c, margin + i * bar_w + 5, c->height - margin - bar_h, 
                         bar_w - 10, bar_h, color);
    }
}

// 2. 复杂雷达图 (带网格)
void plot_radar_detailed(Canvas* c, float* data, int count, Color color) {
    int cx = c->width / 2, cy = c->height / 2;
    int max_radius = (c->width < c->height ? c->width : c->height) / 3;
    Color grid_color = {200, 200, 200, 255};

    for (int level = 1; level <= 5; level++) {
        float r = max_radius * (level / 5.0f);
        for (int i = 0; i < count; i++) {
            float a1 = i * (2 * PI / count) - PI / 2;
            float a2 = (i + 1) * (2 * PI / count) - PI / 2;
            draw_line(c, cx + cos(a1)*r, cy + sin(a1)*r, cx + cos(a2)*r, cy + sin(a2)*r, grid_color);
            if (level == 5) { // 绘制轴线
                draw_line(c, cx, cy, cx + cos(a1)*max_radius, cy + sin(a1)*max_radius, grid_color);
            }
        }
    }

    for (int i = 0; i < count; i++) {
        float a1 = i * (2 * PI / count) - PI / 2;
        float a2 = ((i + 1) % count) * (2 * PI / count) - PI / 2;
        int x1 = cx + cos(a1) * max_radius * data[i];
        int y1 = cy + sin(a1) * max_radius * data[i];
        int x2 = cx + cos(a2) * max_radius * data[(i + 1) % count];
        int y2 = cy + sin(a2) * max_radius * data[(i + 1) % count];
        draw_line(c, x1, y1, x2, y2, color);
    }
}

// 3. 平滑折线图 (Catmull-Rom 插值)
static float catmull_rom(float p0, float p1, float p2, float p3, float t) {
    return 0.5f * ((2 * p1) + (-p0 + p2) * t + 
           (2 * p0 - 5 * p1 + 4 * p2 - p3) * t * t + 
           (-p0 + 3 * p1 - 3 * p2 + p3) * t * t * t);
}

void plot_smooth_curve(Canvas* c, float* data, int count, Color color) {
    int margin = 80;
    float x_step = (float)(c->width - 2 * margin) / (count - 1);
    float h_scale = (float)(c->height - 2 * margin);

    for (int i = 0; i < count - 1; i++) {
        float p0 = data[i == 0 ? 0 : i - 1];
        float p1 = data[i];
        float p2 = data[i + 1];
        float p3 = data[i + 2 >= count ? count - 1 : i + 2];

        for (float t = 0; t < 1.0f; t += 0.02f) {
            float v1 = catmull_rom(p0, p1, p2, p3, t);
            float v2 = catmull_rom(p0, p1, p2, p3, t + 0.02f);
            int x1 = margin + (i + t) * x_step;
            int y1 = c->height - margin - v1 * h_scale;
            int x2 = margin + (i + t + 0.02f) * x_step;
            int y2 = c->height - margin - v2 * h_scale;
            draw_line(c, x1, y1, x2, y2, color);
        }
    }
}
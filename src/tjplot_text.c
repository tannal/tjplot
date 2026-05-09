#include <stdlib.h>
#include <math.h>
#include <stdio.h>

#include "tjplot.h"
#define STB_TRUETYPE_IMPLEMENTATION
#include "tjplot_text.h"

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
    int offset = stbtt_GetFontOffsetForIndex(f->ttf_buffer, 0);
    if (!stbtt_InitFont((stbtt_fontinfo*)f->info, f->ttf_buffer, offset)) {
        printf("Error: stbtt_InitFont failed with offset %d\n", offset);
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

/**
 * 核心：绘制单个字符（支持 Unicode 码点）
 */
int draw_char(Canvas* cv, stbtt_fontinfo* info, int x, int y, uint32_t codepoint, int size, Color col) {
    if (!cv || !info) return 0;

    float scale = stbtt_ScaleForPixelHeight(info, (float)size);
    int width, height, xoff, yoff;
    
    // 修正点：使用传入的 codepoint 而不是 ch
    unsigned char* bitmap = stbtt_GetCodepointBitmap(info, 0, scale, codepoint, &width, &height, &xoff, &yoff);
    // printf("Char: %u, Glyph Index: %d\n", codepoint, stbtt_FindGlyphIndex(info, codepoint));
    if (bitmap) {
        for (int j = 0; j < height; j++) {
            for (int i = 0; i < width; i++) {
                int px = x + i + xoff;
                int py = y + j + yoff;

                if (px < 0 || px >= cv->width || py < 0 || py >= cv->height) continue;

                unsigned char intensity = bitmap[j * width + i];
                if (intensity == 0) continue;

                float alpha_val = intensity / 255.0f;
                put_pixel(cv, px, py, col, alpha_val);
            }
        }
        stbtt_FreeBitmap(bitmap, NULL);
    }

    int advance, lsb;
    stbtt_GetCodepointHMetrics(info, codepoint, &advance, &lsb);
    return (int)(advance * scale);
}

/**
 * 带有回退机制的字符渲染函数
 * @param cv         画布指针
 * @param fonts      字体指针数组 (例如: {SimHei, CambriaMath})
 * @param num_fonts  数组中的字体数量
 * @param x, y       绘制坐标
 * @param cp         Unicode 码点 (如 8711 代表 nabla)
 * @param size       字号
 * @param col        颜色
 * @return           字符的推进宽度 (Advance Width)
 */
int draw_char_fallback(Canvas* cv, Font** fonts, int num_fonts, int x, int y, uint32_t cp, int size, Color col) {
    for (int i = 0; i < num_fonts; i++) {
        if (!fonts[i] || !fonts[i]->info) continue;
        
        stbtt_fontinfo* info = (stbtt_fontinfo*)fonts[i]->info;
        
        // 关键：检查当前字体是否包含该码点的字形
        // 返回 0 表示该字体不支持此字符（即“方块”原因）
        int glyph_idx = stbtt_FindGlyphIndex(info, cp);
        
        if (glyph_idx > 0) {
            // 找到有效字形，执行渲染
            float scale = stbtt_ScaleForPixelHeight(info, (float)size);
            
            int width, height, xoff, yoff;
            unsigned char* bitmap = stbtt_GetCodepointBitmap(info, 0, scale, cp, &width, &height, &xoff, &yoff);
            
            if (bitmap) {
                // 这里的渲染逻辑与你原有的 draw_char 一致
                for (int row = 0; row < height; row++) {
                    for (int col_idx = 0; col_idx < width; col_idx++) {
                        int px = x + col_idx + xoff;
                        int py = y + row + yoff;
                        
                        // 边界检查
                        if (px >= 0 && px < cv->width && py >= 0 && py < cv->height) {
                            float alpha = bitmap[row * width + col_idx] / 255.0f;
                            // 混合像素 (如果你有通用的 put_pixel)
                            put_pixel(cv, px, py, col, alpha);
                        }
                    }
                }
                stbtt_FreeBitmap(bitmap, NULL);
            }
            
            // 返回该字符在当前字体下的水平推进值
            int advance, lsb;
            stbtt_GetCodepointHMetrics(info, cp, &advance, &lsb);
            return (int)(advance * scale);
        }
    }

    // --- Fallback 失败的情况 ---
    // 如果所有字体都没有这个字符，画一个简单的占位矩形或返回默认宽度
    printf("Warning: Glyph not found for codepoint %u in all %d fonts\n", cp, num_fonts);
    return size / 2; 
}
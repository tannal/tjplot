#include <stdlib.h>
#include <math.h>
#include <stdio.h>

#include "tjplot.h"

#define STB_TRUETYPE_IMPLEMENTATION
#include "stb_truetype.h"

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
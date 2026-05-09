#ifndef TJPLOT_TEXT_H
#define TJPLOT_TEXT_H

#include "tjplot.h"

#include "stb_truetype.h"


// 字体支持
Font* font_load(const char* path);
void font_free(Font* f);
void draw_text(Canvas* c, Font* f, float x, float y, const char* text, float size, Color color);
int draw_char(Canvas* cv, stbtt_fontinfo* info, int x, int y, unsigned int codepoint, int size, Color col);

int draw_char_fallback(Canvas* cv, Font** fonts, int num_fonts, int x, int y, uint32_t cp, int size, Color col);
#endif
#ifndef TJPLOT_LATEX_H
#define TJPLOT_LATEX_H

#include "tjplot.h"

typedef int bool;
#define true 1
#define false 0

typedef struct {
    const char* name;
    unsigned int code;
} GreekSymbol;

static GreekSymbol greek_table[] = {
    {"alpha", 0x03B1}, {"beta", 0x03B2}, {"gamma", 0x03B3}, {NULL, 0}
};

typedef struct {
    float x, y;
    int base_font_size;
    Color color;
    bool is_latex; // 是否开启解析
} TextConfig;

// 核心渲染函数
void draw_text_latex(Canvas* cv, Font* f, float x, float y, const char* text, float size, Color color);
#endif
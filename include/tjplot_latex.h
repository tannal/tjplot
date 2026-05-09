#ifndef TJPLOT_LATEX_H
#define TJPLOT_LATEX_H

#include "tjplot.h"
#include "tjplot_text.h"

typedef int bool;
#define true 1
#define false 0

typedef struct {
    float x, y;
    int base_font_size;
    Color color;
    bool is_latex; // 是否开启解析
} TextConfig;

// 核心渲染函数
void draw_text_latex(Canvas* cv, stbtt_fontinfo* info, int x, int y, const char* text, int size, Color col);

#endif
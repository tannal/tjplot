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

static GreekSymbol latex_symbols[] = {
    // --- 小写希腊字母 ---
    {"alpha", 0x03B1}, {"beta", 0x03B2}, {"gamma", 0x03B3}, {"delta", 0x03B4},
    {"epsilon", 0x03B5}, {"zeta", 0x03B6}, {"eta", 0x03B7}, {"theta", 0x03B8},
    {"iota", 0x03B9}, {"kappa", 0x03BA}, {"lambda", 0x03BB}, {"mu", 0x03BC},
    {"nu", 0x03BD}, {"xi", 0x03BE}, {"omicron", 0x03BF}, {"pi", 0x03C0},
    {"rho", 0x03C1}, {"sigma", 0x03C3}, {"tau", 0x03C4}, {"upsilon", 0x03C5},
    {"phi", 0x03C6}, {"chi", 0x03C7}, {"psi", 0x03C8}, {"omega", 0x03C9},

    // --- 大写希腊字母 ---
    {"Gamma", 0x0393}, {"Delta", 0x0394}, {"Theta", 0x0398}, {"Lambda", 0x039B},
    {"Xi", 0x039E}, {"Pi", 0x03A0}, {"Sigma", 0x03A3}, {"Phi", 0x03A6},
    {"Psi", 0x03A8}, {"Omega", 0x03A9},

    // --- 数学运算符 ---
    {"times", 0x00D7}, {"div", 0x00F7}, {"pm", 0x00B1}, {"mp", 0x2213},
    {"cdot", 0x22C5}, {"star", 0x22C6}, {"partial", 0x2202}, {"nabla", 0x2207},
    {"infty", 0x221E}, {"int", 0x222B}, {"sum", 0x2211}, {"prod", 0x220F},

    // --- 关系符号 ---
    {"approx", 0x2248}, {"ne", 0x2260}, {"le", 0x2264}, {"ge", 0x2265},
    {"forall", 0x2200}, {"exists", 0x2203}, {"in", 0x2208}, {"ni", 0x220B},
    {"rightarrow", 0x2192},
    {NULL, 0}
};


typedef struct {
    float x, y;
    int base_font_size;
    Color color;
    bool is_latex; // 是否开启解析
} TextConfig;

// ----------------------------------------------------------------            
// 1. 盒子模型结构体，用于递归测量
// ----------------------------------------------------------------
typedef struct {
    float width;
    float ascent;
    float descent;
} LatexBox;

LatexBox measure_latex_recursive(Font** fonts, int nf, const char* text, float size);

// 核心渲染函数
void draw_text_latex(Canvas* cv, Font** fonts, int num_fonts, float x, float y, const char* text, float size, Color color);
#endif
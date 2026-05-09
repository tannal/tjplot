#include "tjplot.h"
#include "tjplot_text.h"
#include "tjplot_latex.h"

#include <stdio.h>

int main() {
    Canvas* cv = canvas_create(1200, 400);
    canvas_clear(cv, (Color){255, 255, 255, 255});

    // 字体栈：先看 times，没有的字符去 cambria 找
    Font* fonts[2];
    fonts[0] = font_load("assets/times.ttf");
    fonts[1] = font_load("assets/cambria.ttc"); // 这里的 font_load 内部应实现 TTC offset 处理

    Color blue = {0, 50, 150, 255};

    // 1. 测试复杂分数嵌套
    draw_text_latex(cv, fonts, 2, 50, 100, "Nested: \\frac{1}{\\frac{x}{y}} + \\sqrt{a^2 + b^2}", 30, blue);

    // 2. 测试你之前的梯度公式 (确保 \nabla 不再是方块)
    draw_text_latex(cv, fonts, 2, 50, 250, "Loss: J(\\theta) = \\frac{1}{m} \\sum \\nabla_{\\theta} L(y, \\hat{y})", 30, blue);

    canvas_save(cv, "output_latex.png");
    return 0;
}
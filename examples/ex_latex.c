#include "tjplot.h"
#include "tjplot_latex.h"
#include "tjplot_text.h"

#include <stdio.h>

int main() {
    Canvas *cv = canvas_create(1200, 400);
    canvas_clear(cv, (Color){255, 255, 255, 255});

    // 字体栈：先看 times，没有的字符去 cambria 找
    Font *fonts[2];
    fonts[0] = font_load("assets/times.ttf");
    fonts[1] = font_load("assets/cambria.ttc"); // 这里的 font_load 内部应实现 TTC offset 处理

    Color blue = {0, 50, 150, 255};

    // 3. 深度递归：测试 \frac 和 \sqrt 的多层嵌套
    // 验证 point 2: 熔断机制是否生效，以及符号在极小 size 下的渲染情况
    draw_text_latex(cv, fonts, 2, 50, 50, "Deep: \\sqrt{1 + \\frac{1}{1 + \\frac{1}{x^2}}}", 28,
                    blue);

    // 1. 测试复杂分数嵌套
    draw_text_latex(cv, fonts, 2, 50, 100, "Nested: \\frac{1}{\\frac{x}{y}} + \\sqrt{a^2 + b^2}",
                    30, blue);

    // 4. 正态分布概率密度：测试积分号、无穷大符号和指数嵌套
    draw_text_latex(
        cv, fonts, 2, 50, 150,
        "Gauss: f(x) = \\frac{1}{\\sigma\\sqrt{2\\pi}} \\exp(-\\frac{(x-\\mu)^2}{2\\sigma^2})", 26,
        blue);

    // 2. 测试你之前的梯度公式 (确保 \nabla 不再是方块)
    draw_text_latex(cv, fonts, 2, 50, 250,
                    "Loss: J(\\theta) = \\frac{1}{m} \\sum \\nabla_{\\theta} L(y, \\hat{y})", 30,
                    blue);

    // 5. 极限与导数：测试下标符号的水平居中对齐
    draw_text_latex(cv, fonts, 2, 50, 300,
                    "Limit: f'(a) = \\lim_{h \\to 0} \\frac{f(a+h) - f(a)}{h}", 28, blue);

    // 6. 逻辑谓词：测试 \forall, \exists, \neg, \implies 等符号在字体栈中的切换
    draw_text_latex(cv, fonts, 2, 50, 350,
                    "Logic: \\forall x \\in \\mathbb{R}, \\exists y : y > x^2 \\implies \\neg(y=0)",
                    24, blue);

    canvas_save(cv, "output_latex.png");
    return 0;
}
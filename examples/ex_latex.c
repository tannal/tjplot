#include "tjplot.h"
#include "tjplot_text.h"
#include "tjplot_latex.h"

#include <stdio.h>
#include <stdlib.h>

int main() {
    // 1. 初始化画布
    Canvas* cv = canvas_create(800, 400);
    canvas_clear(cv, (Color){255, 255, 255, 255});

    // 2. 加载字体 (假设使用 stbtt 初始化的 info)
    // 提示：你之前在 C:\Users\tj\tjwork\projects\tjplot\assets 目录下有字体
    stbtt_fontinfo info;
    Font* font = font_load("assets/simhei.ttf");
    stbtt_InitFont(&info, font->ttf_buffer, 0);

    Color black = {30, 30, 30, 255};
    Color blue = {0, 102, 204, 255};

    // 3. 渲染 LaTeX 公式
    // 示例 A: 勾股定理
    draw_text_latex(cv, &info, 100, 100, "Pythagorean: a^2 + b^2 = c^2", 24, black);

    // 示例 B: 化学分子式
    draw_text_latex(cv, &info, 100, 180, "Water Molecule: H_2O", 24, blue);

    // 示例 C: 混合公式
    draw_text_latex(cv, &info, 100, 260, "Formula: f(x) = \alpha x^2 + \beta_0", 32, black);

    // 4. 保存结果
    printf("Rendering LaTeX example to output_latex.png...\n");
    canvas_save(cv, "output_latex.png");

    // 5. 清理
    canvas_free(cv);
    free(font);

    return 0;
}
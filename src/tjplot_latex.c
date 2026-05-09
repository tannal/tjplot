
#include "tjplot_latex.h"
#include "tjplot_text.h"
#include <string.h>

void draw_text_latex(Canvas* cv, stbtt_fontinfo* info, int x, int y, const char* text, int size, Color col) {
    int cur_x = x;
    int base_y = y;
    
    for (int i = 0; text[i] != '\0'; i++) {
        int render_size = size;
        int render_y = base_y;

        // 1. 处理希腊字母 (简单映射原型)
        if (text[i] == '\\' && strncmp(&text[i+1], "alpha", 5) == 0) {
            // 这里假设字体支持 Unicode，0x03B1 是 α
            cur_x += draw_char(cv, info, cur_x, render_y, 0x03B1, render_size, col);
            i += 5; // 跳过 "alpha"
            continue;
        }

        // 2. 处理上标 ^ (只作用于下一个字符)
        if (text[i] == '^') {
            i++; // 指向需要上标的字符
            render_size = (int)(size * 0.7f);
            render_y = base_y - (int)(size * 0.4f);
        }
        // 3. 处理下标 _ (只作用于下一个字符)
        else if (text[i] == '_') {
            i++; 
            render_size = (int)(size * 0.7f);
            render_y = base_y + (int)(size * 0.1f);
        }

        // 4. 执行渲染
        if (text[i] != '\0') {
            cur_x += draw_char(cv, info, cur_x, render_y, text[i], render_size, col);
        }
    }
}

#include "tjplot_latex.h"
#include "tjplot_text.h"
#include <string.h>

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


/**
 * 高级：LaTeX 风格文本渲染
 * 支持 \alpha, \beta, ^(上标), _(下标)
 */
void draw_text_latex(Canvas* cv, Font* f, float x, float y, const char* text, float size, Color color) {
    if (!f || !text) return;
    stbtt_fontinfo* info = (stbtt_fontinfo*)f->info;
    
    float cur_x = x;
    const char* p = text;

    while (*p) {
        uint32_t cp;
        float render_size = size;
        float render_y = y;
        // 1. 处理转义符号 (希腊字母)
        if (*p == '\\') {
            int matched = 0;
            for (int k = 0; greek_table[k].name != NULL; k++) {
                int nlen = strlen(greek_table[k].name);
                if (strncmp(p + 1, greek_table[k].name, nlen) == 0) {
                    cp = greek_table[k].code;
                    p += (nlen + 1); // 跳过 \name
                    matched = 1;
                    break;
                }
            }
            if (!matched) { p++; continue; } // 未匹配则跳过反斜杠
        } 
        // 2. 处理上标
        else if (*p == '^') {
            p++;
            p = utf8_to_codepoint(p, &cp);
            render_size = size * 0.7f;
            render_y = y - size * 0.3f;
        }
        // 3. 处理下标
        else if (*p == '_') {
            p++;
            p = utf8_to_codepoint(p, &cp);
            render_size = size * 0.7f;
            render_y = y + size * 0.1f;
        }
        // 4. 普通字符
        else {
            p = utf8_to_codepoint(p, &cp);
        }

        // 渲染并移动坐标
        cur_x += draw_char(cv, info, (int)cur_x, (int)render_y, cp, (int)render_size, color);
    }
}
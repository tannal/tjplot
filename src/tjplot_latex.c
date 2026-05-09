
#include "tjplot_latex.h"
#include "tjplot_text.h"
#include <stdio.h>
#include <string.h>

// 工业级 UTF-8 解码器
static const char *utf8_to_codepoint(const char *s, uint32_t *codepoint) {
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
        *codepoint =
            ((c & 0x07) << 18) | ((s[1] & 0x3F) << 12) | ((s[2] & 0x3F) << 6) | (s[3] & 0x3F);
        return s + 4;
    }
    *codepoint = 0;
    return s + 1;
}

// 2. 增强型花括号提取：支持平衡嵌套提取
static const char *parse_group_balanced(const char *s, char *buffer) {
    const char *p = strchr(s, '{');
    if (!p) {
        // 如果没有花括号，只取下一个有效字符/命令
        if (*s == '\\') {
            // 简单处理单命令情况
            const char *end = s + 1;
            while (*end && *end != ' ' && *end != '{' && *end != '^' && *end != '_')
                end++;
            size_t len = end - s;
            memcpy(buffer, s, len);
            buffer[len] = '\0';
            return end;
        }
        buffer[0] = *s;
        buffer[1] = '\0';
        return s + 1;
    }

    p++; // 跳过 '{'
    int depth = 1;
    while (*p && depth > 0) {
        if (*p == '{')
            depth++;
        else if (*p == '}')
            depth--;

        if (depth > 0)
            *buffer++ = *p;
        p++;
    }
    *buffer = '\0';
    return p; // 返回结束花括号后的位置
}

// 3. 递归测量逻辑：解决重叠的核心
LatexBox measure_latex_recursive(Font **fonts, int nf, const char *text, float size) {
    // 熔断：防止无限递归或无效计算
    if (size < 0.1f || !text || *text == '\0') {
        return (LatexBox){0, 0, 0};
    }
    LatexBox box = {0, size * 0.8f, size * 0.2f};
    const char *p = text;

    while (*p) {
        if (strncmp(p, "\\frac", 5) == 0) {
            char num[128], den[128];
            p = parse_group_balanced(p + 5, num);
            p = parse_group_balanced(p, den);
            LatexBox b_num = measure_latex_recursive(fonts, nf, num, size * 0.75f);
            LatexBox b_den = measure_latex_recursive(fonts, nf, den, size * 0.75f);
            box.width += (b_num.width > b_den.width ? b_num.width : b_den.width) + 10.0f;
        } else if (strncmp(p, "\\sqrt", 5) == 0) {
            char content[128];
            p = parse_group_balanced(p + 5, content);
            LatexBox b_inner = measure_latex_recursive(fonts, nf, content, size);
            box.width += b_inner.width + 14.0f;
        } else if (*p == '^' || *p == '_') {
            char sub[128];
            // 重要：传入 p + 1 以跳过 '^' 或 '_' 本身
            const char *next_p = parse_group_balanced(p + 1, sub);

            // 熔断：如果 size 已经过小（比如由于深层嵌套），停止递归计算
            if (size > 1.0f) {
                box.width += measure_latex_recursive(fonts, nf, sub, size * 0.6f).width + 2.0f;
            }
            p = next_p; // 更新指针到解析后的位置
        } else if (*p == '\\') {
            box.width += size * 0.65f;
            p++;
            while (*p && *p != ' ' && *p != '{' && *p != '^' && *p != '_')
                p++;
        } else if (*p == ' ') {
            box.width += size * 0.3f;
            p++;
        } else {
            uint32_t cp;
            p = utf8_to_codepoint(p, &cp);
            // 建议：在此处调用 stbtt_GetCodepointHMetrics 获取精确宽度
            box.width += size * 0.55f;
        }
    }
    return box;
}

// 4. 核心渲染函数
void draw_text_latex(Canvas *cv, Font **fonts, int nf, float x, float y, const char *text,
                     float size, Color col) {
    if (!fonts || !text)
        return;
    float cur_x = x;
    const char *p = text;

    while (*p) {
        // --- 处理分数 ---
        if (strncmp(p, "\\frac", 5) == 0) {
            char num_str[128], den_str[128];
            p = parse_group_balanced(p + 5, num_str);
            p = parse_group_balanced(p, den_str);

            LatexBox b_num = measure_latex_recursive(fonts, nf, num_str, size * 0.75f);
            LatexBox b_den = measure_latex_recursive(fonts, nf, den_str, size * 0.75f);
            float max_w = (b_num.width > b_den.width ? b_num.width : b_den.width) + 8.0f;

            // 绘制分子 (居中)
            draw_text_latex(cv, fonts, nf, cur_x + (max_w - b_num.width) / 2, y - size * 0.45f,
                            num_str, size * 0.75f, col);
            // 绘制精确的分数线
            for (int i = 0; i < (int)max_w; i++) {
                put_pixel(cv, (int)cur_x + i, (int)(y - size * 0.18f), col, 1.0f);
            }
            // 绘制分母 (居中)
            draw_text_latex(cv, fonts, nf, cur_x + (max_w - b_den.width) / 2, y + size * 0.35f,
                            den_str, size * 0.75f, col);

            cur_x += max_w + 2.0f;
        }
        // --- 处理根号 ---
        else if (strncmp(p, "\\sqrt", 5) == 0) {
            char content[128];
            p = parse_group_balanced(p + 5, content);
            LatexBox b_inner = measure_latex_recursive(fonts, nf, content, size);

            // 绘制根号折线
            draw_line(cv, cur_x, y - size * 0.1f, cur_x + 3, y + size * 0.2f, col);
            draw_line(cv, cur_x + 3, y + size * 0.2f, cur_x + 7, y - size * 0.65f, col);
            // 绘制随内容伸缩的上横线
            draw_line(cv, cur_x + 7, y - size * 0.65f, cur_x + 10 + b_inner.width, y - size * 0.65f,
                      col);

            draw_text_latex(cv, fonts, nf, cur_x + 9, y, content, size, col);
            cur_x += b_inner.width + 14.0f;
        }
        // --- 处理空格 ---
        else if (*p == ' ') {
            cur_x += size * 0.3f;
            p++;
        }
        // --- 处理普通字符、转义符号及上下标 ---
        else {
            uint32_t cp = 0;
            float r_size = size;
            float r_y = y;

            if (*p == '\\') {
                int matched = 0;
                for (int k = 0; latex_symbols[k].name != NULL; k++) {
                    int nlen = strlen(latex_symbols[k].name);
                    if (strncmp(p + 1, latex_symbols[k].name, nlen) == 0) {
                        cp = latex_symbols[k].code;
                        p += (nlen + 1);
                        matched = 1;
                        break;
                    }
                }
                if (!matched)
                    p++;
            } else if (*p == '^') {
                char sub[128];
                p = parse_group_balanced(p + 1, sub);
                // 这里为了简化演示直接渲染第一个字符，复杂公式建议递归调用
                utf8_to_codepoint(sub, &cp);
                r_size = size * 0.6f;
                r_y = y - size * 0.45f;
            } else if (*p == '_') {
                char sub[128];
                p = parse_group_balanced(p + 1, sub);
                utf8_to_codepoint(sub, &cp);
                r_size = size * 0.6f;
                r_y = y + size * 0.15f;
            } else {
                p = utf8_to_codepoint(p, &cp);
            }

            if (cp) {
                cur_x +=
                    draw_char_fallback(cv, fonts, nf, (int)cur_x, (int)r_y, cp, (int)r_size, col);
            }
        }
    }
}
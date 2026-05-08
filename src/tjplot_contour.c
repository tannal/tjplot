#include "tjplot_contour.h"
#include "tjplot_charts.h"
#include <math.h>
#include <string.h>
#include <stdio.h>

// 辅助：边缘插值点计算
static float get_interp(float v1, float v2, float iso) {
    if (fabsf(v1 - v2) < 1e-6) return 0.5f;
    return (iso - v1) / (v2 - v1);
}

// 辅助函数：绘制带背景遮罩的文字
// 这里的关键是 draw_rect_filled 的颜色通常应与背景对齐
static void draw_text_masked(Canvas* c, Font* f, int x, int y, const char* txt, int size, Color text_col) {
    if (!f) return;
    
    // 估算文本宽度（工业级应由 font_get_bounds 提供，这里暂时手算）
    int text_w = (int)(strlen(txt) * size * 0.6f); 
    int text_h = size;
    
    // 绘制遮罩矩形（白色），略大于文字以切断等高线
    // x, y 通常是文字左上角，我们将其居中偏移
    int rx = x - text_w / 2;
    int ry = y - text_h / 2;
    
    draw_rect_filled(c, rx - 2, ry - 2, text_w + 4, text_h + 4, (Color){255, 255, 255, 255});
    
    // 绘制文字
    draw_text(c, f, rx, ry, txt, size, text_col);
}

void plot_contour(Canvas* c, Viewport* v, Font* f, float* grid, int rows, int cols, 
                  float* levels, int level_count, ContourConfig config) {
    if (!c || !v || !grid || rows < 2 || cols < 2) return;

    // 遍历每一个等高线级别
    for (int l = 0; l < level_count; l++) {
        float iso = levels[l];
        char label_buf[16];
        sprintf(label_buf, "%.1f", iso);

        // 遍历网格
        for (int r = 0; r < rows - 1; r++) {
            for (int cc = 0; cc < cols - 1; cc++) {
                
                // 1. 获取四个顶点的数值
                float v_bl = grid[r * cols + cc];
                float v_br = grid[r * cols + (cc + 1)];
                float v_tr = grid[(r + 1) * cols + (cc + 1)];
                float v_tl = grid[(r + 1) * cols + cc];

                // 2. 确定 Case 索引
                int case_idx = 0;
                if (v_tl >= iso) case_idx |= 8;
                if (v_tr >= iso) case_idx |= 4;
                if (v_br >= iso) case_idx |= 2;
                if (v_bl >= iso) case_idx |= 1;

                if (case_idx == 0 || case_idx == 15) continue;

                // 3. 计算数据坐标系下的 4 个中点 (插值后)
                struct { float x, y; } p[4]; 
                p[0].x = (float)cc;           p[0].y = (float)r + get_interp(v_bl, v_tl, iso); // 左
                p[1].x = (float)cc + get_interp(v_bl, v_br, iso); p[1].y = (float)r;           // 底
                p[2].x = (float)cc + 1;       p[2].y = (float)r + get_interp(v_br, v_tr, iso); // 右
                p[3].x = (float)cc + get_interp(v_tl, v_tr, iso); p[3].y = (float)r + 1;       // 顶

                // 4. 根据 Marching Squares 拓扑表连接点
                int edges[4] = {-1, -1, -1, -1};
                switch (case_idx) {
                    case 1:  case 14: edges[0]=0; edges[1]=1; break; 
                    case 2:  case 13: edges[0]=1; edges[1]=2; break; 
                    case 3:  case 12: edges[0]=0; edges[1]=2; break; 
                    case 4:  case 11: edges[0]=2; edges[1]=3; break; 
                    case 6:  case 9:  edges[0]=1; edges[1]=3; break; 
                    case 7:  case 8:  edges[0]=0; edges[1]=3; break; 
                    case 5:  edges[0]=0; edges[1]=3; edges[2]=1; edges[3]=2; break;
                    case 10: edges[0]=0; edges[1]=1; edges[2]=2; edges[3]=3; break;
                }

                // 5. 映射并绘制线段
                for (int i = 0; i < 4; i += 2) {
                    if (edges[i] == -1) break;
                    int x1, y1, x2, y2;
                    
                    float d_x1 = v->x_min + (p[edges[i]].x / (cols-1)) * (v->x_max - v->x_min);
                    float d_y1 = v->y_min + (p[edges[i]].y / (rows-1)) * (v->y_max - v->y_min);
                    float d_x2 = v->x_min + (p[edges[i+1]].x / (cols-1)) * (v->x_max - v->x_min);
                    float d_y2 = v->y_min + (p[edges[i+1]].y / (rows-1)) * (v->y_max - v->y_min);

                    transform_point(v, d_x1, d_y1, &x1, &y1);
                    transform_point(v, d_x2, d_y2, &x2, &y2);
                    
                    draw_line(c, x1, y1, x2, y2, config.line_color);

                    // --- 核心修改：数值标注逻辑 ---
                    // label_spacing 默认为 10-20 比较合适
                    int spacing = (config.label_spacing > 0) ? config.label_spacing : 15;
                    
                    if (config.show_labels && f && (r % spacing == spacing/2) && (cc % spacing == spacing/2)) {
                        // 在当前线段的中点放置文字
                        int mid_x = (x1 + x2) / 2;
                        int mid_y = (y1 + y2) / 2;
                        
                        // 稍微调整一下颜色，标注通常用深色
                        Color label_col = {50, 50, 50, 255}; 
                        draw_text_masked(c, f, mid_x, mid_y, label_buf, 12, label_col);
                    }
                }
            }
        }
    }
}
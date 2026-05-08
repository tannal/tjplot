#include "tjplot_contour.h"
#include <math.h>

// 辅助：边缘插值点计算
// 根据两个顶点的数值 v1, v2 和目标值 iso，计算插值比例 [0, 1]
static float get_interp(float v1, float v2, float iso) {
    if (fabsf(v1 - v2) < 1e-6) return 0.5f;
    return (iso - v1) / (v2 - v1);
}

void plot_contour(Canvas* c, Viewport* v, float* grid, int rows, int cols, 
                  float* levels, int level_count, ContourConfig config) {
    if (!c || !v || !grid || rows < 2 || cols < 2) return;

    // 遍历每一个等高线级别
    for (int l = 0; l < level_count; l++) {
        float iso = levels[l];

        // 遍历网格中的每一个 Cell (由 4 个相邻像素点组成)
        for (int r = 0; r < rows - 1; r++) {
            for (int cc = 0; cc < cols - 1; cc++) {
                
                // 1. 获取四个顶点的数值 (r, cc 为左下角)
                float v_bl = grid[r * cols + cc];           // Bottom-Left
                float v_br = grid[r * cols + (cc + 1)];     // Bottom-Right
                float v_tr = grid[(r + 1) * cols + (cc + 1)]; // Top-Right
                float v_tl = grid[(r + 1) * cols + cc];     // Top-Left

                // 2. 确定 Case 索引 (二进制编码：TL-TR-BR-BL)
                int case_idx = 0;
                if (v_tl >= iso) case_idx |= 8;
                if (v_tr >= iso) case_idx |= 4;
                if (v_br >= iso) case_idx |= 2;
                if (v_bl >= iso) case_idx |= 1;

                if (case_idx == 0 || case_idx == 15) continue; // 全高或全低，无交线

                // 3. 计算数据坐标系下的 4 个中点 (插值后)
                // 我们定义数据坐标：x 对应 cc, y 对应 r
                struct { float x, y; } p[4]; // 0:左边, 1:底边, 2:右边, 3:顶边

                // 左边 (TL - BL)
                p[0].x = (float)cc;
                p[0].y = (float)r + get_interp(v_bl, v_tl, iso);
                // 底边 (BL - BR)
                p[1].x = (float)cc + get_interp(v_bl, v_br, iso);
                p[1].y = (float)r;
                // 右边 (BR - TR)
                p[2].x = (float)cc + 1;
                p[2].y = (float)r + get_interp(v_br, v_tr, iso);
                // 顶边 (TR - TL)
                p[3].x = (float)cc + get_interp(v_tl, v_tr, iso);
                p[3].y = (float)r + 1;

                // 4. 根据 Marching Squares 拓扑表连接点
                int edges[4] = {-1, -1, -1, -1};
                switch (case_idx) {
                    case 1:  case 14: edges[0]=0; edges[1]=1; break; // BL 独大/独小
                    case 2:  case 13: edges[0]=1; edges[1]=2; break; // BR
                    case 3:  case 12: edges[0]=0; edges[1]=2; break; // 底部两个/顶部两个
                    case 4:  case 11: edges[0]=2; edges[1]=3; break; // TR
                    case 6:  case 9:  edges[0]=1; edges[1]=3; break; // 右侧两个/左侧两个
                    case 7:  case 8:  edges[0]=0; edges[1]=3; break; // TL
                    case 5:  // 鞍点 Case 1
                        edges[0]=0; edges[1]=3; edges[2]=1; edges[3]=2; break;
                    case 10: // 鞍点 Case 2
                        edges[0]=0; edges[1]=1; edges[2]=2; edges[3]=3; break;
                }

                // 5. 映射并绘制
                for (int i = 0; i < 4; i += 2) {
                    if (edges[i] == -1) break;
                    int x1, y1, x2, y2;
                    // 将网格索引坐标映射回 Viewport 数据坐标，再映射到屏幕
                    float d_x1 = v->x_min + (p[edges[i]].x / (cols-1)) * (v->x_max - v->x_min);
                    float d_y1 = v->y_min + (p[edges[i]].y / (rows-1)) * (v->y_max - v->y_min);
                    float d_x2 = v->x_min + (p[edges[i+1]].x / (cols-1)) * (v->x_max - v->x_min);
                    float d_y2 = v->y_min + (p[edges[i+1]].y / (rows-1)) * (v->y_max - v->y_min);

                    transform_point(v, d_x1, d_y1, &x1, &y1);
                    transform_point(v, d_x2, d_y2, &x2, &y2);
                    draw_line(c, x1, y1, x2, y2, config.line_color);
                }
            }
        }
    }
}
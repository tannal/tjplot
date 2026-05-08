#include "tjplot.h"
#include "tjplot_box.h"
#include <stdlib.h>
#include <math.h>

/**
 * 绘制带抗锯齿效果的圆环
 * 修复：确保参数与头文件声明一致
 */
void draw_circle_outline(Canvas* c, int cx, int cy, float r, float thickness, Color col) {
    int min_x = cx - (int)(r + thickness);
    int max_x = cx + (int)(r + thickness);
    int min_y = cy - (int)(r + thickness);
    int max_y = cy + (int)(r + thickness);

    if (min_x < 0) min_x = 0;
    if (max_x >= c->width) max_x = c->width - 1;
    if (min_y < 0) min_y = 0;
    if (max_y >= c->height) max_y = c->height - 1;

    float inner_r2 = (r - thickness / 2.0f) * (r - thickness / 2.0f);
    float outer_r2 = (r + thickness / 2.0f) * (r + thickness / 2.0f);

    for (int y = min_y; y <= max_y; y++) {
        for (int x = min_x; x <= max_x; x++) {
            float dx = (float)(x - cx);
            float dy = (float)(y - cy);
            float dist2 = dx * dx + dy * dy;

            if (dist2 <= outer_r2 && dist2 >= inner_r2) {
                float dist = sqrtf(dist2);
                float diff = fabsf(dist - r);
                float edge_alpha = 1.0f;
                
                // 边缘 1 像素内进行平滑淡出
                if (diff > (thickness / 2.0f - 1.0f)) {
                    edge_alpha = 1.0f - (diff - (thickness / 2.0f - 1.0f));
                }
                
                if (edge_alpha > 0) {
                    put_pixel(c, x, y, col, (col.a / 255.0f) * edge_alpha);
                }
            }
        }
    }
}

// 辅助函数：qsort 升序比较
static int compare_floats(const void* a, const void* b) {
    float fa = *(const float*)a;
    float fb = *(const float*)b;
    return (fa > fb) - (fa < fb);
}

// 辅助函数：计算百分位数 (线性插值法)
static float get_percentile(float* sorted_data, int count, float p) {
    if (count == 0) return 0.0f;
    if (count == 1) return sorted_data[0];
    float idx = p * (count - 1);
    int i = (int)idx;
    float fraction = idx - i;
    if (i + 1 < count) 
        return sorted_data[i] + fraction * (sorted_data[i+1] - sorted_data[i]);
    return sorted_data[i];
}

void plot_boxplot(Canvas* c, Viewport* v, float* data, int count, float x_pos, BoxPlotConfig config) {
    if (!c || !v || !data || count < 4) return;

    // 1. 统计计算：排序并提取四分位数
    float* sorted = malloc(count * sizeof(float));
    if (!sorted) return;
    for(int i = 0; i < count; i++) sorted[i] = data[i];
    qsort(sorted, count, sizeof(float), compare_floats);

    float q1 = get_percentile(sorted, count, 0.25f);
    float q2 = get_percentile(sorted, count, 0.50f);
    float q3 = get_percentile(sorted, count, 0.75f);
    float iqr = q3 - q1;

    float upper_fence = q3 + 1.5f * iqr;
    float lower_fence = q1 - 1.5f * iqr;

    float whisker_max = q3;
    float whisker_min = q1;
    for(int i = 0; i < count; i++) {
        if (sorted[i] <= upper_fence && sorted[i] > whisker_max) whisker_max = sorted[i];
        if (sorted[i] >= lower_fence && sorted[i] < whisker_min) whisker_min = sorted[i];
    }

    // 2. 坐标转换 (Data -> Screen)
    int px_center, py_q1, py_q2, py_q3, py_wmax, py_wmin;
    int dummy_x;
    transform_point(v, x_pos, q1, &px_center, &py_q1);
    transform_point(v, x_pos, q2, &dummy_x, &py_q2);
    transform_point(v, x_pos, q3, &dummy_x, &py_q3);
    transform_point(v, x_pos, whisker_max, &dummy_x, &py_wmax);
    transform_point(v, x_pos, whisker_min, &dummy_x, &py_wmin);

    int bw = (int)config.box_width;

    // 3. 渲染
    // A. 须线 (Whiskers)
    draw_line(c, px_center, py_wmax, px_center, py_q3, config.box_color);
    draw_line(c, px_center, py_wmin, px_center, py_q1, config.box_color);
    draw_line(c, px_center - bw/4, py_wmax, px_center + bw/4, py_wmax, config.box_color);
    draw_line(c, px_center - bw/4, py_wmin, px_center + bw/4, py_wmin, config.box_color);

    // B. 箱体 (矩形) - 确保 y 是较小的那个像素值，height 为正
    int rect_y = (py_q1 < py_q3) ? py_q1 : py_q3;
    int rect_h = abs(py_q1 - py_q3);
    draw_rect_filled(c, px_center - bw/2, rect_y, bw, rect_h, config.box_color);
    
    // C. 中位数线
    draw_line(c, px_center - bw/2, py_q2, px_center + bw/2, py_q2, config.median_color);

    // D. 离群值 (Outliers)
    if (config.show_outliers) {
        for(int i = 0; i < count; i++) {
            if (sorted[i] > whisker_max || sorted[i] < whisker_min) {
                int ox, oy;
                transform_point(v, x_pos, sorted[i], &ox, &oy);
                // 修复：补全了缺失的 thickness 参数 (此处设为 1.5f)
                draw_circle_outline(c, ox, oy, 3.5f, 1.5f, config.box_color);
            }
        }
    }

    free(sorted);
}
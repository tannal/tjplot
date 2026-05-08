#include "tjplot.h"
#include "tjplot_charts.h"
#include <stdio.h>

int main() {
    printf("Initializing tjPlot Industrial Framework...\n");
    
    Canvas* cv = canvas_create(1000, 1000);
    canvas_clear(cv, (Color){245, 245, 245, 255});

    float data[] = {0.1f, 0.4f, 0.3f, 0.8f, 0.5f, 0.9f, 0.6f};
    int n = sizeof(data) / sizeof(data[0]);

    // 绘制直方图 (半透明蓝色)
    plot_histogram(cv, data, n, (Color){50, 150, 250, 180});

    // 绘制复杂雷达图 (深灰色)
    plot_radar_detailed(cv, data, n, (Color){60, 60, 60, 255});

    // 绘制平滑折线 (鲜红色)
    plot_smooth_curve(cv, data, n, (Color){255, 50, 50, 255});

    printf("Saving to output/complex_render.png...\n");
    canvas_save(cv, "complex_render.png");
    
    canvas_free(cv);
    printf("Done.\n");
    return 0;
}
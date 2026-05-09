#include "tjplot.h"
#include "tjplot_text.h"

#include <stdio.h>

int main() {
    Canvas* cv = canvas_create(800, 600);
    canvas_clear(cv, (Color){255, 255, 255, 255});

    // 加载字体 (请确保路径正确，或将字体文件拷贝至项目目录)
    Font* myFont = font_load(FONT_PATH);
    if (!myFont) {
        printf("Font load failed! Check path.\n");
    }

    // 1. 绘制坐标轴
    draw_axis(cv, myFont, "Time (s) / 时间", "Value / 数值");

    // 2. 绘制一些模拟数据和文本
    Color blue = {0, 102, 204, 255};
    draw_line(cv, 80, 520, 400, 200, blue);
    
    if (myFont) {
        draw_text(cv, myFont, 410, 190, "Performance Peak / 性能峰值", 18, blue);
    }

    canvas_save(cv, "axis_text_demo.png");
    
    if (myFont) font_free(myFont);
    canvas_free(cv);
    return 0;
}
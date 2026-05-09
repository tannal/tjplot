#include "tjplot.h"
#include "tjplot_pie.h"
#include "tjplot_text.h"


int main() {
    Canvas* cv = canvas_create(800, 800);
    canvas_clear(cv, (Color){255, 255, 255, 255});
    Font* f = font_load("assets/simhei.ttf");

    Viewport v = { .screen_x = 0, .screen_y = 0, .screen_w = 800, .screen_h = 800 };

    float data[] = {35, 25, 20, 20};
    const char* labels[] = {"C++ (35%)", "Python (25%)", "C (20%)", "Rust (20%)"};
    
    Color palette[] = {
        {70, 130, 180, 255}, {220, 20, 60, 255}, 
        {46, 139, 87, 255},  {255, 165, 0, 255}
    };

    PieConfig cfg = {
        .colors = palette,
        .colors_count = 4,
        .start_angle = -3.1415926f / 2.0f, // 从12点钟方向开始
        .label_offset = 1.2f
    };

    plot_pie(cv, f, &v, data, labels, 4, cfg);

    if (f) draw_text(cv, f, 300, 50, "编程语言市场份额", 30, (Color){0,0,0,255});

    canvas_save(cv, "output_pie.png");
    font_free(f); canvas_free(cv);
    return 0;
}
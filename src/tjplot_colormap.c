#include "tjplot_colormap.h"
#include <math.h>

// 内部线性插值函数
static uint8_t lerp_u8(uint8_t a, uint8_t b, float t) {
    return (uint8_t)(a + (b - a) * t);
}

Color colormap_get(ColorMap* cmap, float val) {
    if (val <= cmap->stops[0].pos) return cmap->stops[0].color;
    if (val >= cmap->stops[cmap->count-1].pos) return cmap->stops[cmap->count-1].color;

    // 寻找数值所在的区间
    for (int i = 0; i < cmap->count - 1; i++) {
        if (val >= cmap->stops[i].pos && val <= cmap->stops[i+1].pos) {
            float t = (val - cmap->stops[i].pos) / (cmap->stops[i+1].pos - cmap->stops[i].pos);
            Color c1 = cmap->stops[i].color;
            Color c2 = cmap->stops[i+1].color;
            
            return (Color){
                lerp_u8(c1.r, c2.r, t),
                lerp_u8(c1.g, c2.g, t),
                lerp_u8(c1.b, c2.b, t),
                lerp_u8(c1.a, c2.a, t)
            };
        }
    }
    return cmap->stops[0].color;
}

// 预设：Jet 风格控制点
static ColorStop jet_stops[] = {
    {0.00f, {0, 0, 131, 255}},   // 深蓝
    {0.25f, {0, 255, 255, 255}}, // 青色
    {0.50f, {255, 255, 0, 255}}, // 黄色
    {0.75f, {255, 128, 0, 255}}, // 橙色
    {1.00f, {255, 0, 0, 255}}    // 红色
};
ColorMap CMAP_JET = {jet_stops, 5};
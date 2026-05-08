#ifndef TJPLOT_HEAPMAP_H
#define TJPLOT_HEAPMAP_H

#include "tjplot.h"
#include "tjplot_colormap.h"

void plot_heatmap(Canvas* c, Viewport* v, float* matrix, int rows, int cols, ColorMap* cmap);

void draw_colorbar(Canvas* c, Font* f, Viewport* v, float m_min, float m_max, ColorMap* cmap, const char* unit_label);

#endif
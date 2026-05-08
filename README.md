https://gemini.google.com/app/6c996cf2e9f81274

# tjPlot: A Lightweight C Scientific Plotting Library

A high-performance, pure C library for generating professional scientific visualizations. No heavy dependencies, just pure mathematical rendering.

## 📊 Visualization Gallery

### 1. Contour & Heatmap (The "Peaks" Engine)
Our most advanced rendering, featuring the Marching Squares algorithm with linear interpolation.
![Peaks Contour Map](peaks_contour.png)
![Professional Heatmap](output_pro_heatmap.png)
![Standard Heatmap](output_heatmap.png)

### 2. Statistical Analysis
Industry-standard plots for data distribution and comparative analysis.
![Box Plot](output_box.png)
![Histogram](output_hist.png)
![Pie Chart](output_pie.png)
![Radar Chart](output_radar.png)

### 3. Scientific Data Series
Clean implementations of standard data visualization techniques.
![Multi-Series with Legend](output_legend.png)
![Error Bar Plot](output_errorbar.png)
![Bubble Plot](output_bubble.png)
![Scatter Plot](output_scatter.png)

### 4. Area & Layout Analysis
Support for area filling and complex coordinate transformations.
![Area Chart](output_area.png)
![Full Area Plot](full_area_plot.png)
![Complex Composition](complex_render.png)

### 5. Infrastructure & UI
The building blocks of the library, including axis rendering and color management.
![Axis Text System](axis_text_demo.png)
![Bar Chart](output_bar.png)
![First Render Test](result.png)

---

## 🛠 Project Structure

- `/src`: Core rendering logic (Lines, Rects, Marching Squares).
- `/include`: Public API definitions.
- `/examples`: Usage demos for every chart type.
- `/assets`: TrueType fonts and system resources.

## 🚀 Quick Start

```bash
# Build with Ninja
ninja -C build

# Run a demo
./bin/ex_contour
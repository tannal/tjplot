cmake_minimum_required(VERSION 3.15)
project(tjPlot VERSION 1.0.0 LANGUAGES C)

# 1. 强制生成编译数据库 (compile_commands.json)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# 2. 编译选项配置
if(MSVC OR CMAKE_C_COMPILER_ID MATCHES "Clang")
    # Windows 下 Clang 的常用警告和优化开关
    add_compile_options(-Wall -Wextra -O2)
endif()

# 3. 指定头文件搜索路径
# PUBLIC 表示使用这个库的其它目标也会自动获得这些路径
add_library(tjplot_lib STATIC src/tjplot.c)
target_include_directories(tjplot_lib PUBLIC 
    include 
    third_party/stb
)

# 4. 创建可执行文件
add_executable(tjplot_demo src/main.c)

# 5. 链接库
target_link_libraries(tjplot_demo PRIVATE tjplot_lib)

# 6. 设置输出目录 (可选)
set_target_properties(tjplot_demo PROPERTIES RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/bin")
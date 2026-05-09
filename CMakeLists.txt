cmake_minimum_required(VERSION 3.15)
project(tjPlot VERSION 1.0.0 LANGUAGES C)

# 1. 强制生成编译数据库
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)

# 2. 编译选项配置
if(MSVC OR CMAKE_C_COMPILER_ID MATCHES "Clang")
    add_compile_options(-Wall -Wextra -O2)
endif()

# 3. 核心库 (tjplot_lib)
# 移除了 src/main.c，只保留核心逻辑实现
file(GLOB TJPLOT_SOURCES "src/*.c")
add_library(tjplot_lib STATIC ${TJPLOT_SOURCES})

target_include_directories(tjplot_lib PUBLIC 
    include 
    third_party/stb
)

target_compile_options(tjplot_lib PRIVATE 
    -g 
    -Xclang -gcodeview        # 明确告诉编译器后端生成 Windows PDB 符号
    -fno-omit-frame-pointer   # 必须保留，方便 samply 回溯
    -gdwarf-4
)

add_definitions(-DFONT_PATH="${CMAKE_SOURCE_DIR}/assets/CambriaMath.ttf")

# 4. 链接数学库 (跨平台处理)
if(NOT MSVC AND NOT WIN32)
    target_link_libraries(tjplot_lib PRIVATE m)
endif()

# 5. 自动搜索 examples 目录下的所有示例程序
file(GLOB EXAMPLE_SOURCES "examples/*.c")

foreach(SOURCE_FILE ${EXAMPLE_SOURCES})
    # 获取文件名（不带后缀），作为可执行文件的名称
    get_filename_component(EXAMPLE_NAME ${SOURCE_FILE} NAME_WE)
    
    # 为每个 .c 文件创建一个独立的可执行文件
    add_executable(${EXAMPLE_NAME} ${SOURCE_FILE})
    
    target_compile_options(${EXAMPLE_NAME} PRIVATE 
        -g 
        -Xclang -gcodeview        # 明确告诉编译器后端生成 Windows PDB 符号
        -fno-omit-frame-pointer   # 必须保留，方便 samply 回溯
        -gdwarf-4
    )
    # 链接核心库
    target_link_libraries(${EXAMPLE_NAME} PRIVATE tjplot_lib)
    
    # 统一设置输出目录到 bin 文件夹
    set_target_properties(${EXAMPLE_NAME} PROPERTIES 
        RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/bin"
    )
    
    message(STATUS "Found example: ${EXAMPLE_NAME}")
endforeach()
cmake_minimum_required(VERSION 3.28)
project(utility)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# ===== Output Directory =====

# 可选参数: 
#	CMAKE_BINARY_DIR   构建目录
#	PROJECT_SOURCE_DIR 项目根目录

# 设置可执行文件/DLL输出目录 (Windows DLL 会输出到这里)
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)
# 设置静态库(.a/.lib)输出目录
set(CMAKE_ARCHIVE_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/lib)
# 设置动态库(.so/.dylib)输出目录
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/lib)

# ===== Compiler Options =====

if (MSVC)
    add_compile_options(/W3)
else ()
    add_compile_options(-Wall)
endif ()

# ===== Build Targets =====

# 源文件列表
set(SOURCE_FILES
        main.cpp
        src/compile_time_utility.hpp
        src/common.hpp
        src/macro.hpp
        src/traits.hpp
        src/stopwatch.hpp
)

# 添加可执行文件
add_executable(utility ${SOURCE_FILES})

# 包含头文件路径
# PRIVATE: 仅当前目标可见
# PUBLIC:  当前目标及依赖该目标的项目可见
# INTERFACE: 仅依赖该目标的项目可见
target_include_directories(utility PRIVATE ${CMAKE_SOURCE_DIR}/src)

# ===== External Dependencies =====

# 1. 查找依赖包
# 语法: find_package(<PackageName> [Version] [REQUIRED] [COMPONENTS ...])
# 参数:
#   REQUIRED   - 如果未找到库, 配置立即停止并报错 (建议开启)
#   COMPONENTS - 仅查找库的特定组件 (例如 Qt 的 Widgets, Network)
#
# 示例 (根据需要取消注释):
# find_package(Threads REQUIRED)        # 查找系统线程库 (Linux/Unix 必须)
# find_package(OpenCV 4.0 REQUIRED)     # 查找 OpenCV 4.0 以上版本

# 2. 链接库到目标
# 语法: target_link_libraries(<Target> <Scope> <LibName>...)
# 参数:
#   <Scope> - PRIVATE (推荐, 仅当前目标使用), PUBLIC (依赖方也需要), INTERFACE (仅依赖方需要)

#target_link_libraries(utility PRIVATE
#        # Threads::Threads
#        # OpenCV::world
#)
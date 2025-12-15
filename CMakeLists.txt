cmake_minimum_required(VERSION 3.10)
project(qt_translation_demo LANGUAGES CXX)

set(CMAKE_INCLUDE_CURRENT_DIR ON)
set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)
set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# 开启编译数据库导出，方便 clangd/VSCode 智能提示
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# 查找Qt组件
find_package(Qt5 COMPONENTS Widgets REQUIRED)
find_package(Qt5LinguistTools REQUIRED)

# 源文件和头文件
set(SOURCES main.cpp mainwindow.cpp)
set(HEADERS mainwindow.h)

# 翻译文件（源代码中的.ts文件）
set(TS_FILES
    translations/demo_zh_CN.ts
)

# 关键：用 lupdate 从源代码提取 tr() 文本，生成/更新 .ts 文件
qt5_create_translation(QM_FILES ${CMAKE_SOURCE_DIR} ${TS_FILES})

# 生成可执行文件
add_executable(${PROJECT_NAME} ${SOURCES} ${HEADERS})
target_link_libraries(${PROJECT_NAME} PRIVATE Qt5::Widgets)

# 关键：指定.qm文件输出到build/translations目录
set(QM_DIR ${CMAKE_BINARY_DIR}/translations)  # CMAKE_BINARY_DIR是build目录
file(MAKE_DIRECTORY ${QM_DIR})  # 确保目录存在

# 生成.qm文件并指定输出目录
qt5_add_translation(QM_FILES ${TS_FILES})
foreach(QM ${QM_FILES})
    get_filename_component(QM_NAME ${QM} NAME)
    set(QM_DEST ${QM_DIR}/${QM_NAME})
    add_custom_command(
        OUTPUT ${QM_DEST}
        COMMAND ${CMAKE_COMMAND} -E copy ${QM} ${QM_DEST}
        DEPENDS ${QM}
    )
    list(APPEND QM_FILES_DEST ${QM_DEST})
endforeach()

# 创建翻译目标
add_custom_target(translations ALL DEPENDS ${QM_FILES_DEST})

# 禁用编译优化，方便调试
set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -O0")
set(CMAKE_C_FLAGS "${CMAKE_C_FLAGS} -O0")

# 强制开启调试信息，方便断点调试
set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -g")
set(CMAKE_C_FLAGS "${CMAKE_C_FLAGS} -g")


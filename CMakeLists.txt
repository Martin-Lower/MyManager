# CMakeLists.txt
cmake_minimum_required(VERSION 3.16)
project(MyManager VERSION 1.0.0 LANGUAGES CXX)

# 设置C++标准
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# 自动处理MOC和RCC
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)
set(CMAKE_AUTOUIC ON)

# 设置输出目录
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/lib)
set(CMAKE_ARCHIVE_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/lib)

# 查找Qt6，使用系统环境变量或手动设置路径
# 如果Qt没有自动找到，可以取消注释下面的行并设置您的Qt路径
# set(CMAKE_PREFIX_PATH "C:/Qt/6.5.3/mingw_64")

# 查找所需的Qt模块
find_package(Qt6 REQUIRED COMPONENTS
    Core
    Quick
    QuickControls2
    Sql
    Widgets
)



# 设置源文件
set(SOURCES
    main.cpp
    DatabaseManager.cpp
    DataModel.cpp
    PageManager.cpp
    AppConfig.cpp
    InstanceChecker.cpp
    BusinessLogic.cpp
)

# 设置头文件
set(HEADERS
    DatabaseManager.h
    DataModel.h
    PageManager.h
    AppConfig.h
    InstanceChecker.h
    BusinessLogic.h
)

# 设置资源文件
set(RESOURCES
    images.qrc
    qml.qrc
)

# 创建可执行文件
add_executable(${PROJECT_NAME}
    ${SOURCES}
    ${HEADERS}
    ${RESOURCES}
)

# 设置目标属性
target_compile_features(${PROJECT_NAME} PRIVATE cxx_std_17)

# 设置包含目录
target_include_directories(${PROJECT_NAME}
    PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}
)

# 链接Qt库
target_link_libraries(${PROJECT_NAME}
    PRIVATE
    Qt6::Core
    Qt6::Quick
    Qt6::QuickControls2
    Qt6::Sql
    Qt6::Widgets
)

# 设置调试和发布模式的不同选项
if(CMAKE_BUILD_TYPE STREQUAL "Debug")
    target_compile_definitions(${PROJECT_NAME} PRIVATE QT_QML_DEBUG)
    message(STATUS "Build type: Debug")
else()
    message(STATUS "Build type: Release")
endif()

# Windows特定设置
if(WIN32)
    # 设置应用程序图标（如果使用Windows资源文件）
    # target_sources(${PROJECT_NAME} PRIVATE app.rc)

    # 设置subsystem为windows（避免显示控制台窗口）
    set_target_properties(${PROJECT_NAME} PROPERTIES
        WIN32_EXECUTABLE TRUE
    )

    # 复制运行时依赖（可选，用于发布）
    if(CMAKE_BUILD_TYPE STREQUAL "Release")
        add_custom_command(TARGET ${PROJECT_NAME} POST_BUILD
            COMMAND ${CMAKE_COMMAND} -E copy_if_different
                $<TARGET_RUNTIME_DLLS:${PROJECT_NAME}>
                $<TARGET_FILE_DIR:${PROJECT_NAME}>
            COMMAND_EXPAND_LISTS
        )
    endif()
endif()

# macOS特定设置
if(APPLE)
    set_target_properties(${PROJECT_NAME} PROPERTIES
        MACOSX_BUNDLE TRUE
        MACOSX_BUNDLE_BUNDLE_NAME "MyManager"
        MACOSX_BUNDLE_BUNDLE_VERSION ${PROJECT_VERSION}
    )
endif()

cmake_minimum_required(VERSION 2.8.12.2)
project(MyPaint)

if(CMAKE_VERSION VERSION_LESS "3.1")
    # 对于 CMake < 3.1，手动设置编译标志
    set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -std=c++11")
else()
    # 新版 CMake 可用标准方式
    set(CMAKE_CXX_STANDARD 11)
    set(CMAKE_CXX_STANDARD_REQUIRED ON)
endif ()

set(CMAKE_AUTOMOC ON)
set(CMAKE_INCLUDE_CURRENT_DIR ON)

#set(CMAKE_PREFIX_PATH "/opt/qtlib560_base")
find_package(Qt5Widgets REQUIRED)

qt5_add_resources(MYPaint_RESOURCES images.qrc)

add_executable(mypaint mypaint.cpp main.cpp
        mypaint.h
        ${MYPaint_RESOURCES})

target_link_libraries(mypaint Qt5::Widgets)

add_executable(readerwindow readerwindow.cpp)
target_link_libraries(readerwindow Qt5::Widgets)
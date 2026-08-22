#!/bin/bash

File="build/GPK"

echo "开始打包所有源码"
mkdir -p build  # 创建 build 目录
g++ \
    src/main.cpp \
    src/GetHTML.hpp \
    src/TUI/TUI.cpp \
    src/IOFile/io.cpp \
    src/Action/Action.cpp \
    -o "$File"

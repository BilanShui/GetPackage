#!/bin/bash

File="build/GPK"

echo "检测是否有打包好的文件"
if [ -f "$File" ]; then
    echo "发现有打包过的内容, 是否删除(y/n):"
    read Wot
    if [ "$Wot" == "y" ] || [ "$Wot" == "Y" ]; then
        rm "$File"
    fi
fi

echo "开始打包所有源码"
mkdir -p build  # 创建 build 目录
g++ \
    src/main.cpp \
    src/GetHTML.cpp \
    -o "$File"

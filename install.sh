#!/bin/bash
# install.sh - GPK 安装/卸载脚本

set -e

# 颜色
RED='\033[0;31m'
GREEN='\033[0;32m'
YELLOW='\033[1;33m'
NC='\033[0m'

# 路径定义
INSTALL_DIR="$HOME/.local/share/GPK"
BIN_LINK="$HOME/.local/bin/GPK"
BUILD_DIR="build"
BINARY="GPK"

# 检测是否已安装
check_installed() {
    if [ -f "$BIN_LINK" ] || [ -d "$INSTALL_DIR" ]; then
        return 0
    else
        return 1
    fi
}

# 自动打包
build_gpk() {
    echo -e "${YELLOW}⚠️  未找到 build/GPK，开始自动打包...${NC}"
    
    if [ ! -f "build.sh" ]; then
        echo -e "${RED}❌ 未找到 build.sh，请确保在项目根目录运行${NC}"
        exit 1
    fi
    
    ./build.sh
    
    if [ ! -f "$BUILD_DIR/$BINARY" ]; then
        echo -e "${RED}❌ 打包失败，请检查 build.sh${NC}"
        exit 1
    fi
    
    echo -e "${GREEN}✅ 打包完成${NC}"
}

# 添加到 PATH（带检查）
add_to_path() {
    local path_entry="$HOME/.local/bin"
    
    # 1. 检查当前 shell 的 PATH 是否已包含
    if echo "$PATH" | grep -q "$path_entry"; then
        echo -e "${GREEN}✅ PATH 已包含 $path_entry${NC}"
        return 0
    fi
    
    # 2. 检查 .bashrc 是否已有配置
    if [ -f "$HOME/.bashrc" ]; then
        if grep -q 'export PATH="$HOME/.local/bin:$PATH"' "$HOME/.bashrc"; then
            echo -e "${GREEN}✅ ~/.bashrc 已有 PATH 配置${NC}"
            # 当前 shell 没有，但配置文件有，需要 source 一下
            export PATH="$HOME/.local/bin:$PATH"
            echo -e "${YELLOW}⏳ 已加载到当前 shell${NC}"
            return 0
        fi
    fi
    
    # 3. 检查 .zshrc
    if [ -f "$HOME/.zshrc" ]; then
        if grep -q 'export PATH="$HOME/.local/bin:$PATH"' "$HOME/.zshrc"; then
            echo -e "${GREEN}✅ ~/.zshrc 已有 PATH 配置${NC}"
            export PATH="$HOME/.local/bin:$PATH"
            echo -e "${YELLOW}⏳ 已加载到当前 shell${NC}"
            return 0
        fi
    fi
    
    # 4. 都没有，追加到 .bashrc
    if [ -f "$HOME/.bashrc" ]; then
        echo 'export PATH="$HOME/.local/bin:$PATH"' >> "$HOME/.bashrc"
        echo -e "${GREEN}✅ 已添加到 ~/.bashrc${NC}"
        export PATH="$HOME/.local/bin:$PATH"
        echo -e "${YELLOW}⏳ 已加载到当前 shell${NC}"
    elif [ -f "$HOME/.zshrc" ]; then
        echo 'export PATH="$HOME/.local/bin:$PATH"' >> "$HOME/.zshrc"
        echo -e "${GREEN}✅ 已添加到 ~/.zshrc${NC}"
        export PATH="$HOME/.local/bin:$PATH"
        echo -e "${YELLOW}⏳ 已加载到当前 shell${NC}"
    else
        echo -e "${YELLOW}⚠️  未找到 .bashrc 或 .zshrc，请手动添加：${NC}"
        echo 'export PATH="$HOME/.local/bin:$PATH"'
        return 1
    fi
}

# 安装
install_gpk() {
    echo -e "${YELLOW}📦 正在安装 GPK...${NC}"
    
    # 1. 创建安装目录
    mkdir -p "$INSTALL_DIR"
    
    # 2. 复制所有必要文件到安装目录
    cp "$BUILD_DIR/$BINARY" "$INSTALL_DIR/"
    chmod +x "$INSTALL_DIR/$BINARY"
    
    # 3. 创建符号链接到 ~/.local/bin
    mkdir -p ~/.local/bin
    ln -sf "$INSTALL_DIR/$BINARY" "$BIN_LINK"
    
    # 4. 添加到 PATH（带完整验证）
    add_to_path
    
    echo -e "${GREEN}✅ 安装完成！${NC}"
    echo ""
    echo -e "  安装位置: ${YELLOW}$INSTALL_DIR${NC}"
    echo -e "  命令入口: ${YELLOW}GPK${NC}"
    echo ""
    echo -e "执行 ${GREEN}GPK${NC} 即可使用"
}

# 卸载
uninstall_gpk() {
    echo -e "${YELLOW}🗑️  正在卸载 GPK...${NC}"
    
    if [ -f "$BIN_LINK" ] || [ -L "$BIN_LINK" ]; then
        rm -f "$BIN_LINK"
        echo -e "${GREEN}✅ 已删除命令链接: $BIN_LINK${NC}"
    fi
    
    if [ -d "$INSTALL_DIR" ]; then
        rm -rf "$INSTALL_DIR"
        echo -e "${GREEN}✅ 已删除所有文件: $INSTALL_DIR${NC}"
    else
        echo -e "${YELLOW}⚠️  未找到安装目录${NC}"
    fi
    
    echo -e "${GREEN}✅ 卸载完成！${NC}"
}

# 主流程
main() {
    echo -e "${GREEN}╔═══════════════════════════╗${NC}"
    echo -e "${GREEN}║     GPK 安装/卸载工具     ║${NC}"
    echo -e "${GREEN}╚═══════════════════════════╝${NC}"
    echo ""

    # 检测是否已安装
    if check_installed; then
        echo -e "${YELLOW}🔍 检测到 GPK 已安装${NC}"
        echo -e "  安装位置: $INSTALL_DIR"
        echo -e ""
        echo -e "  1. 重新安装 (r)"
        echo -e "  2. 卸载 (u)"
        echo -e "  3. 取消 (其他)"
        echo ""
        read -p "请选择 (r/u): " choice
        
        case $choice in
            r|R)
                echo -e "${YELLOW}🔄 重新安装...${NC}"
                uninstall_gpk
                ;;
            u|U)
                uninstall_gpk
                exit 0
                ;;
            *)
                echo -e "${YELLOW}❌ 已取消${NC}"
                exit 0
                ;;
        esac
    fi

    # 检查 build/GPK 是否存在
    if [ ! -f "$BUILD_DIR/$BINARY" ]; then
        build_gpk
    fi

    # 询问是否安装
    echo ""
    read -p "是否安装 GPK 到当前用户? (y/n): " confirm
    
    case $confirm in
        y|Y)
            install_gpk
            ;;
        n|N)
            echo -e "${YELLOW}❌ 已取消安装${NC}"
            exit 0
            ;;
        *)
            echo -e "${RED}❌ 无效输入，已退出${NC}"
            exit 1
            ;;
    esac
}

main

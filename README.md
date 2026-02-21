# ZeroAI - OpenClaw Windows 客户端

## 📋 项目简介
ZeroAI 是一个基于 llama.cpp 的本地大模型推理客户端，提供现代化的Web界面和零配置开箱即用体验。

## ✨ 特性
- 🚀 **零配置开箱即用** - 安装即用，无需复杂配置
- 🎨 **现代化UI** - 基于CEF的Web界面，美观易用
- 💻 **纯本地推理** - 所有计算均在本地完成，保护隐私
- 📦 **模型管理器** - 轻松下载、切换和管理本地模型
- ⚡ **GPU/CPU混合加速** - 自动选择最优推理后端
- 📱 **响应式设计** - 支持不同窗口大小

## 🛠️ 技术栈
- **C++17/20** - 核心逻辑
- **CEF** - Chromium Embedded Framework，Web界面容器
- **llama.cpp** - 本地大模型推理引擎
- **WiX Toolset** - MSI安装包制作
- **HTML/CSS/JavaScript** - 用户界面

## 📁 目录结构

ZeroAI/
├── src/ # 源代码
│ ├── core/ # 核心功能
│ │ ├── llm/ # llama.cpp封装
│ │ ├── config/ # 配置管理
│ │ └── network/ # 网络通信
│ ├── gui/ # GUI层
│ │ ├── cef/ # CEF封装
│ │ └── web/ # Web界面资源
│ └── main.cpp # 程序入口
├── installer/ # 安装包配置
├── docs/ # 文档
├── resources/ # 资源文件
├── third_party/ # 第三方库
└── CMakeLists.txt # CMake配置

text

## 🔧 构建指南

### 前置要求
- Visual Studio 2019/2022
- CMake 3.15+
- WiX Toolset 3.11+ (可选，用于生成MSI)

### 构建步骤
```bash
mkdir build
cd build
cmake .. -G "Visual Studio 17 2022" -A x64
cmake --build . --config Release
生成安装包
bash
cmake --build . --config Release --target package
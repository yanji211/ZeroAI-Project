# ZeroAI - OpenClaw Windows 客户端项目状态文档

## 📋 项目概述
**项目名称**：ZeroAI (OpenClaw Windows客户端)  
**当前版本**：v1.0.0  
**最后更新**：2024-03-XX  
**项目路径**：D:\ZeroAI-Project

## 🏗️ 当前架构实现

### 已完成组件 ✅
1. **项目框架搭建**
   - CMake构建系统配置完成
   - 基础目录结构建立
   - 可编译通过的框架代码

2. **核心依赖集成**
   - ✅ llama.cpp - 本地推理引擎（已检测通过）
   - ✅ CEF - Chromium嵌入式框架（已检测通过）
   - ✅ WiX Toolset - MSI安装包制作（待集成）

3. **基础运行环境**
   - ZeroAI v1.0 可执行文件编译成功
   - 环境检测功能正常
   - ESC退出功能正常

### 待开发组件 🔧
1. **GUI Layer (CEF + Web)**
   - [ ] HTML/CSS/JS界面框架搭建
   - [ ] 模型管理器界面
   - [ ] 聊天对话界面
   - [ ] 设置向导界面
   - [ ] CEF与C++交互Bridge

2. **Core Layer (C++)**
   - [ ] llama.cpp推理引擎封装
   - [ ] 配置管理器实现
   - [ ] 飞书客户端WebSocket集成（二期）
   - [ ] 模型下载/管理模块

3. **Installer**
   - [ ] WiX安装脚本编写
   - [ ] MSI安装包构建
   - [ ] 安装向导界面定制

## 📁 目录结构


D:\ZeroAI-Project
├── build/ # 构建输出目录
│ ├── Release/ # Release版本输出
│ └── Debug/ # Debug版本输出
├── src/ # 源代码
│ ├── core/ # 核心层
│ │ ├── llm/ # llama.cpp封装
│ │ ├── config/ # 配置管理
│ │ └── network/ # 网络通信
│ ├── gui/ # GUI层
│ │ ├── cef/ # CEF封装
│ │ └── web/ # Web资源
│ └── main.cpp # 主入口
├── resources/ # 资源文件
├── installer/ # WiX安装包配置
├── docs/ # 文档
├── third_party/ # 第三方库
└── CMakeLists.txt # 主CMake配置



## 🎯 近期开发计划（优先级排序）

### Phase 1: GUI基础框架建设（当前阶段）
1. **Web界面原型开发**（2-3天）
   - 设计HTML布局框架
   - 实现模型管理卡片视图
   - 实现聊天界面布局
   - 实现设置向导步骤条

2. **CEF集成与通信**（2-3天）
   - CEF初始化与窗口嵌入
   - JavaScript <-> C++ Bridge实现
   - 本地资源加载机制

3. **基础功能联调**（2天）
   - 模型加载/卸载流程
   - 聊天消息收发
   - 配置保存/加载

### Phase 2: llama.cpp深度集成
1. **推理引擎封装**（2-3天）
   - 模型加载接口
   - 流式生成接口  
   - 并发请求管理

2. **模型管理器**（2天）
   - 本地模型扫描
   - HuggingFace下载集成
   - 模型格式转换

### Phase 3: 安装包制作
1. **WiX脚本开发**（2天）
   - 文件打包
   - 快捷方式创建
   - 环境依赖检测

2. **安装界面定制**（1天）
   - 向导式安装流程
   - 安装选项配置

## 🔧 技术实现细节

### CEF与Web通信方案
```cpp
// C++侧暴露给JS的接口
class ModelManagerBridge {
public:
    void loadModel(std::string modelPath);
    void unloadModel();
    std::vector<ModelInfo> listModels();
    void sendMessage(std::string message);
};

// JavaScript调用示例
window.cefQuery({
    request: 'loadModel',
    onSuccess: function(response) { ... },
    onFailure: function(error_code, error_message) { ... }
});


📝 开发规范
代码风格：Google C++ Style

提交规范：feat/fix/docs/style/refactor前缀

分支策略：main为主干，feature/*开发分支

状态：🟢 项目框架已搭建，进入GUI开发阶段
当前负责人：yanji211
下一里程碑：可运行的Web界面原型


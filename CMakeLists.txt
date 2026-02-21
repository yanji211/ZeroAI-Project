cmake_minimum_required(VERSION 3.15)
project(ZeroAI VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)

# 先查找 Threads 库
find_package(Threads REQUIRED)

# 直接设置 CEF 路径
set(CEF_ROOT "${CMAKE_SOURCE_DIR}/third_party/cef")
set(CEF_INCLUDE_DIR ${CEF_ROOT})
set(CEF_RESOURCES_DIR ${CEF_ROOT}/Resources)
set(CEF_BINARY_DIR ${CEF_ROOT}/Release)
set(CEF_LIBRARY_DIR ${CEF_ROOT}/Release)
set(CEF_WRAPPER_LIB_PATH "${CEF_ROOT}/libcef_dll_wrapper/Release/libcef_dll_wrapper.lib")

# llama.cpp 路径 - 根据实际找到的库文件位置更新
set(LLAMA_ROOT "D:/llama.cpp")
set(LLAMA_BUILD_DIR "${LLAMA_ROOT}/build")
set(LLAMA_LIB_DIR "${LLAMA_BUILD_DIR}/src/Release")
set(COMMON_LIB_DIR "${LLAMA_BUILD_DIR}/common/Release")
set(GGML_LIB_DIR "${LLAMA_BUILD_DIR}/ggml/src/Release")

# 打印路径以便调试
message(STATUS "CEF_LIBRARY_DIR: ${CEF_LIBRARY_DIR}")
message(STATUS "CEF_WRAPPER_LIB_PATH: ${CEF_WRAPPER_LIB_PATH}")
message(STATUS "LLAMA_LIB_DIR: ${LLAMA_LIB_DIR}")
message(STATUS "COMMON_LIB_DIR: ${COMMON_LIB_DIR}")
message(STATUS "GGML_LIB_DIR: ${GGML_LIB_DIR}")

# WiX 路径 - 使用新版 wix.exe
set(WIX_EXECUTABLE "${CMAKE_SOURCE_DIR}/wix.exe")

# 包含目录
include_directories(
    ${CMAKE_SOURCE_DIR}/include
    ${CMAKE_SOURCE_DIR}/src
    ${CEF_INCLUDE_DIR}
    ${CEF_INCLUDE_DIR}/include
    ${LLAMA_ROOT}
    ${LLAMA_ROOT}/common
    ${LLAMA_ROOT}/ggml/include
)

# 源文件
set(SOURCES
    src/main.cpp
    src/app/Application.cpp
    src/core/llama/LlamaService.cpp
    src/core/feishu/FeishuClient.cpp
    src/core/config/ConfigManager.cpp
    src/utils/Logger.cpp
)

# 创建可执行文件
add_executable(${PROJECT_NAME} WIN32 ${SOURCES})

# 查找 CEF 库文件
set(CEF_LIB_FOUND FALSE)
set(CEF_WRAPPER_LIB_FOUND FALSE)

# 检查 CEF 主库
if(EXISTS ${CEF_LIBRARY_DIR}/libcef.lib)
    set(CEF_LIB_FOUND TRUE)
    message(STATUS "Found CEF library: ${CEF_LIBRARY_DIR}/libcef.lib")
else()
    message(WARNING "CEF library not found at: ${CEF_LIBRARY_DIR}/libcef.lib")
endif()

# 检查 CEF wrapper 库
if(EXISTS ${CEF_WRAPPER_LIB_PATH})
    set(CEF_WRAPPER_LIB_FOUND TRUE)
    message(STATUS "Found CEF wrapper library: ${CEF_WRAPPER_LIB_PATH}")
else()
    message(WARNING "CEF wrapper library not found at: ${CEF_WRAPPER_LIB_PATH}")
endif()

# 如果找到 CEF 库，则链接
if(CEF_LIB_FOUND)
    target_link_libraries(${PROJECT_NAME} PRIVATE 
        "${CEF_LIBRARY_DIR}/libcef.lib"
    )
    
    if(CEF_WRAPPER_LIB_FOUND)
        target_link_libraries(${PROJECT_NAME} PRIVATE 
            "${CEF_WRAPPER_LIB_PATH}"
        )
    endif()
    
    # 复制 CEF 资源文件
    if(EXISTS ${CEF_RESOURCES_DIR})
        add_custom_command(TARGET ${PROJECT_NAME} POST_BUILD
            COMMAND ${CMAKE_COMMAND} -E copy_directory
                ${CEF_RESOURCES_DIR}
                ${CMAKE_RUNTIME_OUTPUT_DIRECTORY}/$<CONFIG>/Resources
            COMMENT "Copying CEF resources..."
        )
    endif()
    
    # 复制 CEF 二进制文件
    if(EXISTS ${CEF_BINARY_DIR}/libcef.dll)
        add_custom_command(TARGET ${PROJECT_NAME} POST_BUILD
            COMMAND ${CMAKE_COMMAND} -E copy
                ${CEF_BINARY_DIR}/libcef.dll
                ${CMAKE_RUNTIME_OUTPUT_DIRECTORY}/$<CONFIG>/
            COMMENT "Copying libcef.dll..."
        )
    endif()
    
    # 复制其他 CEF DLL 文件
    foreach(CEF_DLL IN ITEMS chrome_elf.dll d3dcompiler_47.dll libEGL.dll libGLESv2.dll vk_swiftshader.dll vulkan-1.dll dxcompiler.dll dxil.dll)
        if(EXISTS ${CEF_BINARY_DIR}/${CEF_DLL})
            add_custom_command(TARGET ${PROJECT_NAME} POST_BUILD
                COMMAND ${CMAKE_COMMAND} -E copy
                    ${CEF_BINARY_DIR}/${CEF_DLL}
                    ${CMAKE_RUNTIME_OUTPUT_DIRECTORY}/$<CONFIG>/
                COMMENT "Copying ${CEF_DLL}..."
            )
        endif()
    endforeach()
    
    # 复制 vk_swiftshader_icd.json
    if(EXISTS ${CEF_BINARY_DIR}/vk_swiftshader_icd.json)
        add_custom_command(TARGET ${PROJECT_NAME} POST_BUILD
            COMMAND ${CMAKE_COMMAND} -E copy
                ${CEF_BINARY_DIR}/vk_swiftshader_icd.json
                ${CMAKE_RUNTIME_OUTPUT_DIRECTORY}/$<CONFIG>/
            COMMENT "Copying vk_swiftshader_icd.json..."
        )
    endif()
    
    # 复制 v8_context_snapshot.bin
    if(EXISTS ${CEF_BINARY_DIR}/v8_context_snapshot.bin)
        add_custom_command(TARGET ${PROJECT_NAME} POST_BUILD
            COMMAND ${CMAKE_COMMAND} -E copy
                ${CEF_BINARY_DIR}/v8_context_snapshot.bin
                ${CMAKE_RUNTIME_OUTPUT_DIRECTORY}/$<CONFIG>/
            COMMENT "Copying v8_context_snapshot.bin..."
        )
    endif()
    
else()
    message(WARNING "CEF libraries not found. Please build CEF wrapper first.")
endif()

# 链接 llama.cpp 库
set(LLAMA_LIB_FOUND FALSE)

# 检查并链接 llama.lib
if(EXISTS ${LLAMA_LIB_DIR}/llama.lib)
    set(LLAMA_LIB_FOUND TRUE)
    message(STATUS "Found llama.lib: ${LLAMA_LIB_DIR}/llama.lib")
    target_link_libraries(${PROJECT_NAME} PRIVATE "${LLAMA_LIB_DIR}/llama.lib")
else()
    message(WARNING "llama.lib not found at: ${LLAMA_LIB_DIR}/llama.lib")
endif()

# 检查并链接 common.lib
if(EXISTS ${COMMON_LIB_DIR}/common.lib)
    message(STATUS "Found common.lib: ${COMMON_LIB_DIR}/common.lib")
    target_link_libraries(${PROJECT_NAME} PRIVATE "${COMMON_LIB_DIR}/common.lib")
else()
    message(WARNING "common.lib not found at: ${COMMON_LIB_DIR}/common.lib")
endif()

# 检查并链接 ggml.lib
if(EXISTS ${GGML_LIB_DIR}/ggml.lib)
    message(STATUS "Found ggml.lib: ${GGML_LIB_DIR}/ggml.lib")
    target_link_libraries(${PROJECT_NAME} PRIVATE "${GGML_LIB_DIR}/ggml.lib")
else()
    message(WARNING "ggml.lib not found at: ${GGML_LIB_DIR}/ggml.lib")
endif()

# 链接系统库
target_link_libraries(${PROJECT_NAME} PRIVATE 
    Threads::Threads
    ws2_32
    bcrypt
    dbghelp
    version
    winmm
    imm32
    comctl32
    rpcrt4
    shlwapi
)

# 设置编译器选项
if(MSVC)
    target_compile_options(${PROJECT_NAME} PRIVATE 
        $<$<CONFIG:Release>:/MT>
        $<$<CONFIG:Debug>:/MTd>
        /wd4244
        /wd4267
        /wd4996
        /wd4311
        /wd4302
        /wd4018
        /wd4100
        /wd4127
        /wd4324
        /wd4481
        /wd4512
        /wd4701
        /wd4702
        /wd4068
        /utf-8
    )
    
    target_compile_definitions(${PROJECT_NAME} PRIVATE
        NOMINMAX
        WIN32_LEAN_AND_MEAN
        _CRT_SECURE_NO_WARNINGS
        UNICODE
        _UNICODE
        WINVER=0x0A00
        _WIN32_WINNT=0x0A00
        PSAPI_VERSION=2
    )
endif()

# 复制Web资源到输出目录
add_custom_command(TARGET ${PROJECT_NAME} POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory
        ${CMAKE_SOURCE_DIR}/src/gui/web
        $<TARGET_FILE_DIR:${PROJECT_NAME}>/web
    COMMENT "Copying web resources..."
)

install(TARGETS ${PROJECT_NAME} RUNTIME DESTINATION bin)

install(DIRECTORY ${CMAKE_SOURCE_DIR}/src/gui/web/
    DESTINATION web
    PATTERN "*.html"
    PATTERN "*.css"
    PATTERN "*.js"
    PATTERN "*.png"
)

# WiX安装包配置
if(WIN32 AND EXISTS ${WIX_EXECUTABLE})
    message(STATUS "Found WiX executable: ${WIX_EXECUTABLE}")
    
    add_custom_target(generate_msi
        COMMAND ${WIX_EXECUTABLE} build 
            -out "${CMAKE_BINARY_DIR}/ZeroAI-${PROJECT_VERSION}.msi"
            -arch x64
            -src "${CMAKE_RUNTIME_OUTPUT_DIRECTORY}/Release/"
            -name "ZeroAI"
            -version "${PROJECT_VERSION}"
            -manufacturer "OpenClaw"
            -description "ZeroAI Local LLM Client"
        COMMENT "Building MSI installer with WiX v4..."
        VERBATIM
    )
    
    message(STATUS "WiX v4 found, MSI package generation enabled")
else()
    message(STATUS "WiX executable not found at ${WIX_EXECUTABLE}, MSI package generation disabled")
endif()

message(STATUS "========================================")
message(STATUS "ZeroAI v${PROJECT_VERSION} Configuration")
message(STATUS "========================================")
message(STATUS "Build type: ${CMAKE_BUILD_TYPE}")
message(STATUS "CEF: ${CEF_ROOT}")
message(STATUS "  - Main library: ${CEF_LIB_FOUND}")
message(STATUS "  - Wrapper library: ${CEF_WRAPPER_LIB_FOUND}")
message(STATUS "llama.cpp libraries:")
message(STATUS "  - llama.lib: ${LLAMA_LIB_DIR}/llama.lib")
message(STATUS "  - common.lib: ${COMMON_LIB_DIR}/common.lib")
message(STATUS "  - ggml.lib: ${GGML_LIB_DIR}/ggml.lib")
message(STATUS "WiX: ${WIX_EXECUTABLE}")
message(STATUS "Output dir: ${CMAKE_RUNTIME_OUTPUT_DIRECTORY}")
message(STATUS "========================================")
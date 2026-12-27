# DesktopPet — C++ 跨平台桌面宠物（Qt 6）

透明无边框、始终置顶的桌面宠物窗口，定时器驱动待机动画，支持鼠标拖动，
预留了 `PetInteractions` 交互接口（单击 / 双击 / 放下 / 心跳）。

## 项目结构

```
desktop-pet/
├── CMakeLists.txt      # 构建配置（Qt6 Widgets）
├── README.md
└── src/
    ├── main.cpp        # 入口
    ├── pet.h           # PetInteractions 接口 + PetWindow 窗口声明
    └── pet.cpp         # 窗口实现：透明/置顶/动画/拖动/交互
```

## 依赖

- C++17 编译器（GCC 9+ / Clang 10+ / MSVC 2019+）
- CMake ≥ 3.16
- Qt 6（Widgets 模块，任意 6.x 版本）

## 编译与运行

通用方式（三平台一致）：

```
cmake -B build -S . -DCMAKE_BUILD_TYPE=Release
cmake --build build -j
./build/desktop-pet        # Windows 下为 build\Release\desktop-pet.exe
```

### Linux (Debian/Ubuntu)
```
sudo apt install qt6-base-dev cmake g++
cmake -B build -S . && cmake --build build -j
```

### Windows
- 装 Qt（qt.online 安装器勾选 Qt 6.x + MinGW 或 MSVC）与 CMake。
- MinGW：`cmake -B build -S . -G "MinGW Makefiles" && cmake --build build`
- MSVC：在 "x64 Native Tools Command Prompt" 里直接跑上面的通用命令。
- 运行前需要 Qt 的 DLL 在 PATH 里（MinGW 用 `windeployqt build\Release\desktop-pet.exe` 一键收集，打包发布也用它）。

### macOS
```
brew install qt cmake
cmake -B build -S . -DCMAKE_PREFIX_PATH=$(brew --prefix qt6) && cmake --build build -j
./build/desktop-pet.app/Contents/MacOS/desktop-pet
```

## 平台渲染差异

核心逻辑（透明/置顶/动画/拖动）三平台一套代码，Qt 已封装。注意点：

| 平台 | 说明 |
|---|---|
| Windows | `WA_TranslucentBackground` + `FramelessWindowHint` 原生支持最好；置顶用 Win32 WS_EX_TOPMOST，Qt 自动处理。无边框窗口拖动已由本程序自行实现（不依赖系统标题栏），无差异。 |
| macOS | 同样原生支持；如需"隐藏到 Dock 外"可再加 `Qt::SplashScreen`。打包时把精灵图放进 .app 的 Resources。 |
| Linux | Wayland 下 `WindowStaysOnTopHint` 受合成器限制（GNOME 默认不允许第三方置顶），透明需要合成器开启；X11 下完全正常。若目标是 Linux 用户，建议在 XWayland 下运行或接受 Wayland 降级。 |

## 扩展交互

`src/pet.h` 中的 `PetInteractions` 是预留接口，`PetWindow` 已实现它：

```cpp
void onClicked();                        // 单击（已示例：原地小跳）
void onDoubleClicked();                  // 双击
void onDropped(const QPoint &newPos);    // 拖动放下
void onTick(int frame);                  // 动画心跳（随机走动/眨眼在这里做）
```

在 `pet.cpp` 对应函数里加逻辑即可，动画与拖动代码无需改动。
换成真实形象：把 PNG 序列帧传给 `loadFrames()`，或改 `drawFrame()` 内置绘制。

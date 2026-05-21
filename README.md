# WindowShield

WindowShield 是一款基于 Qt5 的 Windows 护眼工具，面向多显示器用户。它的核心目标是：**一次设置，所有显示器同步护眼**。

第一版不做复杂的逐屏调节，也不引入过多模式。用户只需要控制总开关、白天/夜间模式和一个护眼强度滑块。

## 界面预览

### 白天模式

![WindowShield 白天模式](docs/images/light.png)

### 夜间模式

![WindowShield 夜间模式](docs/images/dark.png)

## 当前功能

- 护眼总开关
- 白天 / 夜间模式切换
- 白天模式使用白色主题
- 夜间模式使用黑色主题
- 一个全局护眼强度滑块
- 自动同步应用到所有检测到的显示器
- 显示当前保护的显示器数量
- 开机启动
- 启动后最小化到托盘
- 系统托盘菜单
- 配置持久化

## 设计原则

- 默认所有显示器同步调节，不让用户逐个配置显示器。
- 主界面只保留高频操作，降低使用负担。
- 模式只保留白天和夜间，避免模式过多造成选择成本。
- 使用深浅两套主题，让界面状态和当前护眼模式保持一致。
- 多显示器能力放在后台自动完成。

## 技术说明

当前版本使用 Qt5 Widgets 实现界面和托盘能力。

护眼效果目前采用透明置顶覆盖层实现，对所有屏幕同步应用暖色和亮度降低效果。该方案适合第一版验证交互和 UI；后续可以继续扩展硬件亮度调节、DDC/CI 或更底层的色彩控制。

## 构建环境

当前已验证的构建环境：

- Windows
- Qt 5.13.2
- Visual Studio 2022 MSVC 工具链
- CMake
- 32 位 Qt 路径：`D:\Qt5.13.2\5.13.2\msvc2017`

## 32 位构建

```powershell
cmake -S . -B build-win32 -A Win32 -DCMAKE_PREFIX_PATH=D:\Qt5.13.2\5.13.2\msvc2017
cmake --build build-win32 --config Release
D:\Qt5.13.2\5.13.2\msvc2017\bin\windeployqt.exe build-win32\Release\WindowShield.exe
```

构建产物：

```text
build-win32\Release\WindowShield.exe
```

## 项目结构

```text
WindowShield
├─ src
│  ├─ main.cpp
│  ├─ MainWindow.h / MainWindow.cpp
│  ├─ EyeProtectionController.h / EyeProtectionController.cpp
│  └─ StartupManager.h / StartupManager.cpp
├─ docs
│  └─ images
│     ├─ light.png
│     └─ dark.png
├─ CMakeLists.txt
└─ README.md
```

## 后续方向

- 识别显示器编号
- 自动时间计划
- 临时暂停护眼
- 显示器微调
- 全屏应用自动处理
- DDC/CI 硬件亮度调节

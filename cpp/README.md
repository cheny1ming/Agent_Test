# 像素机甲对战 - Pixel Mech Battle

使用 C++ 和 SDL2 开发的像素风格机甲对战游戏。

## 游戏功能

- 双玩家本地对战
- 机甲移动、跳跃、攻击、防御
- 血量系统和胜负判定
- 像素风格视觉效果和动画

## 操作控制

### 玩家1（蓝色机甲）
- **A / D** - 左右移动
- **W** - 跳跃
- **S** - 防御
- **空格** - 攻击

### 玩家2（红色机甲）
- **← / →** - 左右移动
- **↑** - 跳跃
- **↓** - 防御
- **回车** - 攻击

### 通用
- **R** - 重新开始游戏

## 依赖项

在编译之前，需要安装以下库：

### macOS
```bash
brew install sdl2 sdl2_ttf
```

### Linux (Ubuntu/Debian)
```bash
sudo apt-get install libsdl2-dev libsdl2-ttf-dev
```

### Windows
下载并安装 SDL2 和 SDL2_ttf 开发库。

## 编译方式

### 方式1: 使用 Makefile
```bash
cd cpp
make
./pixel_mech_battle
```

### 方式2: 使用 CMake
```bash
cd cpp
mkdir build && cd build
cmake ..
make
./pixel_mech_battle
```

## 清理项目
```bash
make clean
```

## 技术栈
- C++11
- SDL2 (Simple DirectMedia Layer)
- SDL2_ttf (TrueType Font Rendering)

## 项目结构
```
cpp/
├── src/
│   ├── main.cpp      # 主游戏逻辑
│   ├── Mech.h        # 机甲类头文件
│   └── Mech.cpp      # 机甲类实现
├── CMakeLists.txt    # CMake 构建文件
├── Makefile          # Make 构建文件
└── README.md         # 项目说明
```

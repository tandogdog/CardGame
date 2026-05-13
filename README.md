# CardGame

纸牌程序设计【需求一】v2 的 cocos2d-x 3.17 实现版本。

## 项目说明

本项目实现了测试题要求的 3 个核心功能：

1. 点击手牌区顶部牌，顶部牌通过 `MoveTo` 动画移动到当前顶部牌位置并完成替换。
2. 点击桌面可匹配牌，若与当前顶部牌点数差为 1，则通过 `MoveTo` 动画移动到顶部牌位置并完成替换。
3. 点击 `UNDO` 按钮，按操作顺序进行反向回退，直到无回退记录。

当前版本重点完成了：

- 基础卡牌点击交互
- 桌面牌翻开和匹配逻辑
- 回退功能
- 可运行的视觉表现
- 基本模块拆分

## 运行环境

- Windows
- Visual Studio 2019 或 2022
- CMake
- cocos2d-x 3.17

## 工程结构

```text
CardGame/
├── Classes/
│   ├── AppDelegate.*        # 应用入口
│   ├── CardGameScene.*      # 场景、交互逻辑、界面布局
│   ├── CardSprite.*         # 单张卡牌视图表现
│   ├── CardModel.h          # 卡牌数据定义
│   ├── UndoManager.*        # 回退快照管理
│   └── GameConfig.h         # 分辨率、卡牌尺寸等常量
├── Resources/               # 数字、花色、卡面资源
├── proj.win32/              # Windows 平台工程入口
├── CMakeLists.txt
├── build.bat
├── 设计说明.md
└── 分析报告.md
```

## 编译运行

本仓库不包含完整的 `cocos2d-x` 引擎源码。

编译前请先准备本地 cocos2d-x 3.17 环境，并在构建时传入 `COCOS2DX_ROOT`。

当前可执行文件位置：

```text
build\bin\CardGame\Release\CardGame.exe
```

如需重新编译：

```powershell
cmake -S D:\C++\CardGame -B D:\C++\CardGame\build -DCOCOS2DX_ROOT="D:\Program Files\cocos2d-x-3.17" -G "Visual Studio 16 2019" -A Win32
cmake --build D:\C++\CardGame\build --config Release --target CardGame
```

也可以直接执行：

```powershell
build.bat
```

## 操作说明

- 点击手牌区顶部牌：执行需求 1 的替换动画
- 点击桌面翻开牌：若可匹配则执行需求 2
- 点击 `UNDO`：回退上一步
- 点击 `RESTART`：回到初始演示局面

## 需求完成情况

### 需求1：手牌区翻牌替换

![image-20260513200514475](C:\Users\tando\AppData\Roaming\Typora\typora-user-images\image-20260513200514475.png)

已完成。

- 手牌区顶部牌可点击
- 点击后执行简单 `MoveTo`
- 到达顶部牌位置后完成替换

### 需求2：桌面牌和手牌区顶部牌匹配

![image-20260513200310436](C:\Users\tando\AppData\Roaming\Typora\typora-user-images\image-20260513200310436.png)

已完成。

- 仅桌面区翻开的牌可点击
- 匹配规则为点数差 1
- 不限制花色
- 匹配成功后执行 `MoveTo` 替换顶部牌

### 需求3：回退功能

![image-20260513200621433](C:\Users\tando\AppData\Roaming\Typora\typora-user-images\image-20260513200621433.png)

已完成。

- 每次有效操作前保存状态
- 支持连续多次回退
- 回退时执行反向平移动画
- 无记录时提示不可回退

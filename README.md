# STM32 + FreeRTOS Dijkstra Visualizer

> An educational embedded system that makes the intermediate states of a
> shortest-path algorithm visible on a 128×64 OLED.

**Author:** JerryLiu  
**Target:** STM32F103C8T6 · FreeRTOS V10.3.0 · Keil MDK · SSD1306-compatible OLED

[中文说明](#中文说明) · [English](#english) · [Architecture](docs/ARCHITECTURE.md) · [Test guide](TESTING.md)

## 中文说明

### 项目背景

在C++与算法教学中，学生通常能看到代码的输入与输出，却很难观察
Dijkstra算法在每一步如何选择节点、更新候选集合并回溯最终路径。本项目将
算法状态转换为可视化事件，通过FreeRTOS消息队列发送到OLED显示任务，使
抽象执行过程可以被逐步观察。

这个项目最初用于验证“算法过程可视化”的教学产品思路，也作为我从算法教学
向嵌入式系统学习迁移的个人作品。

### 演示视频

[![点击查看41秒实机演示](media/demo-preview.jpg)](media/demo.mp4)

> 如果GitHub页面无法直接播放，请下载 `media/demo.mp4`。视频已经为网页展示
> 重新压缩，D盘原始视频未被修改。

### 核心功能

- 8×8迷宫上的最短路径演示；
- PC13按键启动算法；
- FreeRTOS三任务架构：输入、算法计算、OLED显示；
- 二值信号量触发计算，消息队列传递64字节状态快照；
- 四类状态编码：墙、当前节点、已发现/已访问节点、最终路径；
- 使用固定容量数组保存节点和开放列表，避免算法内部动态分配；
- OLED软件I²C驱动，使用图形函数绘制迷宫状态。

### 系统流程

```mermaid
flowchart LR
    K[PC13按键] --> I[InputTask]
    I -->|二值信号量| A[AlgorithmTask]
    A --> D[Dijkstra求解]
    D -->|回调快照| Q[FreeRTOS消息队列]
    Q --> V[DisplayTask]
    V --> O[128×64 OLED]
```

详细设计见 [系统架构说明](docs/ARCHITECTURE.md)。

### 状态显示

| 算法状态 | OLED表示 |
| --- | --- |
| 障碍 | 实心方块 |
| 当前处理节点 | 空心矩形 |
| 已发现或已访问节点 | 中心圆点 |
| 最终最短路径 | `*` |

### 硬件连接

| 模块 | STM32引脚 |
| --- | --- |
| OLED SCL | PB6 |
| OLED SDA | PB7 |
| 按键 | PC13，低电平有效 |

### 编译与运行

1. 使用Keil MDK打开 `Project/MyPrj.uvprojx`；
2. 选择STM32F103C8T6目标并编译；
3. 烧录固件，按照上表连接OLED；
4. 上电后确认屏幕显示 `Dijkstra Demo`；
5. 按下PC13按键，观察节点探索与最终路径。

完整测试步骤见 [TESTING.md](TESTING.md)。

### 主机侧算法测试

`ALGORITHM/dijkstra.c`不依赖FreeRTOS，可以在Windows/Linux主机上单独编译测试：

```sh
gcc -std=c99 -Wall -Wextra -Werror -I ALGORITHM \
  tests/test_dijkstra.c ALGORITHM/dijkstra.c -o tests/test_dijkstra
./tests/test_dijkstra
```

当前测试覆盖原始迷宫、无路径和起终点相同三种情况。

### 我在项目中完成的部分

- Dijkstra迷宫求解与固定容量开放列表；
- 算法状态回调和可视状态编码；
- FreeRTOS输入、计算、显示三任务设计；
- 信号量启动控制与消息队列数据传递；
- OLED迷宫布局、图形状态映射和实机联调；
- 测试说明、架构说明与演示材料。

### 技术取舍与局限

- 当前迷宫所有可通行边权均为1，因此这是Dijkstra的特殊情况，其路径长度与
  BFS一致；下一版可加入不同边权，以更直观展示两者差异。
- 开放列表使用固定数组和线性最小值查找，内存可预测，但时间复杂度不如二叉堆。
- 当前OLED驱动刷新完整帧缓冲；局部刷新属于后续优化方向，尚未宣称完成。
- 当前动画通过任务延时控制节奏，重点是教学展示而非性能基准。

### 目录结构

```text
ALGORITHM/    Dijkstra solver
HARDWARE/     OLED and key drivers
User/         Application tasks and interrupt configuration
freeRTOS/     FreeRTOS Kernel V10.3.0
Libraries/    STM32F10x Standard Peripheral Library and CMSIS
Project/      Keil project file
docs/         Architecture and design notes
media/        Compressed demo media
tests/        Host-side solver tests
```

### 开源与归属

应用层的算法集成、RTOS任务设计和可视化逻辑由JerryLiu为个人求职作品独立完成。
Keil工程底座改编自HongjieTan的
[`STM32F103C8-FreeRTOS-Keil_Prj_tem`](https://github.com/HongjieTan/STM32F103C8-FreeRTOS-Keil_Prj_tem)，
原项目采用LGPL-3.0许可证。FreeRTOS、STM32标准外设库和CMSIS保留各自源码中的
版权与许可声明。详情见 [THIRD_PARTY_NOTICES.md](THIRD_PARTY_NOTICES.md)。

---

## English

### Why this project

Students often see only the input and final output of an algorithm. This project
turns Dijkstra state changes into visualization events and transfers them through
a FreeRTOS queue to an OLED task, making the exploration process observable.

### Highlights

- STM32F103C8T6 + FreeRTOS V10.3.0 + Keil MDK;
- input, solver, and display tasks with explicit priorities;
- binary semaphore for start control;
- queue of 64-byte visualization snapshots;
- fixed-size solver storage for predictable algorithm memory;
- four-state educational rendering on a 128×64 OLED;
- documented architecture, limitations, tests, and third-party attribution.

### Build

Open `Project/MyPrj.uvprojx` in Keil MDK, build for STM32F103C8T6, flash the
board, connect the OLED to PB6/PB7, and press the PC13 key.

See [TESTING.md](TESTING.md) for the hardware test procedure and
[docs/ARCHITECTURE.md](docs/ARCHITECTURE.md) for design details.

The solver is RTOS-independent and includes host-side tests under `tests/`.

### License and attribution

The original application logic was developed by JerryLiu. The base project was
adapted from HongjieTan's LGPL-3.0 STM32F103C8/FreeRTOS Keil template. Third-party
copyright and license notices are retained. See
[THIRD_PARTY_NOTICES.md](THIRD_PARTY_NOTICES.md).

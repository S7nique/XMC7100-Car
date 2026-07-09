# XMC7100 仓储巡视小车下位机

这是一个将 OriginBot/STM32 下位机功能迁移到 Infineon XMC7100 的嵌入式控制项目。XMC7100 负责电机闭环控制、编码器里程计、QMI8658 IMU 采集、状态上报和 UART 协议解析；RDK X3 作为上位机运行 ROS 2、激光雷达、SLAM 与导航。

## 项目特性

- 基于 ModusToolbox 和 `APP_KIT_XMC71_EVK_LITE_V1` BSP。
- 通过 UART 与 RDK X3 通信，兼容 OriginBot 风格帧格式。
- 支持左右轮速度命令、速度反馈、IMU 原始数据、角度占位帧和电池/状态帧。
- 使用编码器反馈和 PID 完成 10 ms 周期的电机闭环控制。
- 支持 QMI8658 加速度计/陀螺仪初始化、在线状态检测和诊断信息。
- 提供 RDK X3 侧 SLAM、导航、雷达和地图保存脚本。

## 目录结构

```text
.
├── main.c                    # 主循环、10 ms 调度、40 ms 状态上报
├── app_motion_control.*       # 电机速度闭环、PWM 输出、速度反馈
├── originbot_platform.*       # XMC7100 平台初始化、UART、编码器、IMU、状态上报
├── protocol.*                 # 上位机命令帧解析
├── imu.*                      # QMI8658 I2C 驱动与诊断
├── pid.*                      # 左右轮 PID 控制
├── Con_uart.* / uart.*        # 串口与 DMA 相关代码
├── rdk_nav_setup/             # RDK X3 ROS 2 启动与调试脚本
├── RDKX3_SLAM_BRINGUP.md      # RDK X3 串口、SLAM、TF 和话题调试说明
├── paper_output/              # 项目报告和配图输出
└── Makefile                   # ModusToolbox 工程入口
```

## 硬件与软件环境

- MCU：Infineon XMC7100，目标板 `APP_KIT_XMC71_EVK_LITE_V1`
- 上位机：RDK X3
- IMU：QMI8658
- 通信：3.3 V TTL UART，8N1，无硬件流控
- 工具链：ModusToolbox 3.1，GCC Arm
- ROS：RDK X3 侧 ROS 2 环境，配合激光雷达和 Cartographer/导航栈

## 构建与烧录

在 ModusToolbox Shell 或已配置工具链路径的终端中执行：

```sh
make build
make program
```

默认构建配置在 `Makefile` 中：

```makefile
TARGET=APP_KIT_XMC71_EVK_LITE_V1
APPNAME=01_stm32toxmc7100
TOOLCHAIN=GCC_ARM
CONFIG=Debug
```

如果使用 Eclipse IDE for ModusToolbox，也可以直接导入工程并通过 Quick Panel 执行 Build、Program 或 Debug。

## UART 协议

帧格式：

```text
0x55, func_id, payload_len, payload..., checksum, 0xBB
```

`checksum` 为 payload 字节累加后的低 8 位。

### RDK X3 到 XMC7100

| 功能 ID | 含义 | payload |
| --- | --- | --- |
| `0x01` | 左右轮速度命令 | `left_dir, left_l, left_h, right_dir, right_l, right_h` |

方向字节 `0x00` 表示负方向，非零表示正方向；速度为 mm/s 的无符号幅值，固件会进行限幅。

### XMC7100 到 RDK X3

| 功能 ID | 含义 | payload |
| --- | --- | --- |
| `0x02` | 左右轮速度反馈 | `left_dir, left_l, left_h, right_dir, right_l, right_h` |
| `0x03` | 加速度计原始值 | `ax_l, ax_h, ay_l, ay_h, az_l, az_h` |
| `0x04` | 陀螺仪原始值 | `gx_l, gx_h, gy_l, gy_h, gz_l, gz_h` |
| `0x05` | 角度帧 | 当前发送 0，占位兼容 |
| `0x06` | 电池/状态帧 | 电量占位与 IMU 在线、地址、WhoAmI、错误码 |

扩展 IMU 诊断帧 `0x0A` 默认关闭。若使用原版 `originbot_base` 驱动，建议保持关闭，避免长调试帧影响上位机帧解析。

## RDK X3 bringup

RDK X3 侧脚本位于 `rdk_nav_setup/`。常用入口：

```sh
./rdk_nav_setup/run_lidar.sh
./rdk_nav_setup/run_base.sh
./rdk_nav_setup/run_slam.sh
./rdk_nav_setup/run_nav.sh
./rdk_nav_setup/save_map.sh
```

更多串口接线、话题检查、TF 链和 SLAM 排障说明见 `RDKX3_SLAM_BRINGUP.md`。

## 调试要点

- 若小车前进/后退方向相反，先检查电机方向字节和编码器符号。
- 若旋转漂移明显，检查 RDK X3 侧陀螺仪 z 轴方向和单位换算。
- 若地图比例不正确，优先核对轮径、编码器计数和速度换算。
- 若 `/tf` 跳变或重复，确保只有一个节点发布 `odom` 变换。

## 许可证

本项目保留上游 Infineon/Cypress 示例工程的 Apache-2.0 许可证声明，详见 `LICENSE` 以及各源码文件头部声明。

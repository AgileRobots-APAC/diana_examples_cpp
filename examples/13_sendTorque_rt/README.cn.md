# 13 SendTorque 实时下发

[English](README.md) | [中文](README.cn.md)

力矩流式下发示例：先调用 `enableTorqueReceiver`，再周期调用 `sendTorque_rt`。默认 dry-run；运行时每 50 ms 向 7 个关节发送一次零力矩，持续 50 秒（共 1000 次），每条命令有效时间 0.05 s，结束后关闭力矩接收器、停止并抱闸。

零力矩表示不额外施加关节力矩，本示例不会做位置保持，机器人可能被外力推动或发生漂移。运行时请确保机器人周围无人和障碍物，并将急停放在手边。本示例要求 7 轴机器人（如 `diana7`）。

普通 Linux 不保证硬实时，不能直接作为生产实时控制器。可修改 `main.cpp` 中的 `torque` 数组来尝试自定义力矩。

```bash
# 默认只校验机器人型号并显示计划，不发送力矩命令
./build/bin/13_sendTorque_rt --model diana7 --ip 192.168.10.75

# 实际执行：持续 50 秒发送零力矩
./build/bin/13_sendTorque_rt --model diana7 --ip 192.168.10.75 --run
```

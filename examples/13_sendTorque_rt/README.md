# 13 SendTorque Realtime

[English](README.md) | [中文](README.cn.md)

Demonstrates the torque streaming interface: `enableTorqueReceiver` followed by periodic `sendTorque_rt` commands. The default is dry-run. During execution, the example sends zero torque on all 7 joints every 50 ms for 50 seconds (1000 commands), each command with a validity time of 0.05 s, then disables the torque receiver, stops, and holds the brake.

Zero torque means no extra joint torque is commanded, so the robot is not position-held by this example and may be moved by external force or drift. Keep people and obstacles clear of the robot and keep the emergency stop within reach. This example requires a 7-DOF robot (e.g. `diana7`).

Standard Linux does not guarantee hard realtime behavior, so this example should not be used directly as a production realtime controller. Replace the `torque` array in `main.cpp` to experiment with your own torque commands.

```bash
# Dry-run: validate the robot model and print the plan, without sending torque commands.
./build/bin/13_sendTorque_rt --model diana7 --ip 192.168.10.75

# Real execution: stream zero torque for 50 seconds.
./build/bin/13_sendTorque_rt --model diana7 --ip 192.168.10.75 --run
```

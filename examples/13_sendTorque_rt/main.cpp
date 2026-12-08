// Copyright (c) 2026 Agile Robots SE
// SPDX-License-Identifier: MIT

#include "example_common.h"

#include <chrono>
#include <iostream>
#include <thread>

using namespace diana_examples;

namespace {

constexpr int kTorqueDof = 7;                 // sendTorque_rt expects 7 joint torques
constexpr int kSendPeriodMilliseconds = 50;
constexpr int kSendDurationSeconds = 50;
constexpr int kSendCycleCount = kSendDurationSeconds * 1000 / kSendPeriodMilliseconds;
constexpr double kTorqueHoldSeconds = 0.05;    // `t` argument of sendTorque_rt, per command

}  // namespace

int main(int argc, char* argv[]) {
    const RobotProfile* profile = nullptr;
    if (!resolveRobotProfile(argc, argv, profile)) return 1;

    const bool run = hasFlag(argc, argv, "--run");
    if (run && !profile) {
        std::cerr << "--run requires --model\n";
        return 2;
    }

    const char* ip = getRobotIp(argc, argv);
    if (!initRobot(ip)) return 3;

    int joint_count = 0;
    if (!detectAndValidateRobot(ip, profile, joint_count)) {
        destroyRobot(ip);
        return 4;
    }
    if (joint_count != kTorqueDof) {
        std::cerr << "This example sends " << kTorqueDof << " joint torques, but the robot has "
                  << joint_count << " joints.\n";
        destroyRobot(ip);
        return 5;
    }

    std::cout << "Torque stream: zero torque on all " << kTorqueDof << " joints, " << kSendCycleCount
              << " commands every " << kSendPeriodMilliseconds << " ms (" << kSendDurationSeconds
              << " s), each valid for " << kTorqueHoldSeconds << " s.\n";
    if (!run) {
        std::cout << "DRY RUN\n";
        destroyRobot(ip);
        return 0;
    }

    const int brake_ret = releaseBrake(ip);
    if (brake_ret < 0) {
        std::cerr << "releaseBrake failed, ret=" << brake_ret << "\n";
        destroyRobot(ip);
        return 6;
    }
    std::this_thread::sleep_for(std::chrono::seconds(2));

    const int enable_ret = enableTorqueReceiver(true, ip);
    if (enable_ret < 0) {
        std::cerr << "enableTorqueReceiver(true) failed, ret=" << enable_ret << "\n";
        stop(ip);
        holdBrake(ip);
        destroyRobot(ip);
        return 7;
    }

    double torque[kTorqueDof] = {0.0};
    int send_ret = 0;
    for (int i = 0; i < kSendCycleCount && send_ret >= 0; ++i) {
        send_ret = sendTorque_rt(torque, kTorqueHoldSeconds, ip);
        std::this_thread::sleep_for(std::chrono::milliseconds(kSendPeriodMilliseconds));
    }
    if (send_ret < 0) std::cerr << "sendTorque_rt failed, ret=" << send_ret << "\n";

    // Always leave torque mode and secure the robot, even after a send failure.
    const int disable_ret = enableTorqueReceiver(false, ip);
    if (disable_ret < 0) {
        std::cerr << "enableTorqueReceiver(false) failed, ret=" << disable_ret << "\n";
    }
    stop(ip);
    holdBrake(ip);
    destroyRobot(ip);
    return (send_ret < 0 || disable_ret < 0) ? 7 : 0;
}

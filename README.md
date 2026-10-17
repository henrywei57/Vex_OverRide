# VEX High Stakes

Robot code for the VEX V5 High Stakes season. C++.

## What's inside

- **Odometry** (`src/odom.cpp`, `include/odometry/`): tracks the robot's position from X and Y encoders and an inertial sensor.
- **PID control** (`src/utility/pid_control.cpp`) for driving and turning.
- **Autonomous routines** (`src/auton.cpp`, `src/auton_functions.cpp`), including intake color sorting that uses an optical sensor.
- **Pneumatics** (`src/pneumatics.cpp`) and button helpers (`src/utility/buttons.cpp`).
- **Driver control** in `src/botcontrol.cpp` and `src/basic_controls.cpp`.

## Build

A makefile-based VEX V5 project. Open it in VS Code with the VEX extension, build, and download to the Brain.

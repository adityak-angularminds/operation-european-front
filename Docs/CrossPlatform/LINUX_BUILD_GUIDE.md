# Linux Build Guide

## 1. Required Environment (Ubuntu 22.04 / 24.04 x86_64)
- **Unreal Engine 5.4 for Linux** (Epic binary release or source build)
- **Clang / LLVM** (matching UE 5.4 bundled Linux toolchain, e.g., `v22_clang-16.0.6-centos7`)
- **Vulkan Runtime & GPU Drivers** (Mesa RADV / NVIDIA proprietary)
- **.NET 6.0/8.0+ SDK**

> [!NOTE]
> The current workspace Linux host has `g++ 15.2.0` and `.NET 10.0.116`, but does **not** have Unreal Engine 5.4 or the UE5 Linux Clang toolchain installed.

## 2. Graphics & Input Configuration
- **RHI:** Vulkan (`SF_VULKAN_SM5` / `SF_VULKAN_SM6`) configured in `Config/Linux/LinuxEngine.ini`.
- **Input:** Keyboard/Mouse + SDL2/evdev gamepads via Enhanced Input.

## 3. Build & Package Commands
```bash
/opt/UnrealEngine/Engine/Build/BatchFiles/RunUAT.sh BuildCookRun \
  -project="/path/to/OperationEuropeanFront/OperationEuropeanFront.uproject" \
  -noP4 -platform=Linux -clientconfig=Shipping -serverconfig=Shipping \
  -cook -allmaps -build -stage -pak -archive \
  -archivedirectory="/path/to/Builds/Linux"
```

# Installation Guide (Development Environment)

## 1. Current Workspace Audit
As of 2026-12-30, the current inspection environment is **Linux x86_64 (Ubuntu)** with `g++ 15.2.0`, `dotnet 10.0.116`, `git`, and `python3 3.14.4`. **Unreal Engine 5, Clang, Visual Studio 2022, and the Windows 10/11 SDK are NOT installed** in this environment.

Because the target platforms are **Windows 10/11 (`Win64`), Linux (`Linux`), and macOS (`Mac`)**, building and packaging each target requires its respective platform SDK/toolchain. See [Docs/CrossPlatform/PLATFORM_DEPENDENCIES.md](file:///home/am-pc-16/Downloads/MOH/OperationEuropeanFront/Docs/CrossPlatform/PLATFORM_DEPENDENCIES.md) for the complete cross-platform toolchain matrix.

## 2. Required Software (Windows 10/11)
1. **Epic Games Launcher & Unreal Engine 5.4**
   - Install **Unreal Engine 5.4.x** via Epic Games Launcher.
   - Ensure **Engine Source**, **Editor symbols for debugging**, and **Target Platforms: Windows** are checked.
2. **Visual Studio 2022** (Community, Professional, or Enterprise)
   - Required workloads:
     - **Desktop development with C++**
     - **Game development with C++**
   - Required individual components:
     - MSVC v143 - VS 2022 C++ x64/x86 build tools (Latest)
     - Windows 11 SDK (10.0.22621.0 or newer) or Windows 10 SDK (10.0.19041.0+)
     - .NET Desktop Runtime / .NET 6.0+ SDK (for UnrealBuildTool)
3. **Git** (with Git LFS recommended for binary `.uasset` / `.umap` files).

## 3. Project Setup Steps
1. Clone or copy the `OperationEuropeanFront/` directory to the Windows workstation.
2. Right-click `OperationEuropeanFront.uproject` → **Generate Visual Studio project files**.
3. Open `OperationEuropeanFront.sln` in Visual Studio 2022.
4. Set configuration to **Development Editor** and platform to **Win64**.
5. Build the `OperationEuropeanFront` target (`Ctrl+Shift+B`), then press `F5` to launch Unreal Editor.

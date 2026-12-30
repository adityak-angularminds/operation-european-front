# Platform Dependencies

## Current Workspace Audit (2026-12-30)
- **Host:** Linux x86_64 (Ubuntu, kernel `7.0.0-48-generic`), `g++ 15.2.0`, `.NET 10.0.116`, `git`, `python3 3.14.4`.
- **Missing in Workspace:** Unreal Engine 5.4, Clang/LLVM (UE5 Linux toolchain), Visual Studio 2022 + Windows 10/11 SDK, Xcode / macOS.

## Required Build Toolchains per Target

| Target Platform | Required Host OS | Required Engine & Toolchain |
| :--- | :--- | :--- |
| **Windows (`Win64`)** | Windows 10/11 | Unreal Engine 5.4 + Visual Studio 2022 (MSVC v143) + Windows 10/11 SDK + .NET SDK |
| **Linux (`Linux`)** | Ubuntu 22.04/24.04 x86_64 | Unreal Engine 5.4 (Linux) + UE5 Bundled Clang/LLVM Toolchain + Vulkan Drivers |
| **macOS (`Mac`)** | macOS 13/14 (Apple Silicon or Intel) | Unreal Engine 5.4 (Mac) + Xcode 15+ + macOS SDK |

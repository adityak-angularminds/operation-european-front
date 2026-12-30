# Build Guide

## 1. Prerequisites
Ensure Unreal Engine 5.4 and the target platform toolchain are installed:
- Windows (`Win64`): [WINDOWS_BUILD_GUIDE.md](file:///home/am-pc-16/Downloads/MOH/OperationEuropeanFront/Docs/CrossPlatform/WINDOWS_BUILD_GUIDE.md)
- Linux (`Linux`): [LINUX_BUILD_GUIDE.md](file:///home/am-pc-16/Downloads/MOH/OperationEuropeanFront/Docs/CrossPlatform/LINUX_BUILD_GUIDE.md)
- macOS (`Mac`): [MACOS_BUILD_GUIDE.md](file:///home/am-pc-16/Downloads/MOH/OperationEuropeanFront/Docs/CrossPlatform/MACOS_BUILD_GUIDE.md)

## 2. Development Build (Editor & Testing)
From Windows Command Prompt or PowerShell (adjust `UE_5.4` path if needed):
```powershell
"C:\Program Files\Epic Games\UE_5.4\Engine\Build\BatchFiles\Build.bat" OperationEuropeanFrontEditor Win64 Development -Project="C:\Projects\OperationEuropeanFront\OperationEuropeanFront.uproject" -WaitMutex
```

## 3. Standalone Game Build (Win64)
```powershell
"C:\Program Files\Epic Games\UE_5.4\Engine\Build\BatchFiles\Build.bat" OperationEuropeanFront Win64 Development -Project="C:\Projects\OperationEuropeanFront\OperationEuropeanFront.uproject" -WaitMutex
```

## 4. Shipping Build & Windows Packaging
Using Unreal Automation Tool (`RunUAT.bat`):
```powershell
"C:\Program Files\Epic Games\UE_5.4\Engine\Build\BatchFiles\RunUAT.bat" BuildCookRun ^
  -project="C:\Projects\OperationEuropeanFront\OperationEuropeanFront.uproject" ^
  -noP4 -platform=Win64 -clientconfig=Shipping -serverconfig=Shipping ^
  -cook -allmaps -build -stage -pak -archive ^
  -archivedirectory="C:\Builds\OperationEuropeanFront"
```

## 5. Dedicated Server Target (Future Extension)
`Source/OperationEuropeanFrontServer.Target.cs` is pre-configured. Building a dedicated server requires a source-built Unreal Engine 5.4:
```powershell
Build.bat OperationEuropeanFrontServer Win64 Shipping -Project="...\OperationEuropeanFront.uproject"
```

## 6. Build Troubleshooting
- **Missing `WindowsPlatform` / SDK error:** Verify Windows 10/11 SDK is installed in Visual Studio Installer.
- **UnrealBuildTool .NET error:** Ensure .NET 6.0/8.0+ SDK is installed.
- **Cooking fails on missing maps:** Ensure placeholder maps exist at the paths listed in `Config/DefaultGame.ini` (`+MapsToCook`).

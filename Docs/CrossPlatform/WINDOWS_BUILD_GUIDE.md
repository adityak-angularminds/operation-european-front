# Windows Build Guide

## 1. Required Environment (Windows 10/11 64-bit)
- **Unreal Engine 5.4** (with Windows target platform)
- **Visual Studio 2022** (*Game development with C++*, MSVC v143, Windows 10/11 SDK)
- **.NET 6.0/8.0+ SDK**

## 2. Graphics & Input Configuration
- **RHI:** DirectX 12 (`PCD3D_SM6`) default with DirectX 11 (`PCD3D_SM5`) fallback configured in `Config/Windows/WindowsEngine.ini`.
- **Input:** Keyboard/Mouse + XInput/Enhanced Input controllers.

## 3. Build & Package Commands
```powershell
"C:\Program Files\Epic Games\UE_5.4\Engine\Build\BatchFiles\RunUAT.bat" BuildCookRun ^
  -project="C:\Projects\OperationEuropeanFront\OperationEuropeanFront.uproject" ^
  -noP4 -platform=Win64 -clientconfig=Shipping -serverconfig=Shipping ^
  -cook -allmaps -build -stage -pak -archive ^
  -archivedirectory="C:\Builds\OperationEuropeanFront\Win64"
```

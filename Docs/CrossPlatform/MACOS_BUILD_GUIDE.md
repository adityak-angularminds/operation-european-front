# macOS Build Guide

## 1. Required Environment (Apple Silicon / Intel macOS 13+)
- **macOS 13 Ventura or macOS 14 Sonoma** (building for macOS requires Apple hardware)
- **Xcode 15+** with Command Line Tools and macOS SDK
- **Unreal Engine 5.4 for macOS** (Universal Binary / Apple Silicon)

## 2. Graphics & Input Configuration
- **RHI:** Apple Metal (`SF_METAL_SM5`, `SF_METAL_SM6`) configured in `Config/Mac/MacEngine.ini`.
- **Input:** Keyboard/Mouse + MFi / standard USB/Bluetooth controllers via Enhanced Input.

## 3. Build & Package Commands
```bash
/Users/Shared/Epic\ Games/UE_5.4/Engine/Build/BatchFiles/RunUAT.sh BuildCookRun \
  -project="/Users/dev/OperationEuropeanFront/OperationEuropeanFront.uproject" \
  -noP4 -platform=Mac -clientconfig=Shipping -serverconfig=Shipping \
  -cook -allmaps -build -stage -pak -archive \
  -archivedirectory="/Users/dev/Builds/Mac"
```

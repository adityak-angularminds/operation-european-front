# Docker Build Guide — Operation: European Front

Using Unreal Engine 5.4 in Docker allows any developer on Linux (or WSL2) to compile **Operation: European Front** without manually installing the Unreal Engine source or Clang toolchain on the host.

---

## 1. Prerequisites
1. **Docker** (`20.10+` with Docker Compose v2) — `Docker version 29.9.3` detected on host.
2. **Epic Games + GitHub Account Link:**
   - Link your GitHub account to your Epic Games account at `https://www.unrealengine.com/account/connections` and accept the Unreal Engine EULA.
3. **GitHub Personal Access Token (PAT):**
   - Create a classic PAT with `read:packages` scope.
4. **Disk Space:**
   - `ghcr.io/epicgames/unreal-engine:dev-slim-5.4` requires **~45–60 GB** of free disk space when pulled and extracted.

---

## 2. One-Time Login to Epic's Container Registry
Run this on your host terminal:
```bash
echo YOUR_GITHUB_PAT | docker login ghcr.io -u YOUR_GITHUB_USERNAME --password-stdin
```

---

## 3. Build in Docker (One Command)
From `OperationEuropeanFront/`:
```bash
chmod +x Tools/Docker/build-in-docker.sh
./Tools/Docker/build-in-docker.sh
```
This builds `OperationEuropeanFrontEditor` (`Linux`, `Development`) and writes binaries directly into your mounted workspace (`Binaries/Linux/`).

To cook and package a **Linux Shipping** build into `Saved/Builds/Linux/`:
```bash
./Tools/Docker/build-in-docker.sh --package
```

---

## 4. Limitations
- Epic's official `ghcr.io/epicgames/unreal-engine` Linux container builds **Linux** targets (`Linux`, `LinuxServer`).
- **Windows (`Win64`)** and **macOS (`Mac`)** builds still require Windows + Visual Studio 2022 + WinSDK or macOS + Xcode respectively (see [WINDOWS_BUILD_GUIDE.md](CrossPlatform/WINDOWS_BUILD_GUIDE.md) and [MACOS_BUILD_GUIDE.md](CrossPlatform/MACOS_BUILD_GUIDE.md)).

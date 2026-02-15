# Build Guide

This guide provides detailed instructions for building 3D Model Viewer from source.

## Table of Contents

- [Prerequisites](#prerequisites)
- [Windows Build](#windows-build)
- [Linux Build](#linux-build)
- [macOS Build](#macos-build)
- [CMake Options](#cmake-options)
- [Troubleshooting](#troubleshooting)

## Prerequisites

### Required Tools

| Tool | Version | Purpose |
|------|---------|---------|
| CMake | 3.16+ | Build system generator |
| Git | 2.20+ | Version control |
| C++ Compiler | C++17 | MSVC 2019+, GCC 8+, Clang 7+ |

### System Requirements

- **Windows**: Windows 10/11 with Visual Studio 2019 or 2022
- **Linux**: Ubuntu 20.04+, Fedora 32+, or equivalent
- **macOS**: macOS 10.15+ with Xcode 11+

## Windows Build

### 1. Install Prerequisites

1. **Visual Studio 2022**
   - Download from [Visual Studio website](https://visualstudio.microsoft.com/)
   - Install "Desktop development with C++" workload

2. **CMake**
   - Download from [CMake website](https://cmake.org/download/)
   - Add to PATH during installation

3. **Git**
   - Download from [Git website](https://git-scm.com/download/win)

### 2. Clone and Setup

```powershell
# Clone repository
git clone https://github.com/yourusername/3dviewer.git
cd 3dviewer

# Download dependencies
.\setup_deps.bat
```

This will download:
- GLFW 3.3.8
- GLAD (with OpenGL 3.3)
- GLM 0.9.9.8
- Assimp 5.2.5
- Dear ImGui (docking branch)
- stb libraries

### 3. Build with Visual Studio

```powershell
# Create build directory
mkdir build
cd build

# Generate Visual Studio solution
cmake .. -G "Visual Studio 17 2022"

# Build Release configuration
cmake --build . --config Release

# Or build Debug configuration
cmake --build . --config Debug
```

### 4. Run the Application

```powershell
# Run from build directory
.\Release\3DViewer.exe

# Or run with a model file
.\Release\3DViewer.exe path\to\model.obj
```

## Linux Build

### 1. Install Prerequisites

**Ubuntu/Debian:**
```bash
sudo apt-get update
sudo apt-get install -y \
    build-essential \
    cmake \
    git \
    libgl1-mesa-dev \
    libglu1-mesa-dev \
    libxrandr-dev \
    libxinerama-dev \
    libxcursor-dev \
    libxi-dev \
    libxkbcommon-dev \
    zlib1g-dev
```

**Fedora:**
```bash
sudo dnf install -y \
    gcc-c++ \
    cmake \
    git \
    mesa-libGL-devel \
    libXrandr-devel \
    libXinerama-devel \
    libXcursor-devel \
    libXi-devel \
    libXkbcommon-devel \
    zlib-devel
```

**Arch:**
```bash
sudo pacman -S \
    base-devel \
    cmake \
    git \
    mesa \
    libxrandr \
    libxinerama \
    libxcursor \
    libxi \
    libxkbcommon \
    zlib
```

### 2. Clone and Build

```bash
# Clone repository
git clone https://github.com/yourusername/3dviewer.git
cd 3dviewer

# Download dependencies
chmod +x setup_deps.sh
./setup_deps.sh

# Build
mkdir build && cd build
cmake ..
cmake --build . -j$(nproc)
```

### 3. Run

```bash
./3DViewer
```

## macOS Build

### 1. Install Prerequisites

1. **Xcode Command Line Tools**
   ```bash
   xcode-select --install
   ```

2. **Homebrew** (optional but recommended)
   ```bash
   /bin/bash -c "$(curl -fsSL https://raw.githubusercontent.com/Homebrew/install/HEAD/install.sh)"
   ```

3. **CMake**
   ```bash
   brew install cmake
   ```

### 2. Clone and Build

```bash
# Clone repository
git clone https://github.com/yourusername/3dviewer.git
cd 3dviewer

# Download dependencies
chmod +x setup_deps.sh
./setup_deps.sh

# Build
mkdir build && cd build
cmake .. -G "Unix Makefiles"
cmake --build . -j$(sysctl -n hw.ncpu)
```

### 3. Run

```bash
./3DViewer
```

## CMake Options

### Build Configuration

```bash
# Release build (optimized)
cmake .. -DCMAKE_BUILD_TYPE=Release

# Debug build (with debug symbols)
cmake .. -DCMAKE_BUILD_TYPE=Debug

# RelWithDebInfo (optimized with symbols)
cmake .. -DCMAKE_BUILD_TYPE=RelWithDebInfo
```

### Third-Party Options

```bash
# Use system Assimp instead of bundled
cmake .. -DUSE_SYSTEM_ASSIMP=ON

# Disable certain formats to reduce binary size
cmake .. -DASSIMP_BUILD_OBJ_IMPORTER=OFF
```

### Install Prefix

```bash
# Install to custom location
cmake .. -DCMAKE_INSTALL_PREFIX=/path/to/install
cmake --build .
cmake --install .
```

## Troubleshooting

### Windows Issues

#### "Cannot find Visual Studio"

**Problem**: CMake cannot find Visual Studio installation.

**Solution**:
```powershell
# Use specific generator
cmake .. -G "Visual Studio 16 2019"  # For VS2019
cmake .. -G "Visual Studio 17 2022"  # For VS2022

# Or use Ninja
cmake .. -G Ninja -DCMAKE_C_COMPILER=cl -DCMAKE_CXX_COMPILER=cl
```

#### "LINK : fatal error LNK1104: cannot open file"

**Problem**: Missing runtime libraries.

**Solution**:
- Install Visual Studio "Desktop development with C++" workload
- Or install Visual C++ Redistributable

### Linux Issues

#### "CMake Error: OpenGL not found"

**Problem**: Missing OpenGL development libraries.

**Solution**:
```bash
# Ubuntu/Debian
sudo apt-get install libgl1-mesa-dev libglu1-mesa-dev

# Fedora
sudo dnf install mesa-libGL-devel
```

#### "CMake Error: X11 not found"

**Problem**: Missing X11 development libraries.

**Solution**:
```bash
# Ubuntu/Debian
sudo apt-get install libx11-dev libxrandr-dev libxinerama-dev libxcursor-dev libxi-dev
```

### macOS Issues

#### "Undefined symbols for architecture x86_64"

**Problem**: Architecture mismatch.

**Solution**:
```bash
# Build for specific architecture
cmake .. -DCMAKE_OSX_ARCHITECTURES=x86_64
cmake .. -DCMAKE_OSX_ARCHITECTURES=arm64  # For Apple Silicon
```

### Common Build Errors

#### "No such file or directory: third_party/glfw/..."

**Problem**: Dependencies not downloaded.

**Solution**:
```bash
# Run setup script
./setup_deps.bat  # Windows
./setup_deps.sh   # Linux/Mac
```

#### "Shader compilation failed"

**Problem**: Shaders not copied to build directory.

**Solution**:
```bash
# Manually copy shaders
cp -r ../assets/shaders ./shaders
```

#### "Assimp version conflict"

**Problem**: System Assimp conflicts with bundled version.

**Solution**:
```bash
# Use bundled Assimp only
cmake .. -DUSE_SYSTEM_ASSIMP=OFF
```

## Advanced Build

### Cross-Compilation

#### Windows to Linux (using WSL)

```bash
# In WSL terminal
mkdir build-wsl && cd build-wsl
cmake ..
make -j$(nproc)
```

#### Static Linking

```bash
# Build with static linking
cmake .. -DBUILD_SHARED_LIBS=OFF
```

### Packaging

#### Windows Installer

```powershell
# Build installer with CPack
cmake --build . --config Release
cpack -G NSIS
```

#### Linux Package

```bash
# Create DEB package
cpack -G DEB

# Create RPM package
cpack -G RPM
```

## IDE Integration

### Visual Studio

1. Open CMake project directly:
   - File → Open → CMake...
   - Select `CMakeLists.txt`

2. Or open generated solution:
   - Open `build/3DViewer.sln`

### CLion

1. Open project root directory
2. CLion will auto-detect CMake configuration

### VS Code

Install extensions:
- C/C++ (Microsoft)
- CMake Tools (Microsoft)

Open folder and configure:
```json
// .vscode/settings.json
{
    "cmake.buildDirectory": "${workspaceFolder}/build",
    "cmake.generator": "Ninja"
}
```

## Performance Tips

### Build Speed

```bash
# Use Ninja generator (faster than Make)
cmake .. -G Ninja

# Parallel build
cmake --build . -j8
```

### Binary Size

```bash
# Strip symbols in Release mode
cmake .. -DCMAKE_BUILD_TYPE=Release -DCMAKE_EXE_LINKER_FLAGS="-s"
```

---

For more help, please open an issue on GitHub.

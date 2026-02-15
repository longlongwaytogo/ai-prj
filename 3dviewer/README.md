# 3D Model Viewer

A cross-platform 3D model browser supporting multiple formats.

![License](https://img.shields.io/badge/license-MIT-blue.svg)
![C++](https://img.shields.io/badge/C++-17-blue.svg)
![OpenGL](https://img.shields.io/badge/OpenGL-3.3-green.svg)

## Features

- **Multi-format Support**: OBJ, FBX, glTF/GLB, STL, PLY, 3DS, and 40+ formats via Assimp
- **Interactive Camera**: Orbit rotation, pan, zoom
- **Render Modes**: Solid, Wireframe, Points
- **Visual Aids**: Grid ground, RGB axes, text labels
- **Model Transform**: Translate, rotate, scale
- **File Operations**: Drag & drop, file dialog, recent files
- **Screenshot**: Save current view as PNG

## Quick Start

### Requirements

- Windows 10/11, Linux, or macOS
- OpenGL 3.3 compatible GPU
- CMake 3.16+
- Visual Studio 2022 (Windows) or GCC/Clang (Linux/Mac)

### Build Instructions

```bash
# 1. Clone repository
git clone https://github.com/yourusername/3dviewer.git
cd 3dviewer

# 2. Download dependencies (Windows)
setup_deps.bat

# 3. Build
mkdir build && cd build
cmake .. -G "Visual Studio 17 2022"
cmake --build . --config Release

# 4. Run
./Release/3DViewer.exe
```

For detailed build instructions, see [docs/BUILD.md](docs/BUILD.md).

## Usage Guide

### Controls

| Action | Description |
|--------|-------------|
| **Left Click + Drag** | Rotate camera |
| **Right Click + Drag** | Pan camera |
| **Scroll** | Zoom in/out |
| **W/A/S/D** | Move camera |
| **F** | Focus on model |
| **Ctrl+O** | Open file dialog |
| **F12** | Take screenshot |
| **G** | Toggle grid display |
| **X** | Toggle axes display |
| **T** | Toggle wireframe mode |

### Loading Models

- **Drag & Drop**: Drop model files into the window
- **File Dialog**: Press `Ctrl+O` or use File → Open menu
- **Recent Files**: Quick access from Recent Files panel

### UI Panels

- **Model Info**: Display model statistics (meshes, vertices, triangles)
- **Settings**: Rendering options, camera controls, background color
- **Transform**: Model transformation (position, rotation, scale)
- **Lighting**: Adjust light position and color
- **Recent Files**: List of recently opened models

## Supported Formats

| Format | Extension | Description |
|--------|-----------|-------------|
| OBJ | .obj | Wavefront OBJ |
| FBX | .fbx | Autodesk Filmbox |
| glTF | .gltf/.glb | Khronos standard format |
| STL | .stl | 3D printing standard |
| PLY | .ply | Polygon file format |
| 3DS | .3ds | 3D Studio |
| ... | ... | More via Assimp |

## Documentation

- [Detailed Design](docs/DESIGN.md) - Architecture, rendering pipeline, class diagrams
- [Build Guide](docs/BUILD.md) - Complete build and installation instructions
- [Development Guide](docs/DEVELOPMENT.md) - How to extend and contribute
- [API Reference](docs/API.md) - Core class API documentation

## Tech Stack

- **Graphics**: OpenGL 3.3 Core
- **Windowing**: GLFW 3.3
- **UI**: Dear ImGui
- **Model Loading**: Open Asset Import Library (Assimp)
- **Math**: GLM
- **Build**: CMake

## Project Structure

```
3dviewer/
├── src/                    # Source code
│   ├── app/               # Application logic
│   ├── core/              # Core types and utilities
│   ├── renderer/          # Rendering components
│   ├── loader/            # Model loading
│   └── ui/                # UI components
├── assets/                # Assets
│   └── shaders/           # GLSL shaders
├── third_party/           # Third-party libraries
├── docs/                  # Documentation
├── CMakeLists.txt         # CMake configuration
└── README.md              # This file
```

## Known Issues

- Some material properties may not display correctly
- Large models may take longer to load

## Roadmap

- [ ] PBR material support
- [ ] Animation playback
- [ ] Scene save/load
- [ ] Batch conversion
- [ ] Measurement tools

## Contributing

Issues and Pull Requests are welcome!

## License

MIT License - see [LICENSE](LICENSE) file

## Credits

- [Assimp](https://github.com/assimp/assimp) - Model loading
- [GLFW](https://github.com/glfw/glfw) - Window management
- [Dear ImGui](https://github.com/ocornut/imgui) - UI framework
- [GLM](https://github.com/g-truc/glm) - Math library
- [stb](https://github.com/nothings/stb) - Image processing

---

**Author**: Your Name  
**Homepage**: https://github.com/yourusername/3dviewer

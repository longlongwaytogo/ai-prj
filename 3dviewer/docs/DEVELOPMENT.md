# Development Guide

This guide is for developers who want to extend 3D Model Viewer or contribute to the project.

## Table of Contents

- [Development Setup](#development-setup)
- [Code Style](#code-style)
- [Architecture Overview](#architecture-overview)
- [Adding Features](#adding-features)
- [Debugging](#debugging)
- [Testing](#testing)

## Development Setup

### Recommended Tools

- **IDE**: Visual Studio 2022, CLion, or VS Code
- **Debugger**: Visual Studio Debugger, GDB, or LLDB
- **Git Client**: GitKraken, SourceTree, or command line
- **Graphics Debugger**: RenderDoc (highly recommended)

### Debug Build

```bash
mkdir build-debug && cd build-debug
cmake .. -DCMAKE_BUILD_TYPE=Debug
cmake --build .
```

Debug builds include:
- Debug symbols for breakpoints
- Assertions enabled
- No optimization (easier debugging)

## Code Style

### C++ Style Guide

We follow a modified Google C++ Style Guide:

#### Naming Conventions

```cpp
// Classes: PascalCase
class ModelLoader { };

// Functions: camelCase
void loadModel(const std::string& path);

// Variables: camelCase with prefix
int vertexCount;      // Member variable
int localCounter;     // Local variable

// Constants: UPPER_SNAKE_CASE
constexpr float PI = 3.14159265359f;

// Private members: trailing underscore
class Example {
    int privateMember_;
};

// Macros: PREFIX_UPPER_SNAKE
#define APP_VERSION_MAJOR 1
```

#### Code Formatting

```cpp
// Use 4 spaces for indentation
// Brace style: Allman
class MyClass
{
public:
    void myFunction()
    {
        if (condition)
        {
            doSomething();
        }
    }
};

// Maximum line length: 100 characters
// Always use braces for control structures
```

#### Headers

```cpp
// Include order:
// 1. Corresponding header (for .cpp files)
// 2. Project headers
// 3. Third-party headers
// 4. Standard library headers

#include "app/application.h"     // Corresponding header
#include "renderer/mesh.h"        // Other project headers
#include <imgui.h>                // Third-party
#include <iostream>               // Standard library
```

### Clang-Format

Create `.clang-format` file:

```yaml
BasedOnStyle: Google
IndentWidth: 4
TabWidth: 4
UseTab: Never
ColumnLimit: 100
BreakBeforeBraces: Allman
AllowShortFunctionsOnASingleLine: Empty
```

## Architecture Overview

### Module Responsibilities

```
src/
├── app/           # High-level application logic
│   ├── application.h/.cpp    # Main application class
│   └── ...
├── core/          # Shared types and utilities
│   └── common.h              # Type aliases, constants
├── renderer/      # Rendering subsystem
│   ├── shader.h/.cpp         # Shader management
│   ├── camera.h/.cpp         # Camera control
│   ├── mesh.h/.cpp           # Mesh rendering
│   ├── grid.h/.cpp           # Grid helper
│   └── axes.h/.cpp           # Axes helper
├── loader/        # Asset loading
│   └── model_loader.h/.cpp   # Model loading via Assimp
└── ui/            # UI components
    └── file_dialog.h/.cpp    # File dialogs
```

### Data Flow

```
User Input → Application → Camera/State → Renderer → GPU
                 ↓
            Model Loader → Assimp → Meshes
```

## Adding Features

### Example: Adding a New Render Mode

1. **Add enum value** in `application.h`:
```cpp
enum class RenderMode {
    Solid,
    Wireframe,
    Points,
    WireframeSolid  // New mode
};
```

2. **Implement rendering** in `application.cpp`:
```cpp
void Application::renderModel()
{
    switch (renderMode) {
        case RenderMode::WireframeSolid:
            // Draw solid first
            glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);
            drawModel();
            // Overlay wireframe
            glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);
            glEnable(GL_POLYGON_OFFSET_LINE);
            glPolygonOffset(-1.0f, -1.0f);
            drawModel();
            glDisable(GL_POLYGON_OFFSET_LINE);
            break;
        // ... other cases
    }
}
```

3. **Add UI control** in `renderSettings()`:
```cpp
if (ImGui::MenuItem("Wireframe + Solid", nullptr, &wireframeSolid)) {
    renderMode = RenderMode::WireframeSolid;
}
```

### Example: Adding a New UI Panel

1. **Add declaration** in `application.h`:
```cpp
void renderStatsPanel();
```

2. **Implement** in `application.cpp`:
```cpp
void Application::renderStatsPanel()
{
    ImGui::Begin("Statistics");
    
    ImGui::Text("FPS: %.1f", ImGui::GetIO().Framerate);
    ImGui::Text("Frame Time: %.3f ms", 1000.0f / ImGui::GetIO().Framerate);
    
    if (currentModel && currentModel->isLoaded()) {
        ImGui::Separator();
        ImGui::Text("Model: %s", currentModel->getFileName().c_str());
        ImGui::Text("Meshes: %zu", currentModel->getMeshCount());
    }
    
    ImGui::End();
}
```

3. **Call in renderUI()**:
```cpp
void Application::renderUI()
{
    // ...
    renderStatsPanel();
    // ...
}
```

### Example: Adding Post-Processing

1. **Create framebuffer** class:
```cpp
class Framebuffer {
    GLuint fbo, colorTexture, depthTexture;
    int width, height;
    
public:
    void create(int w, int h);
    void bind();
    void unbind();
    void resize(int w, int h);
};
```

2. **Create post-process shader**:
```glsl
// post_process.frag
uniform sampler2D screenTexture;
in vec2 texCoord;

void main() {
    vec3 color = texture(screenTexture, texCoord).rgb;
    // Apply effect
    color = pow(color, vec3(1.0 / 2.2)); // Gamma correction
    FragColor = vec4(color, 1.0);
}
```

3. **Integrate into render pipeline**:
```cpp
void Application::render() {
    // 1. Render to framebuffer
    framebuffer->bind();
    renderScene();
    framebuffer->unbind();
    
    // 2. Apply post-processing
    glClear(GL_COLOR_BUFFER_BIT);
    postProcessShader->use();
    postProcessShader->setInt("screenTexture", 0);
    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_2D, framebuffer->getColorTexture());
    drawFullscreenQuad();
    
    // 3. Render UI on top
    renderUI();
}
```

## Debugging

### Using RenderDoc

1. **Download**: [RenderDoc](https://renderdoc.org/)
2. **Launch**: File → Launch Application
3. **Capture**: Press F12 to capture frame
4. **Analyze**: Inspect draw calls, textures, buffers

Common issues to check:
- Missing geometry: Check vertex data in Mesh Output
- Black textures: Verify texture binding and coordinates
- Z-fighting: Adjust near/far plane or use polygon offset

### OpenGL Debug Output

Enable debug messages:
```cpp
void Application::initialize() {
    // ... existing init code ...
    
    #ifdef _DEBUG
    glEnable(GL_DEBUG_OUTPUT);
    glEnable(GL_DEBUG_OUTPUT_SYNCHRONOUS);
    glDebugMessageCallback(debugCallback, nullptr);
    #endif
}

void GLAPIENTRY debugCallback(GLenum source, GLenum type, GLuint id,
                              GLenum severity, GLsizei length,
                              const GLchar* message, const void* userParam)
{
    fprintf(stderr, "GL %s: %s\n", 
            severity == GL_DEBUG_SEVERITY_HIGH ? "ERROR" :
            severity == GL_DEBUG_SEVERITY_MEDIUM ? "WARN" : "INFO",
            message);
}
```

### Visual Studio Debugging

Tips:
- Use "Graphics Debugging" for frame capture
- Watch window: Add `camera->position` to watch camera state
- Break on: `glGetError() != GL_NO_ERROR`

### Common Bugs

#### Black Screen

Checklist:
- [ ] Clear color is not black (set to something like gray)
- [ ] Camera is looking at the right direction
- [ ] Model is within view frustum
- [ ] Shaders compiled successfully
- [ ] VAO/VBO bound correctly

#### Wrong Colors

Checklist:
- [ ] Vertex attributes match shader layout
- [ ] Texture coordinates are correct
- [ ] Color format (RGB vs BGR)
- [ ] Gamma correction

#### Crashes

Checklist:
- [ ] Null pointer checks (shader, model, etc.)
- [ ] ImGui::NewFrame() called before ImGui operations
- [ ] OpenGL context current
- [ ] Array bounds

## Testing

### Manual Testing Checklist

Before submitting changes:

- [ ] Build succeeds in Release and Debug
- [ ] Application launches without crash
- [ ] Can load OBJ, FBX, glTF models
- [ ] Camera controls work (rotate, pan, zoom)
- [ ] Render modes switch correctly
- [ ] UI panels open/close
- [ ] File dialog works
- [ ] Screenshot saves correctly
- [ ] Memory usage is reasonable (no leaks)

### Performance Testing

Use large models to test performance:
- 1M+ vertices
- Multiple meshes
- Large textures

Check:
- Frame rate stays above 60 FPS
- Loading time is reasonable
- Memory doesn't grow unbounded

### Platform Testing

Test on:
- [ ] Windows 10/11
- [ ] Linux (Ubuntu/Fedora)
- [ ] macOS (if applicable)
- [ ] Different GPUs (NVIDIA, AMD, Intel)

## Performance Optimization

### Profiling

Use profilers to find bottlenecks:
- **Windows**: Visual Studio Profiler, Intel VTune
- **Linux**: perf, gprof
- **Cross-platform**: Tracy, Remotery

### Optimization Tips

1. **Reduce Draw Calls**
   - Batch meshes with same material
   - Use instancing for repeated geometry

2. **Optimize Shaders**
   - Move calculations to vertex shader when possible
   - Use appropriate precision (lowp, mediump, highp)

3. **Texture Optimization**
   - Use mipmaps
   - Compress textures (DXT, ETC, ASTC)
   - Atlas small textures

4. **Culling**
   - Frustum culling
   - Occlusion culling for complex scenes

## Submitting Changes

### Pull Request Process

1. **Fork** the repository
2. **Create branch**: `git checkout -b feature/my-feature`
3. **Make changes** following code style
4. **Test** thoroughly
5. **Commit** with descriptive message:
   ```
   Add wireframe+solid render mode
   
   - Implement overlay rendering with polygon offset
   - Add UI toggle in View menu
   - Update documentation
   ```
6. **Push** to your fork
7. **Create Pull Request** with description

### Code Review

Pull requests will be reviewed for:
- Code style consistency
- Architecture fit
- Performance impact
- Documentation updates

## Resources

- [OpenGL Wiki](https://www.khronos.org/opengl/wiki/)
- [Learn OpenGL](https://learnopengl.com/)
- [ImGui Documentation](https://github.com/ocornut/imgui/wiki)
- [Assimp Documentation](https://assimp.sourceforge.net/lib_html/index.html)

---

For questions, please open an issue or discussion on GitHub.

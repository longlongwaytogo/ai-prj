# 3D Model Viewer - 详细设计文档

## 1. 项目概述

### 1.1 项目简介
3D Model Viewer 是一个跨平台的 3D 模型浏览器，支持多种常见 3D 格式，基于 OpenGL 3.3 和 C++17 开发。

### 1.2 功能特性
- **多格式支持**: OBJ, FBX, glTF/GLB, STL, PLY, 3DS (40+ 格式 via Assimp)
- **交互式相机**: 轨道相机、平移、缩放
- **多种渲染模式**: 实体、线框、点云
- **辅助显示**: 网格地面、RGB 坐标轴、文字标签
- **模型变换**: 平移、旋转、缩放
- **文件操作**: 拖放加载、文件对话框、最近文件列表
- **截图功能**: 保存当前视图为 PNG

### 1.3 技术栈
| 组件 | 技术 | 版本 |
|------|------|------|
| 图形 API | OpenGL | 3.3 Core |
| 窗口/输入 | GLFW | 3.3.8 |
| 函数加载 | GLAD | - |
| 数学库 | GLM | 0.9.9.8 |
| 模型加载 | Assimp | 5.2.5 |
| UI 框架 | Dear ImGui | Docking 分支 |
| 图片处理 | stb_image | - |
| 构建系统 | CMake | 3.16+ |

---

## 2. 系统架构

### 2.1 整体架构

```
┌─────────────────────────────────────────────────────────────┐
│                      Application Layer                       │
│  ┌──────────────┐  ┌──────────────┐  ┌──────────────────┐  │
│  │   Window     │  │   Input      │  │   UI (ImGui)     │  │
│  │   (GLFW)     │  │   Handling   │  │   Panels/Menus   │  │
│  └──────────────┘  └──────────────┘  └──────────────────┘  │
├─────────────────────────────────────────────────────────────┤
│                      Rendering Layer                         │
│  ┌──────────────┐  ┌──────────────┐  ┌──────────────────┐  │
│  │   Shader     │  │   Mesh       │  │   Grid/Axes      │  │
│  │   Management │  │   Rendering  │  │   Helpers        │  │
│  └──────────────┘  └──────────────┘  └──────────────────┘  │
│  ┌──────────────┐  ┌──────────────┐                        │
│  │   Camera     │  │   Lighting   │                        │
│  │   Control    │  │   System     │                        │
│  └──────────────┘  └──────────────┘                        │
├─────────────────────────────────────────────────────────────┤
│                      Resource Layer                          │
│  ┌──────────────┐  ┌──────────────┐  ┌──────────────────┐  │
│  │   Model      │  │   Texture    │  │   File Dialog    │  │
│  │   Loader     │  │   Loading    │  │   (Win32)        │  │
│  │   (Assimp)   │  │   (stb)      │  │                  │  │
│  └──────────────┘  └──────────────┘  └──────────────────┘  │
└─────────────────────────────────────────────────────────────┘
```

### 2.2 模块划分

| 模块 | 路径 | 职责 |
|------|------|------|
| Core | `src/core/` | 公共类型、常量定义 |
| Application | `src/app/` | 主程序逻辑、窗口管理、渲染流程 |
| Renderer | `src/renderer/` | 渲染相关：着色器、相机、网格、辅助几何 |
| Loader | `src/loader/` | 模型加载和资源管理 |
| UI | `src/ui/` | 文件对话框等 UI 组件 |

---

## 3. 核心类设计

### 3.1 类关系图

```
                    ┌──────────────────┐
                    │   Application    │◄──── Singleton
                    │   (Main Entry)   │
                    └────────┬─────────┘
                             │
        ┌────────────────────┼────────────────────┐
        │                    │                    │
        ▼                    ▼                    ▼
┌───────────────┐   ┌────────────────┐   ┌───────────────┐
│    Window     │   │    Camera      │   │     Model     │
│    (GLFW)     │   │   (Orbit)      │   │  (Assimp)     │
└───────────────┘   └────────────────┘   └───────┬───────┘
                                                 │
                    ┌────────────────────────────┼────┐
                    │                            │    │
                    ▼                            ▼    ▼
            ┌──────────────┐             ┌────────────────┐
            │    Mesh      │             │    Texture     │
            │   (OpenGL)   │             │   (stb_image)  │
            └──────────────┘             └────────────────┘

┌─────────────────────────────────────────────────────────────┐
│                      Rendering Helpers                       │
│  ┌────────────┐  ┌────────────┐  ┌────────────┐            │
│  │   Shader   │  │   Grid     │  │   Axes     │            │
│  │  (GLSL)    │  │  (Helper)  │  │  (Helper)  │            │
│  └────────────┘  └────────────┘  └────────────┘            │
└─────────────────────────────────────────────────────────────┘
```

### 3.2 关键类说明

#### 3.2.1 Application
主应用程序类，采用单例模式管理全局状态。

```cpp
class Application {
    // 核心组件
    GLFWwindow* window;
    std::unique_ptr<Camera> camera;
    std::unique_ptr<Shader> shader, gridShader, axesShader;
    std::unique_ptr<Model> currentModel;
    std::unique_ptr<Grid> grid;
    std::unique_ptr<Axes> axes;
    
    // 状态
    RenderMode renderMode;
    bool showGrid, showAxes;
    Vec3 modelPosition, modelRotation, modelScale;
    Vec3 lightPos, lightColor, backgroundColor;
    
    // 主循环
    void processInput();
    void update();
    void render();
    void renderModel();
    void renderGrid();
    void renderAxes();
    void renderAxisLabels();  // 文字标签
    void renderUI();
};
```

#### 3.2.2 Camera
轨道相机系统，支持旋转、平移、缩放。

```cpp
class Camera {
    Vec3 position, front, up, right;
    float yaw, pitch;
    float zoom;
    
    Mat4 getViewMatrix();       // 观察矩阵
    Mat4 getProjectionMatrix(); // 投影矩阵
    void processMouseMovement(float xoffset, float yoffset);
    void processMouseScroll(float yoffset);
    void focusOnPoint(const Vec3& point, float distance);
};
```

#### 3.2.3 Shader
着色器管理类，封装 OpenGL Shader 程序。

```cpp
class Shader {
    GLuint programID;
    
    void use();
    void setMat4(const string& name, const Mat4& mat);
    void setVec3(const string& name, const Vec3& vec);
    // ... 其他 uniform 设置
};
```

#### 3.2.4 Model / Mesh
模型和网格类，使用 Assimp 加载并转换为 OpenGL 缓冲区。

```cpp
struct Vertex {
    Vec3 position, normal;
    Vec2 texCoords;
    Vec3 tangent, bitangent;
};

struct Material {
    Vec3 ambient, diffuse, specular;
    float shininess;
    vector<Texture> textures;
};

class Mesh {
    vector<Vertex> vertices;
    vector<GLuint> indices;
    GLuint VAO, VBO, EBO;
    
    void draw(Shader& shader);
};

class Model {
    vector<unique_ptr<Mesh>> meshes;
    string filePath;
    Vec3 bboxMin, bboxMax;
    
    bool loadFromFile(const string& path);
    void draw(Shader& shader);
};
```

---

## 4. 渲染流程

### 4.1 主渲染循环

```
┌─────────────────────────────────────────────────────────┐
│                        Render Loop                       │
└─────────────────────────────────────────────────────────┘
                            │
                            ▼
┌─────────────────────────────────────────────────────────┐
│  1. Clear Buffer                                        │
│     - glClearColor(background)                          │
│     - glClear(COLOR | DEPTH)                           │
└─────────────────────────────────────────────────────────┘
                            │
                            ▼
┌─────────────────────────────────────────────────────────┐
│  2. Render 3D Scene                                     │
│     ├─ Set Polygon Mode (Solid/Wireframe/Points)       │
│     ├─ renderGrid()    [if showGrid]                   │
│     ├─ renderAxes()    [if showAxes]                   │
│     └─ renderModel()   [if loaded]                     │
└─────────────────────────────────────────────────────────┘
                            │
                            ▼
┌─────────────────────────────────────────────────────────┐
│  3. Render UI (ImGui)                                   │
│     ├─ ImGui_ImplOpenGL3_NewFrame()                    │
│     ├─ ImGui_ImplGlfw_NewFrame()                       │
│     ├─ ImGui::NewFrame()                               │
│     ├─ renderMainMenu()                                │
│     ├─ renderModelInfo()                               │
│     ├─ renderSettings()                                │
│     ├─ renderAxisLabels()  [坐标轴文字]                │
│     ├─ ImGui::Render()                                 │
│     └─ ImGui_ImplOpenGL3_RenderDrawData()             │
└─────────────────────────────────────────────────────────┘
                            │
                            ▼
┌─────────────────────────────────────────────────────────┐
│  4. Swap Buffer                                         │
│     - glfwSwapBuffers()                                 │
└─────────────────────────────────────────────────────────┘
```

### 4.2 着色器管线

#### 默认模型着色器 (default.vert / default.frag)
```glsl
// Vertex Shader
layout (location = 0) in vec3 aPos;
layout (location = 1) in vec3 aNormal;
layout (location = 2) in vec2 aTexCoords;

uniform mat4 model, view, projection;

void main() {
    vec4 worldPos = model * vec4(aPos, 1.0);
    gl_Position = projection * view * worldPos;
    // ... lighting calculations
}

// Fragment Shader
struct Material {
    vec3 ambient, diffuse, specular;
    float shininess;
};

uniform Material material;
uniform vec3 lightPos, lightColor, viewPos;

void main() {
    // Phong Lighting Model
    vec3 ambient = material.ambient * lightColor;
    vec3 diffuse = ...;
    vec3 specular = ...;
    FragColor = vec4(ambient + diffuse + specular, 1.0);
}
```

#### 坐标轴着色器 (axes.vert / axes.frag)
```glsl
// Vertex Shader
layout (location = 0) in vec3 aPos;
layout (location = 1) in vec3 aColor;  // 颜色属性

out vec3 vertexColor;

void main() {
    vertexColor = aColor;
    gl_Position = projection * view * vec4(aPos, 1.0);
}

// Fragment Shader
in vec3 vertexColor;
void main() {
    FragColor = vec4(vertexColor, 1.0);  // 直接使用顶点颜色
}
```

---

## 5. 数据流

### 5.1 模型加载流程

```
User drops file / Open dialog
         │
         ▼
┌──────────────────┐
│  File Selection  │
└────────┬─────────┘
         │
         ▼
┌──────────────────┐     ┌──────────────────┐
│  Assimp::Importer│────▶│  aiScene Parsing │
│  ReadFile()      │     │                  │
└──────────────────┘     └────────┬─────────┘
                                  │
         ┌────────────────────────┼────────────────────────┐
         │                        │                        │
         ▼                        ▼                        ▼
┌──────────────────┐  ┌──────────────────┐  ┌──────────────────┐
│  Process Mesh    │  │  Process Material│  │  Process Texture │
│  - Vertices      │  │  - Colors        │  │  - Load Images   │
│  - Indices       │  │  - Properties    │  │  - Create GL Tex │
└────────┬─────────┘  └──────────────────┘  └──────────────────┘
         │
         ▼
┌──────────────────┐
│  Create VAO/VBO  │
│  Upload to GPU   │
└──────────────────┘
```

### 5.2 渲染数据流

```
CPU Side                              GPU Side
───────────────────────────────────────────────────────────
Application                           OpenGL Context
    │                                       │
    ├─► Model::draw()                       │
    │       │                               │
    │       ├─► Mesh::draw()                │
    │       │       │                       │
    │       │       ├─► Shader::use()       │
    │       │       │       │               │
    │       │       │       ▼               │
    │       │       │   glUseProgram()      │
    │       │       │                       │
    │       │       ├─► setUniforms()       │
    │       │       │       │               │
    │       │       │       ▼               │
    │       │       │   glUniformMatrix4fv  │
    │       │       │   glUniform3fv        │
    │       │       │                       │
    │       │       └─► glBindVertexArray   │────▶ VAO
    │       │           glDrawElements      │────▶ Render
    │       │                               │
    ▼       ▼                               ▼
```

---

## 6. 关键技术决策

### 6.1 为什么选择 Assimp?
- **格式支持**: 40+ 种 3D 格式，统一接口
- **后处理**: 三角化、法线计算、切线生成等
- **场景图**: 支持层级模型结构
- **跨平台**: 纯 C++ 实现，支持所有主流平台

### 6.2 渲染架构决策
| 决策 | 选择 | 理由 |
|------|------|------|
| 图形 API | OpenGL 3.3 | 跨平台、文档丰富、硬件支持广泛 |
| 窗口库 | GLFW | 简洁、现代、跨平台 |
| UI 框架 | ImGui | 即时模式、易于集成、适合工具开发 |
| 相机系统 | 轨道相机 | 适合模型查看、用户友好 |
| 着色器管理 | 运行时编译 | 灵活、易于调试 |

### 6.3 内存管理
- **智能指针**: 使用 `unique_ptr` 管理资源生命周期
- **RAII**: OpenGL 对象在析构时自动释放
- **纹理缓存**: 避免重复加载相同纹理

### 6.4 性能优化
- **视锥剔除**: 模型完全不可见时不渲染
- **VAO 缓存**: 网格数据一次性上传 GPU
- **ImGui 批处理**: 所有 UI 元素一次绘制调用

---

## 7. 扩展性设计

### 7.1 添加新模型格式
由于使用 Assimp，新格式支持通常只需更新 Assimp 版本。如需自定义加载器：

```cpp
class CustomLoader : public IModelLoader {
    bool load(const string& path, Model& outModel) override;
};
```

### 7.2 添加新渲染特效
```cpp
// 1. 创建新着色器文件
// shaders/effect.vert, shaders/effect.frag

// 2. 在 Application::initialize() 中加载
auto effectShader = make_unique<Shader>("shaders/effect.vert", "shaders/effect.frag");

// 3. 在 render() 中添加绘制调用
effectShader->use();
// ... set uniforms
effectShader->draw();
```

### 7.3 添加新 UI 面板
```cpp
void Application::renderNewPanel() {
    ImGui::Begin("New Panel");
    // ImGui 控件
    ImGui::End();
}
// 在 renderUI() 中调用
```

---

## 8. 构建系统

### 8.1 CMake 结构
```
CMakeLists.txt                 # 主配置
third_party/
└── CMakeLists.txt            # 依赖库配置
```

### 8.2 第三方库管理
- **GLFW**: 子目录构建
- **GLAD**: 预生成源码
- **GLM**: Header-only，Interface 目标
- **Assimp**: 子目录构建，禁用工具/测试
- **ImGui**: 源码直接编译
- **stb**: Header-only

### 8.3 构建步骤
```bash
mkdir build && cd build
cmake .. -G "Visual Studio 17 2022"   # Windows
cmake ..                               # Linux/Mac
cmake --build . --config Release
```

---

## 9. 调试与开发

### 9.1 调试工具
- **OpenGL Debug**: 使用 `glDebugMessageCallback` (可扩展)
- **ImGui Metrics**: 查看渲染统计
- **Camera Info**: UI 显示相机位置、缩放

### 9.2 日志系统
使用标准输出记录关键事件：
- 模型加载成功/失败
- 着色器编译错误
- 纹理加载状态

### 9.3 热重载潜力
可扩展支持：
- 着色器热重载 (文件监控)
- 模型重新加载
- 参数实时调整

---

## 10. 参考资料

- [OpenGL 4.6 Specification](https://www.khronos.org/registry/OpenGL/specs/gl/glspec46.core.pdf)
- [GLFW Documentation](https://www.glfw.org/docs/latest/)
- [Dear ImGui Documentation](https://github.com/ocornut/imgui/wiki)
- [Assimp Documentation](https://assimp.sourceforge.net/lib_html/index.html)
- [GLM Documentation](https://github.com/g-truc/glm/blob/master/manual.md)

---

## 11. 版本历史

| 版本 | 日期 | 变更 |
|------|------|------|
| 1.0.0 | 2025-02-15 | 初始版本，基础功能完成 |
| 1.1.0 | 2025-02-15 | 添加网格、坐标轴、文字标签 |
| 1.2.0 | 2025-02-15 | 添加文件对话框、截图功能 |

---

**文档维护**: 项目开发团队  
**最后更新**: 2025-02-15

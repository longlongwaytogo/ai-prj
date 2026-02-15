#pragma once
#include "core/common.h"
#include "renderer/camera.h"
#include "renderer/shader.h"
#include "loader/model_loader.h"
#include <memory>
#include <vector>
#include <string>

enum class RenderMode {
    Solid,
    Wireframe,
    Points
};

class Application {
public:
    Application(int width, int height, const char* title);
    ~Application();

    bool initialize();
    void run();
    void shutdown();

    static Application* getInstance() { return instance; }
    GLFWwindow* getWindow() const { return window; }

    int getWidth() const { return width; }
    int getHeight() const { return height; }

private:
    static Application* instance;

    GLFWwindow* window;
    int width;
    int height;
    const char* title;

    std::unique_ptr<Camera> camera;
    std::unique_ptr<Shader> shader;
    std::unique_ptr<Shader> gridShader;
    std::unique_ptr<Shader> axesShader;
    std::unique_ptr<Model> currentModel;
    std::unique_ptr<class Grid> grid;
    std::unique_ptr<class Axes> axes;

    RenderMode renderMode;
    bool showGrid;
    bool showAxes;
    bool firstMouse;
    float lastX;
    float lastY;
    float deltaTime;
    float lastFrame;

    Vec3 modelPosition;
    Vec3 modelRotation;
    Vec3 modelScale;

    Vec3 lightPos;
    Vec3 lightColor;
    Vec3 backgroundColor;

    std::vector<std::string> recentFiles;
    bool showFileDialog;
    std::string statusMessage;
    float statusTimer;

    void processInput();
    void update();
    void render();
    void renderModel();
    void renderGrid();
    void renderAxes();
    void renderAxisLabels();

    void setupImGui();
    void renderUI();
    void renderMainMenu();
    void renderModelInfo();
    void renderSettings();
    void renderTransformControls();
    void renderLightControls();
    void renderRecentFiles();

    void loadModel(const std::string& path);
    void focusOnModel();
    void resetModelTransform();
    void setStatusMessage(const std::string& msg);

    void openFileDialog();
    void addRecentFile(const std::string& path);
    void saveScreenshot();

    static void framebufferSizeCallback(GLFWwindow* window, int width, int height);
    static void mouseCallback(GLFWwindow* window, double xpos, double ypos);
    static void scrollCallback(GLFWwindow* window, double xoffset, double yoffset);
    static void keyCallback(GLFWwindow* window, int key, int scancode, int action, int mods);
    static void dropCallback(GLFWwindow* window, int count, const char** paths);
};

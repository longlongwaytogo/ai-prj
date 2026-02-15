#include "app/application.h"
#include "renderer/grid.h"
#include "renderer/axes.h"
#include "ui/file_dialog.h"
#include <imgui.h>
#include <imgui_impl_glfw.h>
#include <imgui_impl_opengl3.h>
#include <iostream>
#include <filesystem>
#include <fstream>
#define STB_IMAGE_WRITE_IMPLEMENTATION
#include <stb_image_write.h>

namespace fs = std::filesystem;

Application* Application::instance = nullptr;

Application::Application(int width, int height, const char* title)
    : window(nullptr)
    , width(width)
    , height(height)
    , title(title)
    , renderMode(RenderMode::Solid)
    , showGrid(true)
    , showAxes(true)
    , firstMouse(true)
    , lastX(width / 2.0f)
    , lastY(height / 2.0f)
    , deltaTime(0.0f)
    , lastFrame(0.0f)
    , modelPosition(0.0f)
    , modelRotation(0.0f)
    , modelScale(1.0f)
    , lightPos(5.0f, 5.0f, 5.0f)
    , lightColor(1.0f, 1.0f, 1.0f)
    , backgroundColor(0.15f, 0.15f, 0.15f)
    , showFileDialog(false)
    , statusTimer(0.0f)
{
    instance = this;
}

Application::~Application() {
    shutdown();
}

bool Application::initialize() {
    if (!glfwInit()) {
        std::cerr << "Failed to initialize GLFW" << std::endl;
        return false;
    }

    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

    window = glfwCreateWindow(width, height, title, nullptr, nullptr);
    if (!window) {
        std::cerr << "Failed to create GLFW window" << std::endl;
        glfwTerminate();
        return false;
    }

    glfwMakeContextCurrent(window);
    glfwSetWindowUserPointer(window, this);

    glfwSetFramebufferSizeCallback(window, framebufferSizeCallback);
    glfwSetCursorPosCallback(window, mouseCallback);
    glfwSetScrollCallback(window, scrollCallback);
    glfwSetKeyCallback(window, keyCallback);
    glfwSetDropCallback(window, dropCallback);

    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)) {
        std::cerr << "Failed to initialize GLAD" << std::endl;
        return false;
    }

    glEnable(GL_DEPTH_TEST);
    glEnable(GL_MULTISAMPLE);

    camera = std::make_unique<Camera>(Vec3(0.0f, 2.0f, 5.0f));
    shader = std::make_unique<Shader>("shaders/default.vert", "shaders/default.frag");
    gridShader = std::make_unique<Shader>("shaders/grid.vert", "shaders/grid.frag");
    axesShader = std::make_unique<Shader>("shaders/axes.vert", "shaders/axes.frag");
    grid = std::make_unique<Grid>(20.0f, 20);
    axes = std::make_unique<Axes>(1.0f);

    setupImGui();
    setStatusMessage("Ready - Drag and drop a 3D model");

    return true;
}

void Application::setupImGui() {
    IMGUI_CHECKVERSION();
    ImGui::CreateContext();
    ImGuiIO& io = ImGui::GetIO(); (void)io;
    io.ConfigFlags |= ImGuiConfigFlags_NavEnableKeyboard;
    io.ConfigFlags |= ImGuiConfigFlags_DockingEnable;

    ImGui::StyleColorsDark();

    ImGuiStyle& style = ImGui::GetStyle();
    style.WindowRounding = 4.0f;
    style.FrameRounding = 4.0f;
    style.GrabRounding = 4.0f;

    ImGui_ImplGlfw_InitForOpenGL(window, true);
    ImGui_ImplOpenGL3_Init("#version 330");
}

void Application::run() {
    while (!glfwWindowShouldClose(window)) {
        float currentFrame = static_cast<float>(glfwGetTime());
        deltaTime = currentFrame - lastFrame;
        lastFrame = currentFrame;

        if (statusTimer > 0.0f) {
            statusTimer -= deltaTime;
        }

        processInput();
        update();
        render();

        glfwSwapBuffers(window);
        glfwPollEvents();
    }
}

void Application::processInput() {
    if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS)
        glfwSetWindowShouldClose(window, true);

    if (glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS)
        camera->processKeyboard(0, deltaTime);
    if (glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS)
        camera->processKeyboard(1, deltaTime);
    if (glfwGetKey(window, GLFW_KEY_A) == GLFW_PRESS)
        camera->processKeyboard(2, deltaTime);
    if (glfwGetKey(window, GLFW_KEY_D) == GLFW_PRESS)
        camera->processKeyboard(3, deltaTime);
    if (glfwGetKey(window, GLFW_KEY_Q) == GLFW_PRESS)
        camera->processKeyboard(4, deltaTime);
    if (glfwGetKey(window, GLFW_KEY_E) == GLFW_PRESS)
        camera->processKeyboard(5, deltaTime);
}

void Application::update() {
}

void Application::render() {
    glClearColor(backgroundColor.x, backgroundColor.y, backgroundColor.z, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    switch (renderMode) {
        case RenderMode::Points:
            glPolygonMode(GL_FRONT_AND_BACK, GL_POINT);
            glPointSize(2.0f);
            break;
        case RenderMode::Wireframe:
            glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);
            break;
        case RenderMode::Solid:
        default:
            glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);
            break;
    }

    if (showGrid) {
        renderGrid();
    }

    if (showAxes) {
        renderAxes();
    }

    renderModel();
    renderUI();
}

void Application::renderModel() {
    if (!currentModel || !currentModel->isLoaded()) {
        return;
    }

    shader->use();

    Mat4 projection = camera->getProjectionMatrix(static_cast<float>(width) / height);
    Mat4 view = camera->getViewMatrix();

    Mat4 model = Mat4(1.0f);
    model = glm::translate(model, modelPosition);
    model = glm::rotate(model, glm::radians(modelRotation.x), Vec3(1.0f, 0.0f, 0.0f));
    model = glm::rotate(model, glm::radians(modelRotation.y), Vec3(0.0f, 1.0f, 0.0f));
    model = glm::rotate(model, glm::radians(modelRotation.z), Vec3(0.0f, 0.0f, 1.0f));
    model = glm::scale(model, modelScale);

    shader->setMat4("projection", projection);
    shader->setMat4("view", view);
    shader->setMat4("model", model);

    shader->setVec3("lightPos", lightPos);
    shader->setVec3("lightColor", lightColor);
    shader->setVec3("viewPos", camera->getPosition());

    currentModel->draw(*shader);
}

void Application::renderGrid() {
    gridShader->use();
    Mat4 projection = camera->getProjectionMatrix(static_cast<float>(width) / height);
    Mat4 view = camera->getViewMatrix();
    gridShader->setMat4("projection", projection);
    gridShader->setMat4("view", view);
    gridShader->setMat4("model", Mat4(1.0f));
    grid->draw(*gridShader);
}

void Application::renderAxes() {
    if (!axesShader) return;
    glDisable(GL_DEPTH_TEST);
    axesShader->use();
    Mat4 projection = camera->getProjectionMatrix(static_cast<float>(width) / height);
    Mat4 view = camera->getViewMatrix();
    axesShader->setMat4("projection", projection);
    axesShader->setMat4("view", view);
    axesShader->setMat4("model", Mat4(1.0f));
    axes->draw(*axesShader);
    glEnable(GL_DEPTH_TEST);
}

void Application::renderAxisLabels() {
    if (!showAxes || !axes) return;

    Mat4 projection = camera->getProjectionMatrix(static_cast<float>(width) / height);
    Mat4 view = camera->getViewMatrix();
    float axisLength = axes->getLength();

    struct LabelInfo {
        Vec3 pos;
        const char* text;
        ImU32 color;
    };
    LabelInfo labels[] = {
        {Vec3(axisLength + 0.1f, 0.0f, 0.0f), "X", IM_COL32(255, 0, 0, 255)},
        {Vec3(0.0f, axisLength + 0.1f, 0.0f), "Y", IM_COL32(0, 255, 0, 255)},
        {Vec3(0.0f, 0.0f, axisLength + 0.1f), "Z", IM_COL32(0, 0, 255, 255)}
    };

    ImDrawList* drawList = ImGui::GetBackgroundDrawList();
    for (const auto& label : labels) {
        Vec4 clipPos = projection * view * Vec4(label.pos, 1.0f);
        if (clipPos.w > 0.0f) {
            Vec3 ndc = Vec3(clipPos) / clipPos.w;
            if (ndc.z >= -1.0f && ndc.z <= 1.0f) {
                ImVec2 screenPos(
                    (ndc.x * 0.5f + 0.5f) * width,
                    (1.0f - (ndc.y * 0.5f + 0.5f)) * height
                );
                drawList->AddText(screenPos, label.color, label.text);
            }
        }
    }
}

void Application::renderUI() {
    ImGui_ImplOpenGL3_NewFrame();
    ImGui_ImplGlfw_NewFrame();
    ImGui::NewFrame();

    renderMainMenu();
    renderModelInfo();
    renderSettings();
    renderTransformControls();
    renderLightControls();
    renderRecentFiles();

    renderAxisLabels();

    if (!statusMessage.empty() && statusTimer > 0.0f) {
        ImGui::SetNextWindowPos(ImVec2(10, height - 40));
        ImGui::SetNextWindowSize(ImVec2(400, 30));
        ImGui::Begin("Status", nullptr,
            ImGuiWindowFlags_NoTitleBar |
            ImGuiWindowFlags_NoResize |
            ImGuiWindowFlags_NoMove |
            ImGuiWindowFlags_NoScrollbar);
        ImGui::Text("%s", statusMessage.c_str());
        ImGui::End();
    }

    ImGui::Render();
    ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());
}

void Application::renderMainMenu() {
    if (ImGui::BeginMainMenuBar()) {
        if (ImGui::BeginMenu("File")) {
            if (ImGui::MenuItem("Open", "Ctrl+O")) {
                openFileDialog();
            }
            if (ImGui::MenuItem("Screenshot", "F12")) {
                saveScreenshot();
            }
            ImGui::Separator();
            if (ImGui::MenuItem("Exit", "Esc")) {
                glfwSetWindowShouldClose(window, true);
            }
            ImGui::EndMenu();
        }

        if (ImGui::BeginMenu("View")) {
            if (ImGui::MenuItem("Show Grid", "G", showGrid)) {
                showGrid = !showGrid;
            }
            if (ImGui::MenuItem("Show Axes", "X", showAxes)) {
                showAxes = !showAxes;
            }
            ImGui::Separator();

            bool solid = (renderMode == RenderMode::Solid);
            bool wire = (renderMode == RenderMode::Wireframe);
            bool points = (renderMode == RenderMode::Points);

            if (ImGui::MenuItem("Solid", nullptr, &solid)) {
                renderMode = RenderMode::Solid;
            }
            if (ImGui::MenuItem("Wireframe", "T", &wire)) {
                renderMode = RenderMode::Wireframe;
            }
            if (ImGui::MenuItem("Points", nullptr, &points)) {
                renderMode = RenderMode::Points;
            }

            ImGui::Separator();
            if (ImGui::MenuItem("Focus on Model", "F")) {
                focusOnModel();
            }
            ImGui::EndMenu();
        }

        ImGui::EndMainMenuBar();
    }
}

void Application::renderModelInfo() {
    ImGui::Begin("Model Info");

    if (currentModel && currentModel->isLoaded()) {
        ImGui::Text("File: %s", currentModel->getFileName().c_str());
        ImGui::Separator();
        ImGui::Text("Meshes: %zu", currentModel->getMeshCount());
        ImGui::Text("Vertices: %zu", currentModel->getVertexCount());
        ImGui::Text("Triangles: %zu", currentModel->getTriangleCount());
        ImGui::Separator();

        Vec3 center = currentModel->getCenter();
        Vec3 bboxMin = currentModel->getBoundingBoxMin();
        Vec3 bboxMax = currentModel->getBoundingBoxMax();

        ImGui::Text("Bounding Box:");
        ImGui::Text("  Min: %.3f, %.3f, %.3f", bboxMin.x, bboxMin.y, bboxMin.z);
        ImGui::Text("  Max: %.3f, %.3f, %.3f", bboxMax.x, bboxMax.y, bboxMax.z);
        ImGui::Text("  Center: %.3f, %.3f, %.3f", center.x, center.y, center.z);
        ImGui::Text("  Radius: %.3f", currentModel->getBoundingRadius());
    } else {
        ImGui::Text("No model loaded");
        ImGui::Text("Drag and drop a 3D file here");
    }

    ImGui::End();
}

void Application::renderSettings() {
    ImGui::Begin("Settings");

    const char* modes[] = { "Solid", "Wireframe", "Points" };
    int currentMode = static_cast<int>(renderMode);
    if (ImGui::Combo("Render Mode", &currentMode, modes, IM_ARRAYSIZE(modes))) {
        renderMode = static_cast<RenderMode>(currentMode);
    }

    ImGui::Checkbox("Show Grid", &showGrid);
    ImGui::Checkbox("Show Axes", &showAxes);

    ImGui::Separator();
    ImGui::Text("Background");
    ImGui::ColorEdit3("Background Color", &backgroundColor.x);

    ImGui::Separator();
    ImGui::Text("Camera");
    Vec3 camPos = camera->getPosition();
    ImGui::Text("Position: %.2f, %.2f, %.2f", camPos.x, camPos.y, camPos.z);
    ImGui::Text("Zoom: %.1f", camera->getZoom());

    if (ImGui::Button("Reset Camera")) {
        camera = std::make_unique<Camera>(Vec3(0.0f, 2.0f, 5.0f));
    }

    if (ImGui::Button("Focus on Model") && currentModel && currentModel->isLoaded()) {
        focusOnModel();
    }

    ImGui::End();
}

void Application::renderTransformControls() {
    if (!currentModel || !currentModel->isLoaded()) {
        return;
    }

    ImGui::Begin("Transform");

    ImGui::DragFloat3("Position", &modelPosition.x, 0.01f);
    ImGui::DragFloat3("Rotation", &modelRotation.x, 1.0f);
    ImGui::DragFloat3("Scale", &modelScale.x, 0.01f, 0.001f, 100.0f);

    if (ImGui::Button("Reset Transform")) {
        resetModelTransform();
    }

    ImGui::End();
}

void Application::renderLightControls() {
    ImGui::Begin("Lighting");

    ImGui::SliderFloat3("Light Position", &lightPos.x, -20.0f, 20.0f);
    ImGui::ColorEdit3("Light Color", &lightColor.x);

    ImGui::End();
}

void Application::renderRecentFiles() {
    if (recentFiles.empty()) {
        return;
    }

    ImGui::Begin("Recent Files");

    for (const auto& path : recentFiles) {
        fs::path p(path);
        if (ImGui::MenuItem(p.filename().string().c_str())) {
            loadModel(path);
        }
    }

    if (ImGui::Button("Clear History")) {
        recentFiles.clear();
    }

    ImGui::End();
}

void Application::openFileDialog() {
    std::vector<std::pair<std::string, std::string>> filters = {
        { "3D Models", "*.obj;*.fbx;*.gltf;*.glb;*.stl;*.ply;*.3ds" },
        { "All Files", "*.*" }
    };

    std::string path = FileDialog::openFile(filters);
    if (!path.empty()) {
        loadModel(path);
    }
}

void Application::loadModel(const std::string& path) {
    currentModel = std::make_unique<Model>();
    if (currentModel->loadFromFile(path)) {
        focusOnModel();
        resetModelTransform();
        addRecentFile(path);
        setStatusMessage("Loaded: " + fs::path(path).filename().string());
        std::cout << "Successfully loaded: " << path << std::endl;
    } else {
        currentModel.reset();
        setStatusMessage("Failed to load: " + fs::path(path).filename().string());
        std::cerr << "Failed to load: " << path << std::endl;
    }
}

void Application::focusOnModel() {
    if (currentModel && currentModel->isLoaded()) {
        Vec3 center = currentModel->getCenter();
        float radius = currentModel->getBoundingRadius();
        float distance = radius * 2.5f;
        camera->setPosition(center + Vec3(0.0f, distance * 0.5f, distance));
        camera->setTarget(center);
    }
}

void Application::resetModelTransform() {
    modelPosition = Vec3(0.0f);
    modelRotation = Vec3(0.0f);
    modelScale = Vec3(1.0f);
}

void Application::addRecentFile(const std::string& path) {
    auto it = std::find(recentFiles.begin(), recentFiles.end(), path);
    if (it != recentFiles.end()) {
        recentFiles.erase(it);
    }
    recentFiles.insert(recentFiles.begin(), path);
    if (recentFiles.size() > 10) {
        recentFiles.pop_back();
    }
}

void Application::setStatusMessage(const std::string& msg) {
    statusMessage = msg;
    statusTimer = 3.0f;
}

void Application::saveScreenshot() {
    std::vector<unsigned char> pixels(width * height * 3);
    glReadPixels(0, 0, width, height, GL_RGB, GL_UNSIGNED_BYTE, pixels.data());

    for (int y = 0; y < height / 2; ++y) {
        for (int x = 0; x < width * 3; ++x) {
            std::swap(pixels[y * width * 3 + x], pixels[(height - 1 - y) * width * 3 + x]);
        }
    }

    std::string filename = "screenshot_" + std::to_string(static_cast<int>(glfwGetTime())) + ".png";
    stbi_write_png(filename.c_str(), width, height, 3, pixels.data(), width * 3);
    setStatusMessage("Screenshot saved: " + filename);
}

void Application::shutdown() {
    ImGui_ImplOpenGL3_Shutdown();
    ImGui_ImplGlfw_Shutdown();
    ImGui::DestroyContext();

    if (window) {
        glfwDestroyWindow(window);
    }
    glfwTerminate();
}

void Application::framebufferSizeCallback(GLFWwindow* window, int width, int height) {
    Application* app = static_cast<Application*>(glfwGetWindowUserPointer(window));
    if (app) {
        app->width = width;
        app->height = height;
        glViewport(0, 0, width, height);
    }
}

void Application::mouseCallback(GLFWwindow* window, double xpos, double ypos) {
    Application* app = static_cast<Application*>(glfwGetWindowUserPointer(window));
    if (!app) return;

    if (ImGui::GetIO().WantCaptureMouse) return;

    if (app->firstMouse) {
        app->lastX = static_cast<float>(xpos);
        app->lastY = static_cast<float>(ypos);
        app->firstMouse = false;
    }

    float xoffset = static_cast<float>(xpos) - app->lastX;
    float yoffset = app->lastY - static_cast<float>(ypos);

    app->lastX = static_cast<float>(xpos);
    app->lastY = static_cast<float>(ypos);

    if (glfwGetMouseButton(window, GLFW_MOUSE_BUTTON_LEFT) == GLFW_PRESS) {
        app->camera->processMouseMovement(xoffset, yoffset);
    }

    if (glfwGetMouseButton(window, GLFW_MOUSE_BUTTON_RIGHT) == GLFW_PRESS) {
        float panSpeed = 0.01f;
        app->camera->processKeyboard(2, xoffset * panSpeed);
        app->camera->processKeyboard(4, -yoffset * panSpeed);
    }
}

void Application::scrollCallback(GLFWwindow* window, double xoffset, double yoffset) {
    Application* app = static_cast<Application*>(glfwGetWindowUserPointer(window));
    if (!app) return;

    if (ImGui::GetIO().WantCaptureMouse) return;

    app->camera->processMouseScroll(static_cast<float>(yoffset));
}

void Application::keyCallback(GLFWwindow* window, int key, int scancode, int action, int mods) {
    Application* app = static_cast<Application*>(glfwGetWindowUserPointer(window));
    if (!app) return;

    if (action == GLFW_PRESS) {
        switch (key) {
            case GLFW_KEY_T:
                app->renderMode = (app->renderMode == RenderMode::Wireframe) ?
                    RenderMode::Solid : RenderMode::Wireframe;
                break;
            case GLFW_KEY_F:
                app->focusOnModel();
                break;
            case GLFW_KEY_G:
                app->showGrid = !app->showGrid;
                break;
            case GLFW_KEY_X:
                app->showAxes = !app->showAxes;
                break;
            case GLFW_KEY_F12:
                app->saveScreenshot();
                break;
            case GLFW_KEY_O:
                if (mods & GLFW_MOD_CONTROL) {
                    app->openFileDialog();
                }
                break;
        }
    }
}

void Application::dropCallback(GLFWwindow* window, int count, const char** paths) {
    Application* app = static_cast<Application*>(glfwGetWindowUserPointer(window));
    if (!app) return;

    if (count > 0) {
        app->loadModel(paths[0]);
    }
}
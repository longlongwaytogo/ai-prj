@echo off
echo Setting up third-party libraries for 3DViewer...
echo.

set "BASE_DIR=%~dp0"
cd /d "%BASE_DIR%"

if not exist third_party mkdir third_party
cd third_party

echo Downloading GLFW...
if not exist glfw (
    git clone --depth 1 --branch 3.3.8 https://github.com/glfw/glfw.git glfw
) else (
    echo GLFW already exists, skipping...
)

echo Downloading GLAD...
if not exist glad (
    mkdir glad
    mkdir glad\include
    mkdir glad\src
    curl -L -o glad.zip "https://github.com/Dav1dde/glad/archive/refs/heads/glad2.zip"
    echo Please manually download GLAD from https://glad.dav1d.de/
    echo Select: Language=C/C++, Specification=OpenGL, glVersion=3.3, Profile=Core
    echo And copy glad.c to third_party/glad/src/ and glad/ folder to third_party/glad/include/
)

echo Downloading GLM...
if not exist glm (
    git clone --depth 1 --branch 0.9.9.8 https://github.com/g-truc/glm.git glm
) else (
    echo GLM already exists, skipping...
)

echo Downloading Assimp...
if not exist assimp (
    git clone --depth 1 --branch v5.2.5 https://github.com/assimp/assimp.git assimp
) else (
    echo Assimp already exists, skipping...
)

echo Downloading ImGui...
if not exist imgui (
    git clone --depth 1 --branch docking https://github.com/ocornut/imgui.git imgui
) else (
    echo ImGui already exists, skipping...
)

echo Downloading stb...
if not exist stb (
    git clone --depth 1 https://github.com/nothings/stb.git stb
) else (
    echo stb already exists, skipping...
)

echo.
echo Setup complete!
echo.
echo Next steps:
echo 1. Ensure GLAD files are properly placed
echo 2. Create build directory: mkdir build ^&^& cd build
echo 3. Run CMake: cmake ..
echo 4. Build: cmake --build . --config Release
echo.
pause
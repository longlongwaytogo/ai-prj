#!/bin/bash

set -e

echo "Setting up third-party libraries for 3DViewer..."

BASE_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
cd "$BASE_DIR"

mkdir -p third_party
cd third_party

if [ ! -d "glfw" ]; then
    echo "Downloading GLFW..."
    git clone --depth 1 --branch 3.3.8 https://github.com/glfw/glfw.git glfw
else
    echo "GLFW already exists, skipping..."
fi

if [ ! -d "glad" ]; then
    echo "Setting up GLAD..."
    mkdir -p glad/include/glad glad/include/KHR glad/src
    echo "Please download GLAD from https://glad.dav1d.de/"
    echo "Select: Language=C/C++, Specification=OpenGL, glVersion=3.3, Profile=Core"
fi

if [ ! -d "glm" ]; then
    echo "Downloading GLM..."
    git clone --depth 1 --branch 0.9.9.8 https://github.com/g-truc/glm.git glm
else
    echo "GLM already exists, skipping..."
fi

if [ ! -d "assimp" ]; then
    echo "Downloading Assimp..."
    git clone --depth 1 --branch v5.2.5 https://github.com/assimp/assimp.git assimp
else
    echo "Assimp already exists, skipping..."
fi

if [ ! -d "imgui" ]; then
    echo "Downloading ImGui..."
    git clone --depth 1 --branch docking https://github.com/ocornut/imgui.git imgui
else
    echo "ImGui already exists, skipping..."
fi

if [ ! -d "stb" ]; then
    echo "Downloading stb..."
    git clone --depth 1 https://github.com/nothings/stb.git stb
else
    echo "stb already exists, skipping..."
fi

echo ""
echo "Setup complete!"
echo ""
echo "Next steps:"
echo "1. Ensure GLAD files are properly placed"
echo "2. Create build directory: mkdir build && cd build"
echo "3. Run CMake: cmake .."
echo "4. Build: cmake --build . --config Release"
void Application::renderAxesWithLabels() {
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
    
    // Draw labels using ImGui
    float axisLength = axes->getLength();
    std::vector<std::pair<Vec3, std::string>> labels = {
        {Vec3(axisLength + 0.1f, 0.0f, 0.0f), "X"},
        {Vec3(0.0f, axisLength + 0.1f, 0.0f), "Y"},
        {Vec3(0.0f, 0.0f, axisLength + 0.1f), "Z"}
    };
    
    ImDrawList* drawList = ImGui::GetBackgroundDrawList();
    for (const auto& [worldPos, text] : labels) {
        Vec4 clipPos = projection * view * Vec4(worldPos, 1.0f);
        if (clipPos.w > 0.0f) {
            Vec3 ndcPos = Vec3(clipPos) / clipPos.w;
            ImVec2 screenPos(
                (ndcPos.x * 0.5f + 0.5f) * width,
                (1.0f - (ndcPos.y * 0.5f + 0.5f)) * height
            );
            
            Vec3 color = (text == "X") ? Vec3(1.0f, 0.0f, 0.0f) : 
                        (text == "Y") ? Vec3(0.0f, 1.0f, 0.0f) : 
                                        Vec3(0.0f, 0.0f, 1.0f);
            
            drawList->AddText(screenPos, IM_COL32(color.r * 255, color.g * 255, color.b * 255, 255), text.c_str());
        }
    }
}

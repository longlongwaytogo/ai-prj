#pragma once
#include "core/common.h"
#include <string>
#include <vector>
#include <functional>

enum class FileDialogType {
    Open,
    Save
};

class FileDialog {
public:
    static std::string openFile(const std::vector<std::pair<std::string, std::string>>& filters);
    static std::string saveFile(const std::vector<std::pair<std::string, std::string>>& filters);

    static bool isSupported() { return true; }

private:
    static std::string showDialog(FileDialogType type, const std::vector<std::pair<std::string, std::string>>& filters);
};
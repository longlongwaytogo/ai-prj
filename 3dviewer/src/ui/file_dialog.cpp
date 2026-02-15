#include "ui/file_dialog.h"
#include <windows.h>
#include <commdlg.h>
#include <sstream>

std::string FileDialog::openFile(const std::vector<std::pair<std::string, std::string>>& filters) {
    return showDialog(FileDialogType::Open, filters);
}

std::string FileDialog::saveFile(const std::vector<std::pair<std::string, std::string>>& filters) {
    return showDialog(FileDialogType::Save, filters);
}

std::string FileDialog::showDialog(FileDialogType type, const std::vector<std::pair<std::string, std::string>>& filters) {
    char filename[MAX_PATH] = {0};

    std::stringstream filterStr;
    for (const auto& filter : filters) {
        filterStr << filter.first << '\0' << filter.second << '\0';
    }
    filterStr << '\0';

    OPENFILENAMEA ofn;
    ZeroMemory(&ofn, sizeof(ofn));
    ofn.lStructSize = sizeof(ofn);
    ofn.hwndOwner = nullptr;
    ofn.lpstrFilter = filterStr.str().c_str();
    ofn.lpstrFile = filename;
    ofn.nMaxFile = MAX_PATH;
    ofn.Flags = OFN_EXPLORER | OFN_FILEMUSTEXIST | OFN_HIDEREADONLY;
    ofn.lpstrDefExt = "";

    BOOL result;
    if (type == FileDialogType::Open) {
        result = GetOpenFileNameA(&ofn);
    } else {
        ofn.Flags = OFN_EXPLORER | OFN_OVERWRITEPROMPT | OFN_HIDEREADONLY;
        result = GetSaveFileNameA(&ofn);
    }

    if (result) {
        return std::string(filename);
    }

    return "";
}
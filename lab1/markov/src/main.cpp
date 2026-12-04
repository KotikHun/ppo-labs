#include <iostream>
#include <string>   // Добавлено, так как используется std::string

// Подключаем windows.h ТОЛЬКО если собираем на Windows
#ifdef _WIN32
    #include <windows.h>
#endif

#include "ConsoleMenu.h"

using namespace std;

namespace {

void configureConsoleEncoding() {
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
#endif
}

void parseArgs(int argc, char* argv[], string& filePath, bool& logMode) {
    for (int i = 1; i < argc; ++i) {
        string arg = argv[i];
        if (arg == "-log") {
            logMode = true;
        } else {
            filePath = arg;
        }
    }
}

} // namespace

int main(int argc, char* argv[]) {
    configureConsoleEncoding();
    ConsoleMenu menu;
    string filePath;
    bool logMode = false;
    parseArgs(argc, argv, filePath, logMode);

    if (!filePath.empty()) {
        menu.loadFromFile(filePath);
        menu.setLogMode(logMode);
        menu.runWithLog();
        return 0;
    }
    menu.runInteractive();
    return 0;
}
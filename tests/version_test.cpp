#include <sophon/version.hpp>

#include <cstring>
#include <iostream>

int main() {
    if (std::strcmp(sophon::kProjectName, "Sophon") != 0) {
        std::cerr << "unexpected project name: " << sophon::kProjectName << "\n";
        return 1;
    }
    if (std::strcmp(sophon::kVersion, "0.1.0") != 0) {
        std::cerr << "unexpected version: " << sophon::kVersion << "\n";
        return 1;
    }
    std::cout << "sophon.version: ok\n";
    return 0;
}

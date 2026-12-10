#include <sophon/version.hpp>

#include <cassert>
#include <cstring>
#include <iostream>

int main() {
    assert(std::strcmp(sophon::kProjectName, "Sophon") == 0);
    assert(std::strcmp(sophon::kVersion, "0.1.0") == 0);
    std::cout << "sophon.version: ok\n";
    return 0;
}

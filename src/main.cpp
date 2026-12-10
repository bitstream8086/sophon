#include <sophon/version.hpp>

#include <iostream>
#include <string_view>

namespace {

void print_help() {
    std::cout
        << "Sophon " << sophon::kVersion << "\n"
        << "An on-demand personal learning and systems application.\n\n"
        << "Usage: sophon [options]\n\n"
        << "Options:\n"
        << "  --version   Print version and exit\n"
        << "  --help      Print this help and exit\n";
}

}  // namespace

int main(int argc, char** argv) {
    for (int i = 1; i < argc; ++i) {
        const std::string_view arg(argv[i]);
        if (arg == "--version") {
            std::cout << sophon::kProjectName << " " << sophon::kVersion << "\n";
            return 0;
        }
        if (arg == "--help" || arg == "-h") {
            print_help();
            return 0;
        }
        std::cerr << "Unknown option: " << arg << "\n";
        return 2;
    }
    print_help();
    return 0;
}

#define ADAPTIVE_TASKBAR_MORPH_LOGIC_TEST
#include "../mods/adaptive-taskbar-morph.wh.cpp"

#include <cstdlib>
#include <iostream>

namespace {

void Expect(bool condition, const char* message) {
    if (!condition) {
        std::cerr << "FAILED: " << message << '\n';
        std::exit(1);
    }
}

}  // namespace

int main() {
    using adaptive_taskbar_morph::AdaptiveProfile;

    Expect(static_cast<int>(AdaptiveProfile::Subtle) !=
               static_cast<int>(AdaptiveProfile::Balanced),
           "Subtle and Balanced profiles are distinct");
    Expect(static_cast<int>(AdaptiveProfile::Balanced) !=
               static_cast<int>(AdaptiveProfile::Vibrant),
           "Balanced and Vibrant profiles are distinct");

    Expect(adaptive_taskbar_morph::GetDefaultAdaptiveProfile() ==
               AdaptiveProfile::Balanced,
           "Balanced is the default adaptive profile");

    std::cout << "adaptive-taskbar-morph palette tests passed\n";
    return 0;
}

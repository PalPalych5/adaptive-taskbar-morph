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
    using adaptive_taskbar_morph::ForegroundDiagnosticOverride;
    using adaptive_taskbar_morph::VisualMode;

    Expect(static_cast<int>(ForegroundDiagnosticOverride::Automatic) !=
               static_cast<int>(ForegroundDiagnosticOverride::Light),
           "Automatic and Light foreground overrides are distinct");
    Expect(static_cast<int>(ForegroundDiagnosticOverride::Light) !=
               static_cast<int>(ForegroundDiagnosticOverride::Dark),
           "Light and Dark foreground overrides are distinct");

    Expect(adaptive_taskbar_morph::GetDefaultForegroundDiagnosticOverride() ==
               ForegroundDiagnosticOverride::Automatic,
           "Automatic is the default foreground diagnostic override");

    // Pure UsesAdaptiveForeground contracts
    Expect(adaptive_taskbar_morph::UsesAdaptiveForeground(
               VisualMode::Transparent, true),
           "Transparent mode with automatic foreground uses adaptive input");
    Expect(!adaptive_taskbar_morph::UsesAdaptiveForeground(
                VisualMode::Transparent, false),
           "Transparent mode with static/manual foreground does not use adaptive input");
    Expect(adaptive_taskbar_morph::UsesAdaptiveForeground(
               VisualMode::AdaptiveColorOnly, true),
           "AdaptiveColorOnly with automatic foreground uses adaptive input");
    Expect(adaptive_taskbar_morph::UsesAdaptiveForeground(
               VisualMode::FullBar, true, true),
           "FullBar with adaptive color and automatic foreground uses adaptive input");
    Expect(!adaptive_taskbar_morph::UsesAdaptiveForeground(
                VisualMode::Capsules, true, false),
           "Capsules with static tint does not use adaptive foreground input");
    Expect(!adaptive_taskbar_morph::UsesAdaptiveForeground(
                VisualMode::WindowsDefault, true),
           "WindowsDefault does not use adaptive foreground input");

    std::cout << "adaptive-taskbar-morph contrast tests passed\n";
    return 0;
}

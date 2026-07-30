#define ADAPTIVE_TASKBAR_MORPH_LOGIC_TEST
#include "../mods/adaptive-taskbar-morph.wh.cpp"

#include <array>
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
    using adaptive_taskbar_morph::Preset;
    using adaptive_taskbar_morph::Scene;
    using adaptive_taskbar_morph::SceneMode;
    using adaptive_taskbar_morph::VisualMode;

    Expect(adaptive_taskbar_morph::IsAllowedTaskbarClassName(
               L"Shell_TrayWnd"),
           "the primary taskbar class is an allowed visual target");
    Expect(adaptive_taskbar_morph::IsAllowedTaskbarClassName(
               L"shell_secondarytraywnd"),
           "the secondary taskbar class is matched case-insensitively");
    Expect(!adaptive_taskbar_morph::IsAllowedTaskbarClassName(
               L"Chrome_WidgetWin_1"),
           "a Chromium application window is not an allowed visual target");
    Expect(!adaptive_taskbar_morph::IsAllowedTaskbarClassName(
               L"ApplicationFrameWindow"),
           "an application frame is not an allowed visual target");
    Expect(!adaptive_taskbar_morph::IsAllowedTaskbarClassName(nullptr),
           "a missing class name is not an allowed visual target");

    Expect(adaptive_taskbar_morph::ResolveScene(false, false, false) ==
               Scene::Desktop,
           "no eligible windows resolves to Desktop");
    Expect(adaptive_taskbar_morph::ResolveScene(true, false, false) ==
               Scene::Windowed,
           "a normal window resolves to Windowed");
    Expect(adaptive_taskbar_morph::ResolveScene(true, true, false) ==
               Scene::Maximized,
           "Maximized takes priority over Windowed");
    Expect(adaptive_taskbar_morph::ResolveScene(true, true, true) ==
               Scene::Desktop,
           "special views force Desktop");

    Expect(adaptive_taskbar_morph::ResolveVisualMode(
               Preset::AdaptiveMorph, Scene::Desktop, SceneMode::UsePreset) ==
               VisualMode::Capsules,
           "Adaptive Morph uses capsules on Desktop");
    Expect(adaptive_taskbar_morph::ResolveVisualMode(
               Preset::AdaptiveMorph, Scene::Windowed, SceneMode::UsePreset) ==
               VisualMode::Capsules,
           "Adaptive Morph uses capsules for Windowed");
    Expect(adaptive_taskbar_morph::ResolveVisualMode(
               Preset::AdaptiveMorph, Scene::Maximized, SceneMode::UsePreset) ==
               VisualMode::FullBar,
           "Adaptive Morph uses a full bar for Maximized");

    Expect(adaptive_taskbar_morph::ResolveVisualMode(
               Preset::Minimal, Scene::Desktop, SceneMode::UsePreset) ==
               VisualMode::Transparent,
           "Minimal is transparent on Desktop");
    Expect(adaptive_taskbar_morph::ResolveVisualMode(
               Preset::Minimal, Scene::Windowed, SceneMode::UsePreset) ==
               VisualMode::Capsules,
           "Minimal uses capsules for Windowed");
    Expect(adaptive_taskbar_morph::ResolveVisualMode(
               Preset::Minimal, Scene::Maximized, SceneMode::UsePreset) ==
               VisualMode::FullBar,
           "Minimal uses a full bar for Maximized");

    Expect(adaptive_taskbar_morph::ResolveVisualMode(
               Preset::AlwaysCapsules, Scene::Maximized,
               SceneMode::UsePreset) == VisualMode::Capsules,
           "Always Capsules ignores scene");
    Expect(adaptive_taskbar_morph::ResolveVisualMode(
               Preset::AlwaysFullBar, Scene::Desktop, SceneMode::UsePreset) ==
               VisualMode::FullBar,
           "Always Full Bar ignores scene");

    Expect(adaptive_taskbar_morph::ResolveVisualMode(
               Preset::AdaptiveMorph, Scene::Maximized, SceneMode::Transparent) ==
               VisualMode::Transparent,
           "an explicit scene mode overrides the preset");
    Expect(adaptive_taskbar_morph::ResolveVisualMode(
               Preset::Minimal, Scene::Desktop, SceneMode::WindowsDefault) ==
               VisualMode::WindowsDefault,
           "Windows default is a selectable override");

    constexpr std::array explicitModes{
        std::pair{SceneMode::Capsules, VisualMode::Capsules},
        std::pair{SceneMode::FullBar, VisualMode::FullBar},
        std::pair{SceneMode::WindowsDefault, VisualMode::WindowsDefault},
        std::pair{SceneMode::Transparent, VisualMode::Transparent},
    };
    constexpr std::array scenes{
        Scene::Desktop,
        Scene::Windowed,
        Scene::Maximized,
    };
    for (auto scene : scenes) {
        for (auto [sceneMode, visualMode] : explicitModes) {
            Expect(adaptive_taskbar_morph::ResolveVisualMode(
                       Preset::AdaptiveMorph, scene, sceneMode) == visualMode,
                   "each explicit mode overrides each scene");
        }
    }

    std::cout << "adaptive-taskbar-morph logic tests passed\n";
    return 0;
}

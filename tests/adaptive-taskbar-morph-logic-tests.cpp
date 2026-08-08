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
    using adaptive_taskbar_morph::AnimationPolicy;
    using adaptive_taskbar_morph::FullscreenBehavior;
    using adaptive_taskbar_morph::Preset;
    using adaptive_taskbar_morph::Scene;
    using adaptive_taskbar_morph::SceneMode;
    using adaptive_taskbar_morph::TopLineStyle;
    using adaptive_taskbar_morph::VisualMode;
    using adaptive_taskbar_morph::WindowSceneInput;

    // Safety checks for taskbar class names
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

    // Scene Resolution Contracts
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

    // Fullscreen behavior contracts (ignored by default)
    Expect(adaptive_taskbar_morph::ResolveScene(
               false, false, false, true, FullscreenBehavior::Ignore) ==
               Scene::Desktop,
           "fullscreen window is ignored by default and resolves to Desktop");
    Expect(adaptive_taskbar_morph::ResolveScene(
               false, false, false, true, FullscreenBehavior::UseMaximized) ==
               Scene::Maximized,
           "fullscreen window resolves to Maximized when UseMaximized is selected");
    Expect(adaptive_taskbar_morph::ResolveScene(
               true, false, false, true, FullscreenBehavior::Ignore) ==
               Scene::Windowed,
           "fullscreen window ignored leaves normal window to resolve to Windowed");

    // Excluded windows absent from scene inputs contract
    constexpr WindowSceneInput inputsWithExcluded[] = {
        {/*isWindowed=*/true, /*isMaximized=*/false, /*isFullscreen=*/false, /*isExcluded=*/true},
        {/*isWindowed=*/false, /*isMaximized=*/true, /*isFullscreen=*/false, /*isExcluded=*/true},
    };
    Expect(adaptive_taskbar_morph::ResolveSceneFromInputs(
               inputsWithExcluded, 2, false, FullscreenBehavior::Ignore) ==
               Scene::Desktop,
           "excluded windows are absent from scene inputs and resolve to Desktop");

    constexpr WindowSceneInput inputsWithNormalAndExcludedMaximized[] = {
        {/*isWindowed=*/true, /*isMaximized=*/false, /*isFullscreen=*/false, /*isExcluded=*/false},
        {/*isWindowed=*/false, /*isMaximized=*/true, /*isFullscreen=*/false, /*isExcluded=*/true},
    };
    Expect(adaptive_taskbar_morph::ResolveSceneFromInputs(
               inputsWithNormalAndExcludedMaximized, 2, false, FullscreenBehavior::Ignore) ==
               Scene::Windowed,
           "excluded maximized window is ignored leaving non-excluded windowed window");

    // Fullscreen regression tests with overlapping flags and eligible windows
    constexpr WindowSceneInput fullscreenWithOverlappingFlags[] = {
        {/*isWindowed=*/true, /*isMaximized=*/true, /*isFullscreen=*/true, /*isExcluded=*/false},
    };
    Expect(adaptive_taskbar_morph::ResolveSceneFromInputs(
               fullscreenWithOverlappingFlags, 1, false, FullscreenBehavior::Ignore) ==
               Scene::Desktop,
           "fullscreen input with overlapping flags is skipped entirely when ignored");
    Expect(adaptive_taskbar_morph::ResolveSceneFromInputs(
               fullscreenWithOverlappingFlags, 1, false, FullscreenBehavior::UseMaximized) ==
               Scene::Maximized,
           "fullscreen input with overlapping flags contributes as Maximized when UseMaximized selected");

    constexpr WindowSceneInput fullscreenAndNormalWindow[] = {
        {/*isWindowed=*/true, /*isMaximized=*/true, /*isFullscreen=*/true, /*isExcluded=*/false},
        {/*isWindowed=*/true, /*isMaximized=*/false, /*isFullscreen=*/false, /*isExcluded=*/false},
    };
    Expect(adaptive_taskbar_morph::ResolveSceneFromInputs(
               fullscreenAndNormalWindow, 2, false, FullscreenBehavior::Ignore) ==
               Scene::Windowed,
           "ignored fullscreen input is skipped entirely leaving ordinary windowed window");
    Expect(adaptive_taskbar_morph::ResolveSceneFromInputs(
               fullscreenAndNormalWindow, 2, false, FullscreenBehavior::UseMaximized) ==
               Scene::Maximized,
           "fullscreen input contributes as Maximized when UseMaximized selected alongside ordinary window");

    // All 5 presets mapped across all 3 scenes:
    // 1. Adaptive Morph: Capsules / Capsules / FullBar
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

    // 2. Adaptive Color Only: AdaptiveColorOnly / AdaptiveColorOnly / AdaptiveColorOnly
    Expect(adaptive_taskbar_morph::ResolveVisualMode(
               Preset::AdaptiveColorOnly, Scene::Desktop, SceneMode::UsePreset) ==
               VisualMode::AdaptiveColorOnly,
           "Adaptive Color Only uses AdaptiveColorOnly on Desktop");
    Expect(adaptive_taskbar_morph::ResolveVisualMode(
               Preset::AdaptiveColorOnly, Scene::Windowed, SceneMode::UsePreset) ==
               VisualMode::AdaptiveColorOnly,
           "Adaptive Color Only uses AdaptiveColorOnly for Windowed");
    Expect(adaptive_taskbar_morph::ResolveVisualMode(
               Preset::AdaptiveColorOnly, Scene::Maximized, SceneMode::UsePreset) ==
               VisualMode::AdaptiveColorOnly,
           "Adaptive Color Only uses AdaptiveColorOnly for Maximized");

    // 3. Minimal: Transparent / Transparent / FullBar
    Expect(adaptive_taskbar_morph::ResolveVisualMode(
               Preset::Minimal, Scene::Desktop, SceneMode::UsePreset) ==
               VisualMode::Transparent,
           "Minimal is transparent on Desktop");
    Expect(adaptive_taskbar_morph::ResolveVisualMode(
               Preset::Minimal, Scene::Windowed, SceneMode::UsePreset) ==
               VisualMode::Transparent,
           "Minimal is transparent for Windowed");
    Expect(adaptive_taskbar_morph::ResolveVisualMode(
               Preset::Minimal, Scene::Maximized, SceneMode::UsePreset) ==
               VisualMode::FullBar,
           "Minimal uses a full bar for Maximized");

    // 4. Always Capsules: Capsules / Capsules / Capsules
    Expect(adaptive_taskbar_morph::ResolveVisualMode(
               Preset::AlwaysCapsules, Scene::Desktop, SceneMode::UsePreset) ==
               VisualMode::Capsules,
           "Always Capsules is Capsules on Desktop");
    Expect(adaptive_taskbar_morph::ResolveVisualMode(
               Preset::AlwaysCapsules, Scene::Windowed, SceneMode::UsePreset) ==
               VisualMode::Capsules,
           "Always Capsules is Capsules on Windowed");
    Expect(adaptive_taskbar_morph::ResolveVisualMode(
               Preset::AlwaysCapsules, Scene::Maximized, SceneMode::UsePreset) ==
               VisualMode::Capsules,
           "Always Capsules is Capsules on Maximized");

    // 5. Always Full bar: FullBar / FullBar / FullBar
    Expect(adaptive_taskbar_morph::ResolveVisualMode(
               Preset::AlwaysFullBar, Scene::Desktop, SceneMode::UsePreset) ==
               VisualMode::FullBar,
           "Always Full Bar is FullBar on Desktop");
    Expect(adaptive_taskbar_morph::ResolveVisualMode(
               Preset::AlwaysFullBar, Scene::Windowed, SceneMode::UsePreset) ==
               VisualMode::FullBar,
           "Always Full Bar is FullBar on Windowed");
    Expect(adaptive_taskbar_morph::ResolveVisualMode(
               Preset::AlwaysFullBar, Scene::Maximized, SceneMode::UsePreset) ==
               VisualMode::FullBar,
           "Always Full Bar is FullBar on Maximized");

    // Explicit Scene Overrides
    constexpr std::array explicitModes{
        std::pair{SceneMode::Capsules, VisualMode::Capsules},
        std::pair{SceneMode::FullBar, VisualMode::FullBar},
        std::pair{SceneMode::AdaptiveColorOnly, VisualMode::AdaptiveColorOnly},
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

    // TopLineStyle enum values
    Expect(static_cast<int>(TopLineStyle::Neutral) != static_cast<int>(TopLineStyle::Adaptive),
           "Neutral and Adaptive line styles are distinct");
    Expect(static_cast<int>(TopLineStyle::Adaptive) != static_cast<int>(TopLineStyle::AdaptiveGlow),
           "Adaptive and AdaptiveGlow line styles are distinct");
    Expect(static_cast<int>(TopLineStyle::AdaptiveGlow) != static_cast<int>(TopLineStyle::None),
           "AdaptiveGlow and None line styles are distinct");

    // AnimationPolicy enum values
    Expect(static_cast<int>(AnimationPolicy::FollowWindows) != static_cast<int>(AnimationPolicy::Always),
           "FollowWindows and Always animation policies are distinct");
    Expect(static_cast<int>(AnimationPolicy::Always) != static_cast<int>(AnimationPolicy::Off),
           "Always and Off animation policies are distinct");

    // Pure UsesAdaptiveInput behavior contracts:
    // Background input
    Expect(adaptive_taskbar_morph::UsesAdaptiveInput(
               VisualMode::AdaptiveColorOnly, TopLineStyle::Neutral, false, false),
           "AdaptiveColorOnly uses adaptive input for background");
    Expect(adaptive_taskbar_morph::UsesAdaptiveInput(
               VisualMode::FullBar, TopLineStyle::Neutral, false, true),
           "FullBar with adaptive color mode uses adaptive input");
    Expect(!adaptive_taskbar_morph::UsesAdaptiveInput(
                VisualMode::FullBar, TopLineStyle::Neutral, false, false),
           "FullBar with static color mode and neutral line does not use adaptive input");

    // Line input
    Expect(adaptive_taskbar_morph::UsesAdaptiveInput(
               VisualMode::Capsules, TopLineStyle::Adaptive, false, false),
           "Capsules with Adaptive top line uses adaptive input");
    Expect(adaptive_taskbar_morph::UsesAdaptiveInput(
               VisualMode::Capsules, TopLineStyle::AdaptiveGlow, false, false),
           "Capsules with AdaptiveGlow top line uses adaptive input");
    Expect(!adaptive_taskbar_morph::UsesAdaptiveInput(
                VisualMode::Capsules, TopLineStyle::Neutral, false, false),
           "Capsules with Neutral line and static foreground does not use adaptive input");

    // Transparent foreground input
    Expect(adaptive_taskbar_morph::UsesAdaptiveInput(
               VisualMode::Transparent, TopLineStyle::None, true, false),
           "Transparent with automatic foreground uses adaptive input");
    Expect(!adaptive_taskbar_morph::UsesAdaptiveInput(
                VisualMode::Transparent, TopLineStyle::None, false, false),
           "Transparent without automatic foreground and line None does not use adaptive input");

    // Windows Default suppresses all adaptive input and line
    Expect(!adaptive_taskbar_morph::UsesAdaptiveInput(
                VisualMode::WindowsDefault, TopLineStyle::AdaptiveGlow, true, true),
           "WindowsDefault suppresses adaptive input regardless of top line or foreground");

    std::cout << "adaptive-taskbar-morph logic tests passed\n";
    return 0;
}

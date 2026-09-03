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
    using adaptive_taskbar_morph::CapturedPropertyState;
    using adaptive_taskbar_morph::FullscreenBehavior;
    using adaptive_taskbar_morph::PropertyRestoreAction;
    using adaptive_taskbar_morph::Preset;
    using adaptive_taskbar_morph::Scene;
    using adaptive_taskbar_morph::SceneMode;
    using adaptive_taskbar_morph::TopLineStyle;
    using adaptive_taskbar_morph::VisualMode;
    using adaptive_taskbar_morph::WindowSceneInput;

    // Reversible dependency-property ownership contract.
    CapturedPropertyState absentLocalValue;
    Expect(absentLocalValue.Capture(false),
           "an absent local value can be captured");
    Expect(absentLocalValue.restoreAction == PropertyRestoreAction::ClearValue,
           "an absent local value restores with ClearValue");
    Expect(absentLocalValue.FinishWrite(true) &&
               absentLocalValue.NeedsRestore(),
           "ownership begins only after a successful write");
    Expect(absentLocalValue.FinishRestore(true) &&
               !absentLocalValue.NeedsRestore(),
           "a successful restore releases ownership");
    Expect(absentLocalValue.FinishRestore(true),
           "a repeated restore is an idempotent no-op");

    CapturedPropertyState existingLocalValue;
    Expect(existingLocalValue.Capture(true),
           "an existing local value can be captured");
    Expect(existingLocalValue.restoreAction == PropertyRestoreAction::SetValue,
           "an existing local value restores with SetValue");
    Expect(!existingLocalValue.FinishWrite(false) &&
               !existingLocalValue.NeedsRestore(),
           "a failed write never claims ownership");

    CapturedPropertyState unsupportedProperty;
    Expect(!unsupportedProperty.Capture(true, false) &&
               !unsupportedProperty.CanWrite(),
           "an unsupported property refuses capture and writes");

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

    // --- Slice 2 Settings Parsing and Fallback Tests ---
    using adaptive_taskbar_morph::AdaptiveProfile;
    using adaptive_taskbar_morph::ForegroundDiagnosticOverride;
    using adaptive_taskbar_morph::SceneTopLineStyle;

    // Preset parsing & fallback
    Expect(adaptive_taskbar_morph::ParsePreset(L"adaptiveMorph") == Preset::AdaptiveMorph, "ParsePreset adaptiveMorph");
    Expect(adaptive_taskbar_morph::ParsePreset(L"adaptiveColorOnly") == Preset::AdaptiveColorOnly, "ParsePreset adaptiveColorOnly");
    Expect(adaptive_taskbar_morph::ParsePreset(L"minimal") == Preset::Minimal, "ParsePreset minimal");
    Expect(adaptive_taskbar_morph::ParsePreset(L"alwaysCapsules") == Preset::AlwaysCapsules, "ParsePreset alwaysCapsules");
    Expect(adaptive_taskbar_morph::ParsePreset(L"alwaysFullBar") == Preset::AlwaysFullBar, "ParsePreset alwaysFullBar");
    Expect(adaptive_taskbar_morph::ParsePreset(L"unknown") == Preset::AdaptiveMorph, "ParsePreset fallback on invalid string");
    Expect(adaptive_taskbar_morph::ParsePreset(nullptr) == Preset::AdaptiveMorph, "ParsePreset fallback on nullptr");

    // SceneMode parsing & fallback
    Expect(adaptive_taskbar_morph::ParseSceneMode(L"usePreset") == SceneMode::UsePreset, "ParseSceneMode usePreset");
    Expect(adaptive_taskbar_morph::ParseSceneMode(L"capsules") == SceneMode::Capsules, "ParseSceneMode capsules");
    Expect(adaptive_taskbar_morph::ParseSceneMode(L"fullBar") == SceneMode::FullBar, "ParseSceneMode fullBar");
    Expect(adaptive_taskbar_morph::ParseSceneMode(L"adaptiveColorOnly") == SceneMode::AdaptiveColorOnly, "ParseSceneMode adaptiveColorOnly");
    Expect(adaptive_taskbar_morph::ParseSceneMode(L"windowsDefault") == SceneMode::WindowsDefault, "ParseSceneMode windowsDefault");
    Expect(adaptive_taskbar_morph::ParseSceneMode(L"transparent") == SceneMode::Transparent, "ParseSceneMode transparent");
    Expect(adaptive_taskbar_morph::ParseSceneMode(L"unknown") == SceneMode::UsePreset, "ParseSceneMode fallback on invalid string");
    Expect(adaptive_taskbar_morph::ParseSceneMode(nullptr) == SceneMode::UsePreset, "ParseSceneMode fallback on nullptr");

    // AdaptiveProfile parsing & legacy strength migration
    Expect(adaptive_taskbar_morph::ParseAdaptiveProfile(L"balanced") == AdaptiveProfile::Balanced, "ParseAdaptiveProfile balanced");
    Expect(adaptive_taskbar_morph::ParseAdaptiveProfile(L"subtle") == AdaptiveProfile::Subtle, "ParseAdaptiveProfile subtle");
    Expect(adaptive_taskbar_morph::ParseAdaptiveProfile(L"vibrant") == AdaptiveProfile::Vibrant, "ParseAdaptiveProfile vibrant");
    Expect(adaptive_taskbar_morph::ParseAdaptiveProfile(L"unknown") == AdaptiveProfile::Balanced, "ParseAdaptiveProfile fallback on invalid string");
    Expect(adaptive_taskbar_morph::ParseAdaptiveProfile(nullptr) == AdaptiveProfile::Balanced, "ParseAdaptiveProfile fallback on nullptr");

    Expect(adaptive_taskbar_morph::ParseAdaptiveProfileWithLegacyFallback(nullptr, true, 20) == AdaptiveProfile::Subtle, "Legacy strength 20 maps to Subtle");
    Expect(adaptive_taskbar_morph::ParseAdaptiveProfileWithLegacyFallback(nullptr, true, 65) == AdaptiveProfile::Balanced, "Legacy strength 65 maps to Balanced");
    Expect(adaptive_taskbar_morph::ParseAdaptiveProfileWithLegacyFallback(nullptr, true, 100) == AdaptiveProfile::Vibrant, "Legacy strength 100 maps to Vibrant");
    Expect(adaptive_taskbar_morph::ParseAdaptiveProfileWithLegacyFallback(nullptr, true, 0) == AdaptiveProfile::Balanced, "Legacy strength 0 maps to Balanced");
    Expect(adaptive_taskbar_morph::ParseAdaptiveProfileWithLegacyFallback(nullptr, false, 0) == AdaptiveProfile::Balanced, "Missing legacy strength maps to Balanced");
    Expect(adaptive_taskbar_morph::ParseAdaptiveProfileWithLegacyFallback(L"subtle", true, 100) == AdaptiveProfile::Subtle, "Explicit valid profile subtle takes precedence over legacy strength 100");
    Expect(adaptive_taskbar_morph::ParseAdaptiveProfileWithLegacyFallback(L"invalid", true, 20) == AdaptiveProfile::Balanced, "Explicit invalid profile falls back to Balanced ignoring legacy");

    // TopLineStyle parsing & fallback
    Expect(adaptive_taskbar_morph::ParseTopLineStyle(L"neutral") == TopLineStyle::Neutral, "ParseTopLineStyle neutral");
    Expect(adaptive_taskbar_morph::ParseTopLineStyle(L"adaptive") == TopLineStyle::Adaptive, "ParseTopLineStyle adaptive");
    Expect(adaptive_taskbar_morph::ParseTopLineStyle(L"adaptiveGlow") == TopLineStyle::AdaptiveGlow, "ParseTopLineStyle adaptiveGlow");
    Expect(adaptive_taskbar_morph::ParseTopLineStyle(L"none") == TopLineStyle::None, "ParseTopLineStyle none");
    Expect(adaptive_taskbar_morph::ParseTopLineStyle(L"unknown") == TopLineStyle::Neutral, "ParseTopLineStyle fallback on invalid string");
    Expect(adaptive_taskbar_morph::ParseTopLineStyle(nullptr) == TopLineStyle::Neutral, "ParseTopLineStyle fallback on nullptr");

    // SceneTopLineStyle parsing & override resolution
    Expect(adaptive_taskbar_morph::ParseSceneTopLineStyle(L"useGlobal") == SceneTopLineStyle::UseGlobal, "ParseSceneTopLineStyle useGlobal");
    Expect(adaptive_taskbar_morph::ParseSceneTopLineStyle(L"adaptive") == SceneTopLineStyle::Adaptive, "ParseSceneTopLineStyle adaptive");
    Expect(adaptive_taskbar_morph::ParseSceneTopLineStyle(L"unknown") == SceneTopLineStyle::UseGlobal, "ParseSceneTopLineStyle fallback on invalid string");
    Expect(adaptive_taskbar_morph::ParseSceneTopLineStyle(nullptr) == SceneTopLineStyle::UseGlobal, "ParseSceneTopLineStyle fallback on nullptr");
    Expect(adaptive_taskbar_morph::ResolveTopLineStyle(TopLineStyle::Neutral, SceneTopLineStyle::UseGlobal) == TopLineStyle::Neutral, "ResolveTopLineStyle useGlobal");
    Expect(adaptive_taskbar_morph::ResolveTopLineStyle(TopLineStyle::Neutral, SceneTopLineStyle::AdaptiveGlow) == TopLineStyle::AdaptiveGlow, "ResolveTopLineStyle override");

    // AnimationPolicy parsing & legacy migration
    Expect(adaptive_taskbar_morph::ParseAnimationPolicy(L"followWindows") == AnimationPolicy::FollowWindows, "ParseAnimationPolicy followWindows");
    Expect(adaptive_taskbar_morph::ParseAnimationPolicy(L"always") == AnimationPolicy::Always, "ParseAnimationPolicy always");
    Expect(adaptive_taskbar_morph::ParseAnimationPolicy(L"off") == AnimationPolicy::Off, "ParseAnimationPolicy off");
    Expect(adaptive_taskbar_morph::ParseAnimationPolicy(L"unknown") == AnimationPolicy::FollowWindows, "ParseAnimationPolicy fallback on invalid string");
    Expect(adaptive_taskbar_morph::ParseAnimationPolicy(nullptr) == AnimationPolicy::FollowWindows, "ParseAnimationPolicy fallback on nullptr");
    Expect(adaptive_taskbar_morph::ParseAnimationPolicyWithLegacyFallback(nullptr, true, false) == AnimationPolicy::Off, "Legacy enableAnimation=false maps to Off");
    Expect(adaptive_taskbar_morph::ParseAnimationPolicyWithLegacyFallback(nullptr, true, true) == AnimationPolicy::FollowWindows, "Legacy enableAnimation=true maps to FollowWindows");
    Expect(adaptive_taskbar_morph::ParseAnimationPolicyWithLegacyFallback(L"always", true, false) == AnimationPolicy::Always, "Explicit policy takes precedence over legacy setting");
    Expect(adaptive_taskbar_morph::ParseAnimationPolicyWithLegacyFallback(L"invalid", true, false) == AnimationPolicy::FollowWindows, "Non-empty invalid explicit policy with legacy false returns FollowWindows");

    // FullscreenBehavior parsing & fallback
    Expect(adaptive_taskbar_morph::ParseFullscreenBehavior(L"ignore") == FullscreenBehavior::Ignore, "ParseFullscreenBehavior ignore");
    Expect(adaptive_taskbar_morph::ParseFullscreenBehavior(L"useMaximizedProfile") == FullscreenBehavior::UseMaximized, "ParseFullscreenBehavior useMaximizedProfile");
    Expect(adaptive_taskbar_morph::ParseFullscreenBehavior(L"useMaximized") == FullscreenBehavior::UseMaximized, "ParseFullscreenBehavior useMaximized");
    Expect(adaptive_taskbar_morph::ParseFullscreenBehavior(L"unknown") == FullscreenBehavior::Ignore, "ParseFullscreenBehavior fallback on invalid string");
    Expect(adaptive_taskbar_morph::ParseFullscreenBehavior(nullptr) == FullscreenBehavior::Ignore, "ParseFullscreenBehavior fallback on nullptr");

    // ForegroundDiagnosticOverride parsing & fallback
    Expect(adaptive_taskbar_morph::ParseForegroundDiagnosticOverride(L"automatic") == ForegroundDiagnosticOverride::Automatic, "ParseForegroundDiagnosticOverride automatic");
    Expect(adaptive_taskbar_morph::ParseForegroundDiagnosticOverride(L"light") == ForegroundDiagnosticOverride::Light, "ParseForegroundDiagnosticOverride light");
    Expect(adaptive_taskbar_morph::ParseForegroundDiagnosticOverride(L"dark") == ForegroundDiagnosticOverride::Dark, "ParseForegroundDiagnosticOverride dark");
    Expect(adaptive_taskbar_morph::ParseForegroundDiagnosticOverride(L"unknown") == ForegroundDiagnosticOverride::Automatic, "ParseForegroundDiagnosticOverride fallback on invalid string");
    Expect(adaptive_taskbar_morph::ParseForegroundDiagnosticOverride(nullptr) == ForegroundDiagnosticOverride::Automatic, "ParseForegroundDiagnosticOverride fallback on nullptr");

    // Clamping defaults for duration and grace period
    Expect(adaptive_taskbar_morph::ClampTransitionDuration(260) == 260, "ClampTransitionDuration standard");
    Expect(adaptive_taskbar_morph::ClampTransitionDuration(0) == 260, "ClampTransitionDuration zero fallback");
    Expect(adaptive_taskbar_morph::ClampTransitionDuration(-1) == 260, "ClampTransitionDuration invalid fallback");
    Expect(adaptive_taskbar_morph::ClampTransitionDuration(10000) == 5000, "ClampTransitionDuration max clamp");
    Expect(adaptive_taskbar_morph::ClampCaptureGracePeriod(3000) == 3000, "ClampCaptureGracePeriod standard");
    Expect(adaptive_taskbar_morph::ClampCaptureGracePeriod(0) == 3000, "ClampCaptureGracePeriod zero fallback");
    Expect(adaptive_taskbar_morph::ClampCaptureGracePeriod(-1) == 3000, "ClampCaptureGracePeriod invalid fallback");
    Expect(adaptive_taskbar_morph::ClampCaptureGracePeriod(60000) == 30000, "ClampCaptureGracePeriod max clamp");

    std::cout << "adaptive-taskbar-morph logic tests passed\n";

    return 0;
}

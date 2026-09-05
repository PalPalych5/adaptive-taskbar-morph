#define ADAPTIVE_TASKBAR_MORPH_LOGIC_TEST
#include "../mods/adaptive-taskbar-morph.wh.cpp"

#include <algorithm>
#include <cmath>
#include <cstdint>
#include <cstdlib>
#include <iostream>

namespace {

void Expect(bool condition, const char* message) {
    if (!condition) {
        std::cerr << "FAILED: " << message << '\n';
        std::exit(1);
    }
}

bool ColorsEqual(adaptive_taskbar_morph::RgbColor a,
                 adaptive_taskbar_morph::RgbColor b) {
    return a.r == b.r && a.g == b.g && a.b == b.b;
}

bool PalettesEqual(const adaptive_taskbar_morph::SpatialPalette& a,
                   const adaptive_taskbar_morph::SpatialPalette& b) {
    return ColorsEqual(a.left, b.left) &&
           ColorsEqual(a.center, b.center) &&
           ColorsEqual(a.right, b.right);
}

}  // namespace

int main() {
    using adaptive_taskbar_morph::AnimationPolicy;
    using adaptive_taskbar_morph::ClampTransitionDuration;
    using adaptive_taskbar_morph::CoordinatedTransitionTarget;
    using adaptive_taskbar_morph::CoordinatedTransitionTimeline;
    using adaptive_taskbar_morph::ForegroundTone;
    using adaptive_taskbar_morph::InterpolateSpatialPalette;
    using adaptive_taskbar_morph::ResolveAnimationsEnabled;
    using adaptive_taskbar_morph::ResolveTransitionDurationMs;
    using adaptive_taskbar_morph::RgbColor;
    using adaptive_taskbar_morph::SmoothstepProgress;
    using adaptive_taskbar_morph::SpatialPalette;
    using adaptive_taskbar_morph::TopLineStyle;
    using adaptive_taskbar_morph::TransitionTimeline;

    std::cout << "Running Adaptive Taskbar Morph transition tests...\n";

    // 1. Animation policy resolution
    // FollowWindows follows the system boolean
    Expect(ResolveAnimationsEnabled(AnimationPolicy::FollowWindows, true) == true,
           "FollowWindows with system animations enabled returns true");
    Expect(ResolveAnimationsEnabled(AnimationPolicy::FollowWindows, false) == false,
           "FollowWindows with system animations disabled returns false");

    // Always ignores system boolean and enables
    Expect(ResolveAnimationsEnabled(AnimationPolicy::Always, true) == true,
           "Always with system animations enabled returns true");
    Expect(ResolveAnimationsEnabled(AnimationPolicy::Always, false) == true,
           "Always with system animations disabled returns true");

    // Off ignores system boolean and disables
    Expect(ResolveAnimationsEnabled(AnimationPolicy::Off, true) == false,
           "Off with system animations enabled returns false");
    Expect(ResolveAnimationsEnabled(AnimationPolicy::Off, false) == false,
           "Off with system animations disabled returns false");

    // 2. Coordinated transition duration resolution
    // Disabled animations resolve to 0 ms duration
    Expect(ResolveTransitionDurationMs(AnimationPolicy::Off, true, 260) == 0,
           "Policy Off resolves to 0 ms duration");
    Expect(ResolveTransitionDurationMs(AnimationPolicy::FollowWindows, false, 260) == 0,
           "FollowWindows with system animations disabled resolves to 0 ms duration");

    // Enabled animations use configured or default duration
    Expect(ResolveTransitionDurationMs(AnimationPolicy::FollowWindows, true, 260) == 260,
           "FollowWindows with system animations enabled uses 260 ms");
    Expect(ResolveTransitionDurationMs(AnimationPolicy::Always, false, 350) == 350,
           "Always with 350 ms resolves to 350 ms");

    // Default duration fallback for non-positive values
    Expect(ResolveTransitionDurationMs(AnimationPolicy::Always, true, 0) == 260,
           "Unconfigured (0) duration falls back to 260 ms default when animations enabled");
    Expect(ResolveTransitionDurationMs(AnimationPolicy::Always, true, -10) == 260,
           "Negative duration falls back to 260 ms default when animations enabled");

    // Duration clamping
    Expect(ResolveTransitionDurationMs(AnimationPolicy::Always, true, 6000) == 5000,
           "Durations exceeding 5000 ms clamp to 5000 ms");

    // 3. Smoothstep easing curve math
    Expect(std::abs(SmoothstepProgress(0.0) - 0.0) < 0.0001,
           "SmoothstepProgress at 0.0 is 0.0");
    Expect(std::abs(SmoothstepProgress(1.0) - 1.0) < 0.0001,
           "SmoothstepProgress at 1.0 is 1.0");
    Expect(std::abs(SmoothstepProgress(0.5) - 0.5) < 0.0001,
           "SmoothstepProgress at 0.5 is 0.5 (symmetric midpoint)");
    Expect(SmoothstepProgress(0.25) < 0.25,
           "Smoothstep eases in at start (progress < linear at 0.25)");
    Expect(SmoothstepProgress(0.75) > 0.75,
           "Smoothstep eases out at end (progress > linear at 0.75)");
    Expect(SmoothstepProgress(-0.5) == 0.0,
           "SmoothstepProgress clamps negative values to 0.0");
    Expect(SmoothstepProgress(1.5) == 1.0,
           "SmoothstepProgress clamps excessive values to 1.0");

    // 4. TransitionTimeline progress and zero duration
    {
        TransitionTimeline timeline{
            .durationMs = 260.0,
            .elapsedMs = 0.0,
        };
        Expect(timeline.Progress() == 0.0, "Timeline at elapsed 0 has progress 0.0");
        Expect(timeline.EasedProgress() == 0.0, "Timeline at elapsed 0 has eased progress 0.0");
        Expect(!timeline.IsComplete(), "Timeline at elapsed 0 is not complete");

        timeline.elapsedMs = 130.0;
        Expect(std::abs(timeline.Progress() - 0.5) < 0.0001,
               "Timeline at elapsed 130 ms has progress 0.5");
        Expect(std::abs(timeline.EasedProgress() - 0.5) < 0.0001,
               "Timeline at elapsed 130 ms has eased progress 0.5");
        Expect(!timeline.IsComplete(), "Timeline at elapsed 130 ms is not complete");

        timeline.elapsedMs = 260.0;
        Expect(timeline.Progress() == 1.0, "Timeline at elapsed 260 ms has progress 1.0");
        Expect(timeline.EasedProgress() == 1.0, "Timeline at elapsed 260 ms has eased progress 1.0");
        Expect(timeline.IsComplete(), "Timeline at elapsed 260 ms is complete");

        timeline.elapsedMs = 400.0;
        Expect(timeline.Progress() == 1.0, "Timeline beyond duration clamps progress to 1.0");
        Expect(timeline.IsComplete(), "Timeline beyond duration is complete");
    }

    // Zero duration immediately completes
    {
        TransitionTimeline zeroTimeline{
            .durationMs = 0.0,
            .elapsedMs = 0.0,
        };
        Expect(zeroTimeline.Progress() == 1.0, "Zero duration timeline immediately has progress 1.0");
        Expect(zeroTimeline.EasedProgress() == 1.0, "Zero duration timeline immediately has eased progress 1.0");
        Expect(zeroTimeline.IsComplete(), "Zero duration timeline immediately is complete");
    }

    // 5. Coordinated multi-channel retargeting without visual jump
    {
        SpatialPalette paletteA{
            .left = {20, 30, 40},
            .center = {50, 60, 70},
            .right = {80, 90, 100},
        };
        SpatialPalette paletteB{
            .left = {120, 130, 140},
            .center = {150, 160, 170},
            .right = {180, 190, 200},
        };
        SpatialPalette paletteC{
            .left = {200, 100, 50},
            .center = {210, 110, 60},
            .right = {220, 120, 70},
        };

        CoordinatedTransitionTarget targetA{
            .palette = paletteA,
            .opacity = 0.0,
            .lineStyle = TopLineStyle::Neutral,
            .foregroundTone = ForegroundTone::Light,
            .generation = 1,
        };
        CoordinatedTransitionTarget targetB{
            .palette = paletteB,
            .opacity = 1.0,
            .lineStyle = TopLineStyle::Adaptive,
            .foregroundTone = ForegroundTone::Dark,
            .generation = 2,
        };
        CoordinatedTransitionTarget targetC{
            .palette = paletteC,
            .opacity = 0.8,
            .lineStyle = TopLineStyle::AdaptiveGlow,
            .foregroundTone = ForegroundTone::Light,
            .generation = 3,
        };

        CoordinatedTransitionTimeline coordinated;
        coordinated.Reset(targetA);
        Expect(PalettesEqual(coordinated.CurrentState().palette, paletteA),
               "Initial state matches target A palette");
        Expect(coordinated.CurrentState().opacity == 0.0,
               "Initial state matches target A opacity");
        Expect(!coordinated.IsTransitioning(), "Initial state is not transitioning");

        // Start transition to target B (duration 260 ms)
        bool acceptedB = coordinated.Retarget(targetB, 260.0);
        Expect(acceptedB, "Retarget to target B accepted");
        Expect(coordinated.IsTransitioning(), "Coordinated transition is active");

        // Advance to 130 ms (50% progress)
        coordinated.Advance(130.0);
        auto midState = coordinated.CurrentState();

        // Check intermediate values at midpoint
        Expect(midState.palette.left.r == 70, "Intermediate left red is midpoint (20 + 120)/2 = 70");
        Expect(std::abs(midState.opacity - 0.5) < 0.01, "Intermediate opacity is 0.5");

        // Retarget mid-animation to target C (duration 260 ms)
        bool acceptedC = coordinated.Retarget(targetC, 260.0);
        Expect(acceptedC, "Retarget to target C accepted");

        // CRITICAL CONTRACT: Immediately after retargeting (elapsed 0 of new transition),
        // rendered state MUST BE IDENTICAL to midState — ZERO VISUAL JUMP!
        auto retargetState = coordinated.CurrentState();
        Expect(PalettesEqual(retargetState.palette, midState.palette),
               "Retarget state palette matches midState exactly (no visual jump)");
        Expect(std::abs(retargetState.opacity - midState.opacity) < 0.001,
               "Retarget state opacity matches midState exactly (no visual jump)");

        // Stale generation rejection: target with generation 2 arrives while target C (gen 3) is active
        CoordinatedTransitionTarget staleTarget{
            .palette = paletteA,
            .opacity = 1.0,
            .lineStyle = TopLineStyle::None,
            .foregroundTone = ForegroundTone::Dark,
            .generation = 2,
        };
        bool acceptedStale = coordinated.Retarget(staleTarget, 260.0);
        Expect(!acceptedStale, "Stale generation request is strictly rejected");
        Expect(coordinated.Target().generation == 3, "Target generation remains 3 after stale rejection");

        // Advance to completion
        coordinated.Advance(260.0);
        Expect(!coordinated.IsTransitioning(), "Transition settles after full duration");
        Expect(PalettesEqual(coordinated.CurrentState().palette, paletteC),
               "Settled palette matches target C palette");
        Expect(std::abs(coordinated.CurrentState().opacity - 0.8) < 0.001,
               "Settled opacity matches target C opacity");
        Expect(coordinated.CurrentState().lineStyle == TopLineStyle::AdaptiveGlow,
               "Settled line style matches target C line style");
        Expect(coordinated.CurrentState().foregroundTone == ForegroundTone::Light,
               "Settled foreground tone matches target C tone");
    }

    // 6. Fallback and recovery transitions
    {
        SpatialPalette activePalette{
            .left = {100, 150, 200},
            .center = {110, 160, 210},
            .right = {120, 170, 220},
        };
        SpatialPalette fallbackPalette{
            .left = {16, 18, 24},
            .center = {16, 18, 24},
            .right = {16, 18, 24},
        };
        SpatialPalette recoveredPalette{
            .left = {40, 80, 120},
            .center = {50, 90, 130},
            .right = {60, 100, 140},
        };

        CoordinatedTransitionTimeline coordinated;
        coordinated.Reset({
            .palette = activePalette,
            .opacity = 1.0,
            .lineStyle = TopLineStyle::Adaptive,
            .foregroundTone = ForegroundTone::Dark,
            .generation = 10,
        });

        // Transition to fallback
        CoordinatedTransitionTarget fallbackTarget{
            .palette = fallbackPalette,
            .opacity = 1.0,
            .lineStyle = TopLineStyle::Adaptive,
            .foregroundTone = ForegroundTone::Light,
            .generation = 11,
        };
        Expect(coordinated.Retarget(fallbackTarget, 260.0), "Fallback retarget accepted");
        coordinated.Advance(130.0);
        auto fallbackMid = coordinated.CurrentState();
        Expect(fallbackMid.palette.left.r < 100 && fallbackMid.palette.left.r > 16,
               "Fallback smoothly transitions towards #101218");

        // Recover from fallback mid-flight
        CoordinatedTransitionTarget recoverTarget{
            .palette = recoveredPalette,
            .opacity = 1.0,
            .lineStyle = TopLineStyle::Adaptive,
            .foregroundTone = ForegroundTone::Light,
            .generation = 12,
        };
        Expect(coordinated.Retarget(recoverTarget, 260.0), "Recovery retarget accepted");
        auto recoverStart = coordinated.CurrentState();
        Expect(PalettesEqual(recoverStart.palette, fallbackMid.palette),
               "Recovery starts from exact intermediate fallback state without discontinuity");

        coordinated.Advance(260.0);
        Expect(PalettesEqual(coordinated.CurrentState().palette, recoveredPalette),
               "Fully settled at recovered palette");
    }

    std::cout << "All Adaptive Taskbar Morph transition tests passed successfully.\n";
    return 0;
}

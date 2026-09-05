#define ADAPTIVE_TASKBAR_MORPH_LOGIC_TEST
#include <windows.h>
#include "../mods/adaptive-taskbar-morph.wh.cpp"

#include <cstdlib>
#include <iostream>
#include <optional>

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
    using adaptive_taskbar_morph::FallbackState;
    using adaptive_taskbar_morph::MonitorSamplingDiagnostics;
    using adaptive_taskbar_morph::Preset;
    using adaptive_taskbar_morph::RgbColor;
    using adaptive_taskbar_morph::SamplingActionType;
    using adaptive_taskbar_morph::SamplingDecision;
    using adaptive_taskbar_morph::SamplingFailureReason;
    using adaptive_taskbar_morph::SamplingLifecycleState;
    using adaptive_taskbar_morph::SamplingResult;
    using adaptive_taskbar_morph::Scene;
    using adaptive_taskbar_morph::SceneMode;
    using adaptive_taskbar_morph::SpatialPalette;
    using adaptive_taskbar_morph::TopLineStyle;
    using adaptive_taskbar_morph::VisualMode;
    using adaptive_taskbar_morph::WorkerState;
    using adaptive_taskbar_morph::UsesAdaptiveInput;
    using adaptive_taskbar_morph::EvaluateSamplingLifecycle;
    using adaptive_taskbar_morph::GetMonitorDiagnostics;

    // -------------------------------------------------------------------------
    // Contract 1: Cadence and Grace Period Constants
    // -------------------------------------------------------------------------
    Expect(adaptive_taskbar_morph::kSamplingPeriodicIntervalMs == 1000,
           "Periodic sampling interval must be 1000 ms");
    Expect(adaptive_taskbar_morph::kSamplingGracePeriodDefaultMs == 3000,
           "Default capture grace period must be 3000 ms");

    // -------------------------------------------------------------------------
    // Contract 2: Active Adaptive Consumers and Worker Wake/Sleep
    // -------------------------------------------------------------------------
    // 2.1 FullBar with adaptiveColor=true must wake worker
    Expect(UsesAdaptiveInput(VisualMode::FullBar, TopLineStyle::Neutral, true, true),
           "FullBar with adaptive fill must wake worker");

    // 2.2 AdaptiveColorOnly must wake worker regardless of line or foreground
    Expect(UsesAdaptiveInput(VisualMode::AdaptiveColorOnly, TopLineStyle::None, false, false),
           "AdaptiveColorOnly must wake worker");

    // 2.3 Adaptive / AdaptiveGlow line on full-surface modes wakes worker
    Expect(UsesAdaptiveInput(VisualMode::FullBar, TopLineStyle::Adaptive, false, false),
           "Adaptive line on FullBar must wake worker");
    Expect(UsesAdaptiveInput(VisualMode::AdaptiveColorOnly, TopLineStyle::AdaptiveGlow, false, false),
           "AdaptiveGlow line on AdaptiveColorOnly must wake worker");

    // 2.3b Capsules and Transparent automatically suppress top line, so line alone does not wake worker
    Expect(!UsesAdaptiveInput(VisualMode::Capsules, TopLineStyle::Adaptive, false, false),
           "Capsules suppresses line so line alone does not wake worker");
    Expect(!UsesAdaptiveInput(VisualMode::Capsules, TopLineStyle::AdaptiveGlow, false, false),
           "Capsules suppresses line so glow line alone does not wake worker");
    Expect(!UsesAdaptiveInput(VisualMode::Transparent, TopLineStyle::Adaptive, false, false),
           "Transparent suppresses line so line alone does not wake worker");

    // 2.4 Transparent with automatic foreground must wake worker
    Expect(UsesAdaptiveInput(VisualMode::Transparent, TopLineStyle::Neutral, true, false),
           "Transparent with automatic foreground must wake worker");

    // 2.5 Neutral / None line with Capsules and static foreground must sleep
    Expect(!UsesAdaptiveInput(VisualMode::Capsules, TopLineStyle::Neutral, false, false),
           "Capsules with neutral line and static foreground must sleep");
    Expect(!UsesAdaptiveInput(VisualMode::Capsules, TopLineStyle::None, false, false),
           "Capsules with none line and static foreground must sleep");

    // 2.6 WindowsDefault must sleep regardless of other inputs
    Expect(!UsesAdaptiveInput(VisualMode::WindowsDefault, TopLineStyle::Adaptive, true, true),
           "WindowsDefault must sleep");

    // -------------------------------------------------------------------------
    // Contract 3: Pure Sampling Lifecycle State Transitions
    // -------------------------------------------------------------------------
    SpatialPalette validPalette1{
        RgbColor{100, 120, 140},
        RgbColor{110, 130, 150},
        RgbColor{120, 140, 160}
    };
    SpatialPalette validPalette2{
        RgbColor{200, 210, 220},
        RgbColor{205, 215, 225},
        RgbColor{210, 220, 230}
    };
    SpatialPalette fallbackPalette{
        RgbColor{16, 18, 24},
        RgbColor{16, 18, 24},
        RgbColor{16, 18, 24}
    };

    SamplingLifecycleState state{};
    state.Reset();

    // 3.1 Initial state
    Expect(state.workerState == WorkerState::Sleeping ||
           state.workerState == WorkerState::Active,
           "Initial worker state must be clean");
    Expect(state.fallbackState == FallbackState::None,
           "Initial fallback state must be None");
    Expect(!state.lastValidPalette.has_value(),
           "Initial state has no valid palette");

    // 3.2 First capture succeeds at t = 1000 ms
    {
        SamplingResult result{};
        result.success = true;
        result.palette = validPalette1;
        result.durationUs = 1200;

        auto decision = EvaluateSamplingLifecycle(
            state, result, 1000, 3000, fallbackPalette);

        Expect(decision.action == SamplingActionType::ApplyPalette,
               "Valid sample must result in ApplyPalette");
        Expect(decision.targetPalette.has_value() &&
               decision.targetPalette->center.r == 110,
               "ApplyPalette must contain sampled palette");
        Expect(state.workerState == WorkerState::Active,
               "Worker state must be Active after valid capture");
        Expect(state.fallbackState == FallbackState::None,
               "Fallback state must remain None");
        Expect(state.lastValidTick == 1000,
               "lastValidTick must be recorded");
        Expect(state.lastValidPalette.has_value() &&
               state.lastValidPalette->center.r == 110,
               "lastValidPalette must be stored");
        Expect(state.checks == 1, "checks count must increment");
        Expect(state.acceptedChanges == 1, "acceptedChanges must increment");
        Expect(state.failures == 0, "failures count must be 0");
    }

    // 3.3 Capture fails at t = 2000 ms (elapsed failure: 0 ms <= 3000 ms grace period)
    {
        SamplingResult result{};
        result.success = false;
        result.failureReason = SamplingFailureReason::CaptureFailed;
        result.durationUs = 500;

        auto decision = EvaluateSamplingLifecycle(
            state, result, 2000, 3000, fallbackPalette);

        Expect(decision.action == SamplingActionType::HoldCurrent,
               "First failure within grace period must HoldCurrent");
        Expect(state.workerState == WorkerState::GracePeriod,
               "Worker state must transition to GracePeriod");
        Expect(state.fallbackState == FallbackState::GracePeriod,
               "Fallback state must transition to GracePeriod");
        Expect(state.failureStartTick == 2000,
               "failureStartTick must be recorded on first failure");
        Expect(state.lastValidPalette.has_value() &&
               state.lastValidPalette->center.r == 110,
               "lastValidPalette must be retained during grace period");
        Expect(state.checks == 2, "checks count must increment");
        Expect(state.failures == 1, "failures count must increment");
    }

    // 3.4 Capture fails again at t = 4500 ms (elapsed failure: 2500 ms <= 3000 ms grace period)
    {
        SamplingResult result{};
        result.success = false;
        result.failureReason = SamplingFailureReason::CaptureFailed;
        result.durationUs = 600;

        auto decision = EvaluateSamplingLifecycle(
            state, result, 4500, 3000, fallbackPalette);

        Expect(decision.action == SamplingActionType::HoldCurrent,
               "Failure at 2500 ms must still HoldCurrent in grace period");
        Expect(state.workerState == WorkerState::GracePeriod,
               "Worker state must remain GracePeriod");
        Expect(state.fallbackState == FallbackState::GracePeriod,
               "Fallback state must remain GracePeriod");
        Expect(state.failureStartTick == 2000,
               "failureStartTick must not be reset on repeated failure");
        Expect(state.checks == 3, "checks count must increment");
        Expect(state.failures == 2, "failures count must increment");
    }

    // 3.5 Capture fails at t = 5001 ms (elapsed failure: 3001 ms > 3000 ms grace period) -> Transition to Fallback!
    {
        SamplingResult result{};
        result.success = false;
        result.failureReason = SamplingFailureReason::CaptureFailed;
        result.durationUs = 700;

        auto decision = EvaluateSamplingLifecycle(
            state, result, 5001, 3000, fallbackPalette);

        Expect(decision.action == SamplingActionType::TransitionToFallback,
               "Grace period expiration must trigger TransitionToFallback");
        Expect(decision.targetPalette.has_value() &&
               decision.targetPalette->center.r == 16,
               "Fallback action must target fallback palette");
        Expect(state.workerState == WorkerState::Fallback,
               "Worker state must transition to Fallback");
        Expect(state.fallbackState == FallbackState::InFallback,
               "Fallback state must transition to InFallback");
        Expect(state.fallbackTransitionCount == 1,
               "fallbackTransitionCount must be 1");
        Expect(state.checks == 4, "checks count must increment");
        Expect(state.failures == 3, "failures count must increment");
    }

    // 3.6 Continued failure while in Fallback at t = 7000 ms -> IDEMPOTENCE (no restart of fallback animation!)
    {
        SamplingResult result{};
        result.success = false;
        result.failureReason = SamplingFailureReason::CaptureFailed;
        result.durationUs = 650;

        auto decision = EvaluateSamplingLifecycle(
            state, result, 7000, 3000, fallbackPalette);

        Expect(decision.action == SamplingActionType::None ||
               decision.action == SamplingActionType::HoldCurrent,
               "Continued failure while in fallback must NOT re-trigger fallback transition");
        Expect(state.fallbackTransitionCount == 1,
               "fallbackTransitionCount must remain 1 on repeated fallback failure");
        Expect(state.workerState == WorkerState::Fallback,
               "Worker state must remain Fallback");
        Expect(state.fallbackState == FallbackState::InFallback,
               "Fallback state must remain InFallback");
        Expect(state.checks == 5, "checks count must increment");
        Expect(state.failures == 4, "failures count must increment");
    }

    // 3.7 Recovery from Fallback at t = 8000 ms -> Smooth return to Active
    {
        SamplingResult result{};
        result.success = true;
        result.palette = validPalette2;
        result.durationUs = 1100;

        auto decision = EvaluateSamplingLifecycle(
            state, result, 8000, 3000, fallbackPalette);

        Expect(decision.action == SamplingActionType::ApplyPalette,
               "Recovery from fallback must trigger ApplyPalette");
        Expect(decision.targetPalette.has_value() &&
               decision.targetPalette->center.r == 205,
               "Recovery palette must match new sample");
        Expect(state.workerState == WorkerState::Active,
               "Worker state must recover to Active");
        Expect(state.fallbackState == FallbackState::None,
               "Fallback state must recover to None");
        Expect(state.failureStartTick == 0,
               "failureStartTick must be cleared upon recovery");
        Expect(state.lastValidTick == 8000,
               "lastValidTick must be updated to recovery tick");
        Expect(state.checks == 6, "checks count must increment");
        Expect(state.acceptedChanges == 2, "acceptedChanges must increment");
    }

    // 3.8 Recovery from GracePeriod directly (before fallback triggers)
    {
        // Fail once at t = 9000 ms
        SamplingResult failResult{};
        failResult.success = false;
        failResult.failureReason = SamplingFailureReason::SuspiciousBlack;
        EvaluateSamplingLifecycle(state, failResult, 9000, 3000, fallbackPalette);
        Expect(state.fallbackState == FallbackState::GracePeriod,
               "Must be in GracePeriod after single failure");

        // Succeed at t = 10000 ms (elapsed: 1000 ms < 3000 ms)
        SamplingResult okResult{};
        okResult.success = true;
        okResult.palette = validPalette1;
        auto decision = EvaluateSamplingLifecycle(
            state, okResult, 10000, 3000, fallbackPalette);

        Expect(decision.action == SamplingActionType::ApplyPalette,
               "Recovery within grace period must trigger ApplyPalette");
        Expect(state.fallbackState == FallbackState::None,
               "Fallback state must clear back to None");
        Expect(state.failureStartTick == 0,
               "failureStartTick must be reset on grace period recovery");
    }

    // -------------------------------------------------------------------------
    // Contract 4: Stale Generation Dropping
    // -------------------------------------------------------------------------
    {
        uint64_t currentGen = 42;
        uint64_t staleGen = 40;

        SamplingResult staleResult{};
        staleResult.success = true;
        staleResult.palette = validPalette1;
        staleResult.generation = staleGen;

        auto decision = EvaluateSamplingLifecycle(
            state, staleResult, 11000, 3000, fallbackPalette, currentGen);

        Expect(decision.action == SamplingActionType::None,
               "Stale generation result must be ignored");
        Expect(decision.reason == SamplingFailureReason::StaleGeneration,
               "Stale generation reason must be recorded");
    }

    // -------------------------------------------------------------------------
    // Contract 5: Per-Monitor Isolation
    // -------------------------------------------------------------------------
    {
        SamplingLifecycleState stateMon1{};
        SamplingLifecycleState stateMon2{};
        stateMon1.Reset();
        stateMon2.Reset();

        // Both start with a valid sample at t = 1000 ms
        SamplingResult initSample{};
        initSample.success = true;
        initSample.palette = validPalette1;
        EvaluateSamplingLifecycle(stateMon1, initSample, 1000, 3000, fallbackPalette);
        EvaluateSamplingLifecycle(stateMon2, initSample, 1000, 3000, fallbackPalette);

        // Mon1 fails repeatedly until fallback at t = 4500 ms
        SamplingResult failSample{};
        failSample.success = false;
        failSample.failureReason = SamplingFailureReason::CaptureFailed;
        EvaluateSamplingLifecycle(stateMon1, failSample, 1100, 3000, fallbackPalette);
        auto decMon1 = EvaluateSamplingLifecycle(
            stateMon1, failSample, 4500, 3000, fallbackPalette);

        Expect(decMon1.action == SamplingActionType::TransitionToFallback,
               "Mon1 must transition to Fallback");
        Expect(stateMon1.fallbackState == FallbackState::InFallback,
               "Mon1 state must be InFallback");

        // Mon2 receives another valid sample at t = 4500 ms
        SamplingResult okSample{};
        okSample.success = true;
        okSample.palette = validPalette2;
        auto decMon2 = EvaluateSamplingLifecycle(
            stateMon2, okSample, 4500, 3000, fallbackPalette);

        Expect(decMon2.action == SamplingActionType::ApplyPalette,
               "Mon2 must apply palette independently of Mon1");
        Expect(stateMon2.fallbackState == FallbackState::None,
               "Mon2 fallback state must remain None");
        Expect(stateMon2.lastValidTick == 4500,
               "Mon2 lastValidTick must be 4500");
    }

    // -------------------------------------------------------------------------
    // Contract 6: Diagnostics Telemetry Structure & Age
    // -------------------------------------------------------------------------
    {
        MonitorSamplingDiagnostics diag = GetMonitorDiagnostics(
            state, Scene::Windowed, VisualMode::FullBar,
            RECT{0, 0, 1920, 1080}, 12000);

        Expect(diag.scene == Scene::Windowed, "Diagnostics must record scene");
        Expect(diag.mode == VisualMode::FullBar, "Diagnostics must record mode");
        Expect(diag.workerState == state.workerState, "Diagnostics must record worker state");
        Expect(diag.fallbackState == state.fallbackState, "Diagnostics must record fallback state");
        Expect(diag.sampleAgeMs == 2000, "Diagnostics sample age must be now - lastValidTick (12000 - 10000 = 2000)");
        Expect(diag.checks == state.checks, "Diagnostics checks must match state");
        Expect(diag.failures == state.failures, "Diagnostics failures must match state");
        Expect(diag.acceptedChanges == state.acceptedChanges, "Diagnostics acceptedChanges must match state");
    }

    std::cout << "adaptive-taskbar-morph lifecycle tests passed\n";
    return 0;
}

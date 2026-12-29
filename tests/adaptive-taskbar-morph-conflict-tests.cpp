#include "adaptive_taskbar_morph_pure.hpp"

#include <atomic>
#include <cstdlib>
#include <iostream>
#include <stdexcept>
#include <string_view>
#include <thread>

namespace {

void Expect(bool condition, const char* message) {
    if (!condition) {
        std::cerr << "FAILED: " << message << '\n';
        std::exit(1);
    }
}

}  // namespace

int main() {
    using adaptive_taskbar_morph::ConflictComponent;
    using adaptive_taskbar_morph::ConflictStateMachine;
    using adaptive_taskbar_morph::ConflictComponentToString;
    using adaptive_taskbar_morph::IsConflictingModuleName;
    using adaptive_taskbar_morph::NormalizeModuleName;

    std::cout << "Running Adaptive Taskbar Morph conflict detection tests...\n";

    // 1. Normalized module name detection
    {
        // Windows 11 Taskbar Styler
        ConflictComponent comp = ConflictComponent::None;
        Expect(IsConflictingModuleName(L"taskbar-styler", &comp) &&
               comp == ConflictComponent::TaskbarStyler,
               "Matches bare taskbar-styler");
        Expect(IsConflictingModuleName(L"taskbar-styler.wh.dll", &comp) &&
               comp == ConflictComponent::TaskbarStyler,
               "Matches taskbar-styler.wh.dll");
        Expect(IsConflictingModuleName(L"windhawk-mod-taskbar-styler.dll", &comp) &&
               comp == ConflictComponent::TaskbarStyler,
               "Matches windhawk-mod-taskbar-styler.dll");
        Expect(IsConflictingModuleName(L"C:\\Program Files\\Windhawk\\mods\\taskbar-styler.wh.dll", &comp) &&
               comp == ConflictComponent::TaskbarStyler,
               "Matches full path taskbar-styler");
        Expect(IsConflictingModuleName(L"Taskbar-Styler.DLL", &comp) &&
               comp == ConflictComponent::TaskbarStyler,
               "Matches case-insensitive taskbar-styler");

        // Dynamic Taskbar Transparency
        Expect(IsConflictingModuleName(L"dynamic-taskbar-transparency", &comp) &&
               comp == ConflictComponent::DynamicTaskbarTransparency,
               "Matches bare dynamic-taskbar-transparency");
        Expect(IsConflictingModuleName(L"dynamic-taskbar-transparency.wh.dll", &comp) &&
               comp == ConflictComponent::DynamicTaskbarTransparency,
               "Matches dynamic-taskbar-transparency.wh.dll");
        Expect(IsConflictingModuleName(L"windhawk-mod-dynamic-taskbar-transparency.dll", &comp) &&
               comp == ConflictComponent::DynamicTaskbarTransparency,
               "Matches windhawk-mod-dynamic-taskbar-transparency.dll");
        Expect(IsConflictingModuleName(L"D:\\Windhawk\\Dynamic-Taskbar-Transparency.dll", &comp) &&
               comp == ConflictComponent::DynamicTaskbarTransparency,
               "Matches mixed-case Dynamic-Taskbar-Transparency.dll");

        // TranslucentTB components
        Expect(IsConflictingModuleName(L"TranslucentTB.exe", &comp) &&
               comp == ConflictComponent::TranslucentTB,
               "Matches TranslucentTB.exe");
        Expect(IsConflictingModuleName(L"TranslucentTB.dll", &comp) &&
               comp == ConflictComponent::TranslucentTB,
               "Matches TranslucentTB.dll");
        Expect(IsConflictingModuleName(L"TranslucentTB-x64.dll", &comp) &&
               comp == ConflictComponent::TranslucentTB,
               "Matches TranslucentTB-x64.dll");
        Expect(IsConflictingModuleName(L"translucenttb.wh.dll", &comp) &&
               comp == ConflictComponent::TranslucentTB,
               "Matches translucenttb.wh.dll");
        Expect(IsConflictingModuleName(L"C:\\Program Files\\TranslucentTB\\TranslucentTB.exe", &comp) &&
               comp == ConflictComponent::TranslucentTB,
               "Matches TranslucentTB full path");

        // Taskbar Background Helper
        Expect(IsConflictingModuleName(L"taskbar-background-helper", &comp) &&
               comp == ConflictComponent::TaskbarBackgroundHelper,
               "Matches bare taskbar-background-helper");
        Expect(IsConflictingModuleName(L"taskbar-background-helper.wh.dll", &comp) &&
               comp == ConflictComponent::TaskbarBackgroundHelper,
               "Matches taskbar-background-helper.wh.dll");
        Expect(IsConflictingModuleName(L"windhawk-mod-taskbar-background-helper.dll", &comp) &&
               comp == ConflictComponent::TaskbarBackgroundHelper,
               "Matches windhawk-mod-taskbar-background-helper.dll");

        // ExplorerBlurMica
        Expect(IsConflictingModuleName(L"ExplorerBlurMica.dll", &comp) &&
               comp == ConflictComponent::ExplorerBlurMica,
               "Matches ExplorerBlurMica.dll");
        Expect(IsConflictingModuleName(L"ExplorerBlurMica64.dll", &comp) &&
               comp == ConflictComponent::ExplorerBlurMica,
               "Matches ExplorerBlurMica64.dll");
        Expect(IsConflictingModuleName(L"explorerblurmica", &comp) &&
               comp == ConflictComponent::ExplorerBlurMica,
               "Matches bare explorerblurmica");
        Expect(IsConflictingModuleName(L"C:\\ExplorerBlurMica\\explorerblurmica.dll", &comp) &&
               comp == ConflictComponent::ExplorerBlurMica,
               "Matches ExplorerBlurMica full path");

        // Negative cases (must NOT conflict)
        Expect(!IsConflictingModuleName(L"explorer.exe", &comp) && comp == ConflictComponent::None,
               "explorer.exe does not conflict");
        Expect(!IsConflictingModuleName(L"shell32.dll", &comp) && comp == ConflictComponent::None,
               "shell32.dll does not conflict");
        Expect(!IsConflictingModuleName(L"uxtheme.dll", &comp) && comp == ConflictComponent::None,
               "uxtheme.dll does not conflict");
        Expect(!IsConflictingModuleName(L"twinui.pcshell.dll", &comp) && comp == ConflictComponent::None,
               "twinui.pcshell.dll does not conflict");
        Expect(!IsConflictingModuleName(L"windows.ui.xaml.dll", &comp) && comp == ConflictComponent::None,
               "windows.ui.xaml.dll does not conflict");
        Expect(!IsConflictingModuleName(L"kernel32.dll", &comp) && comp == ConflictComponent::None,
               "kernel32.dll does not conflict");
        Expect(!IsConflictingModuleName(L"user32.dll", &comp) && comp == ConflictComponent::None,
               "user32.dll does not conflict");
        Expect(!IsConflictingModuleName(L"windhawk.dll", &comp) && comp == ConflictComponent::None,
               "windhawk.dll does not conflict");
        Expect(!IsConflictingModuleName(L"adaptive-taskbar-morph.wh.dll", &comp) && comp == ConflictComponent::None,
               "adaptive-taskbar-morph does not conflict with self");
        Expect(!IsConflictingModuleName(L"clock-seconds.wh.dll", &comp) && comp == ConflictComponent::None,
               "clock-seconds.wh.dll does not conflict");
        Expect(!IsConflictingModuleName(L"taskbar-volume-control.wh.dll", &comp) && comp == ConflictComponent::None,
               "taskbar-volume-control.wh.dll does not conflict");
    }

    // 2. Pure Fail-Safe State Machine: Clean Start
    {
        ConflictStateMachine sm;
        Expect(!sm.IsFailSafeActive(), "Clean start: fail-safe is inactive");
        Expect(sm.AreVisualWritesAllowed(), "Clean start: visual writes are allowed");
        Expect(sm.ShouldWorkersRun(), "Clean start: workers should run");
        Expect(sm.GetConflictComponent() == ConflictComponent::None,
               "Clean start: conflict component is None");
        Expect(sm.GetConflictReason().empty(),
               "Clean start: conflict reason is empty");
    }

    // 3. Fail-Safe State Machine: Conflict present at initialization
    {
        ConflictStateMachine sm;
        bool transitioned = sm.OnConflictDetected(
            ConflictComponent::TaskbarStyler,
            L"Windows 11 Taskbar Styler detected at initialization");
        Expect(transitioned, "Transition to fail-safe on initialization conflict");
        Expect(sm.IsFailSafeActive(), "Fail-safe is active");
        Expect(!sm.AreVisualWritesAllowed(), "Visual writes are disallowed in fail-safe");
        Expect(!sm.ShouldWorkersRun(), "Workers should not run in fail-safe");
        Expect(sm.GetConflictComponent() == ConflictComponent::TaskbarStyler,
               "Conflict component is TaskbarStyler");
        Expect(sm.GetConflictReason() == L"Windows 11 Taskbar Styler detected at initialization",
               "Conflict reason is preserved");
    }

    // 4. Fail-Safe State Machine: Conflict arrives after start (late arrival)
    {
        ConflictStateMachine sm;
        Expect(!sm.IsFailSafeActive(), "Starts clean");
        bool transitioned = sm.OnConflictDetected(
            ConflictComponent::TranslucentTB,
            L"TranslucentTB.dll loaded dynamically");
        Expect(transitioned, "Late arrival triggers transition to fail-safe");
        Expect(sm.IsFailSafeActive(), "Fail-safe is active after late arrival");
        Expect(!sm.AreVisualWritesAllowed(), "Visual writes disallowed after late arrival");
        Expect(!sm.ShouldWorkersRun(), "Workers stopped after late arrival");
        Expect(sm.GetConflictComponent() == ConflictComponent::TranslucentTB,
               "Conflict component is TranslucentTB");
    }

    // 5. Fail-Safe State Machine: Property divergence (competing write)
    {
        ConflictStateMachine sm;
        Expect(!sm.IsFailSafeActive(), "Starts clean");
        bool transitioned = sm.OnPropertyDivergence(
            L"RootGrid.Background",
            L"ExternalGradientBrush",
            L"MorphGlassBrush");
        Expect(transitioned, "First property divergence triggers fail-safe");
        Expect(sm.IsFailSafeActive(), "Fail-safe is active after divergence");
        Expect(!sm.AreVisualWritesAllowed(), "Visual writes disallowed after divergence");
        Expect(!sm.ShouldWorkersRun(), "Workers stopped after divergence");
        Expect(sm.GetConflictComponent() == ConflictComponent::PropertyDivergence,
               "Conflict component is PropertyDivergence");
        Expect(sm.GetConflictReason().find(L"RootGrid.Background") != std::wstring::npos,
               "Conflict reason records divergent property name");

        // Repeated divergence does not enter write fight (returns false, remains in fail-safe)
        bool secondTransition = sm.OnPropertyDivergence(
            L"RootGrid.Background",
            L"AnotherExternalBrush",
            L"MorphGlassBrush");
        Expect(!secondTransition, "Repeated divergence is idempotent, no write fight");
        Expect(sm.IsFailSafeActive(), "Still in fail-safe after second divergence");
    }

    // 6. Fail-Safe State Machine: Reconciliation
    {
        ConflictStateMachine sm;
        sm.OnConflictDetected(ConflictComponent::ExplorerBlurMica,
                              L"ExplorerBlurMica.dll present");
        Expect(sm.IsFailSafeActive(), "In fail-safe");

        // Reconcile when conflict is still present: stays in fail-safe
        bool recovered = sm.Reconcile(true);
        Expect(!recovered, "Reconcile returns false when conflict is still present");
        Expect(sm.IsFailSafeActive(), "Remains in fail-safe when conflict still present");

        // Reconcile when conflict is cleared: recovers cleanly
        recovered = sm.Reconcile(false);
        Expect(recovered, "Reconcile returns true when conflict is cleared");
        Expect(!sm.IsFailSafeActive(), "Exited fail-safe after conflict cleared");
        Expect(sm.AreVisualWritesAllowed(), "Visual writes allowed after recovery");
        Expect(sm.ShouldWorkersRun(), "Workers allowed to run after recovery");
        Expect(sm.GetConflictComponent() == ConflictComponent::None,
               "Conflict component reset to None");
        Expect(sm.GetConflictReason().empty(),
               "Conflict reason reset to empty");
    }

    // 7. Component string representation
    {
        Expect(std::wstring_view(ConflictComponentToString(ConflictComponent::None)) == L"None",
               "ConflictComponentToString None");
        Expect(std::wstring_view(ConflictComponentToString(ConflictComponent::TaskbarStyler)) == L"TaskbarStyler",
               "ConflictComponentToString TaskbarStyler");
        Expect(std::wstring_view(ConflictComponentToString(ConflictComponent::DynamicTaskbarTransparency)) == L"DynamicTaskbarTransparency",
               "ConflictComponentToString DynamicTaskbarTransparency");
        Expect(std::wstring_view(ConflictComponentToString(ConflictComponent::TranslucentTB)) == L"TranslucentTB",
               "ConflictComponentToString TranslucentTB");
        Expect(std::wstring_view(ConflictComponentToString(ConflictComponent::TaskbarBackgroundHelper)) == L"TaskbarBackgroundHelper",
               "ConflictComponentToString TaskbarBackgroundHelper");
        Expect(std::wstring_view(ConflictComponentToString(ConflictComponent::ExplorerBlurMica)) == L"ExplorerBlurMica",
               "ConflictComponentToString ExplorerBlurMica");
        Expect(std::wstring_view(ConflictComponentToString(ConflictComponent::PropertyDivergence)) == L"PropertyDivergence",
               "ConflictComponentToString PropertyDivergence");
    }

    // 8. A same-thread reentrant conflict is deferred until the admitted
    // visual write finishes, then activates fail-safe exactly once.
    {
        ConflictStateMachine sm;
        int deferredHandlerCalls = 0;
        sm.SetDeferredConflictHandler(
            [&](ConflictComponent component, std::wstring reason) {
                Expect(component == ConflictComponent::TaskbarStyler,
                       "Deferred handler receives the conflict component");
                Expect(reason == L"Reentrant conflict during visual write",
                       "Deferred handler receives an owned reason snapshot");
                ++deferredHandlerCalls;
            });
        auto writeLease = sm.TryAcquireVisualWriteLease();
        Expect(writeLease.has_value(),
               "Clean state grants a visual-write lease");

        bool transitioned = sm.OnConflictDetected(
            ConflictComponent::TaskbarStyler,
            L"Reentrant conflict during visual write");
        Expect(!transitioned && !sm.IsFailSafeActive(),
               "Reentrant conflict remains pending during visual write");
        Expect(!sm.TryAcquireVisualWriteLease().has_value(),
               "Pending conflict rejects nested visual writes");
        Expect(deferredHandlerCalls == 0,
               "Deferred handler does not run inside visual write");

        writeLease.reset();
        Expect(sm.IsFailSafeActive() && deferredHandlerCalls == 1,
               "Fail-safe activates once after visual write exits");
        Expect(!sm.TryAcquireVisualWriteLease().has_value(),
               "Fail-safe state rejects new visual-write leases");
    }

    // 9. Deferred handler failures never escape lease destruction.
    {
        ConflictStateMachine sm;
        sm.SetDeferredConflictHandler(
            [](ConflictComponent, std::wstring) {
                throw std::runtime_error("simulated fail-safe handler failure");
            });
        auto writeLease = sm.TryAcquireVisualWriteLease();
        Expect(writeLease.has_value(),
               "Clean state grants lease for exception containment test");
        sm.OnConflictDetected(
            ConflictComponent::ExplorerBlurMica,
            L"Deferred handler exception containment");
        writeLease.reset();
        Expect(sm.IsFailSafeActive(),
               "Handler exception leaves fail-safe state active");
    }

    // 10. Real Windhawk versioned/prefixed DLL normalization & exact ID matching.
    {
        using adaptive_taskbar_morph::EvaluatePropertyRestorePolicy;
        using adaptive_taskbar_morph::IsConflictingProcessName;
        using adaptive_taskbar_morph::PropertyRestorePolicy;

        ConflictComponent comp = ConflictComponent::None;
        Expect(NormalizeModuleName(L"windows-11-taskbar-styler_1.11.2_849482.dll") ==
                   L"windows-11-taskbar-styler",
               "Normalizes versioned Windhawk DLL name");
        Expect(NormalizeModuleName(L"C:\\ProgramData\\Windhawk\\Engine\\Mods\\64\\local@windows-11-taskbar-styler_1.11.2_123456.dll") ==
                   L"windows-11-taskbar-styler",
               "Normalizes local@ full path with version/tag");
        Expect(NormalizeModuleName(L"floating-taskbar_2.0.0-beta.1_123456.dll") ==
                   L"floating-taskbar",
               "Normalizes prerelease Windhawk version suffix");
        Expect(NormalizeModuleName(L"translucenttb_helper.dll") ==
                   L"translucenttb_helper",
               "Does not strip arbitrary _word suffix");

        Expect(IsConflictingModuleName(L"windows-11-taskbar-styler_1.11.2_849482.dll", &comp) &&
               comp == ConflictComponent::TaskbarStyler,
               "Detects real windows-11-taskbar-styler DLL");
        Expect(IsConflictingModuleName(L"local@windows-11-taskbar-styler_1.11.2_123456.dll", &comp) &&
               comp == ConflictComponent::TaskbarStyler,
               "Detects local@ windows-11-taskbar-styler DLL");
        Expect(IsConflictingModuleName(L"dynamic-taskbar-transparency_0.3.9_901234.dll", &comp) &&
               comp == ConflictComponent::DynamicTaskbarTransparency,
               "Detects versioned dynamic-taskbar-transparency DLL");
        Expect(IsConflictingModuleName(L"local@taskbar-background-helper_1.2_555555.dll", &comp) &&
               comp == ConflictComponent::TaskbarBackgroundHelper,
               "Detects local@ versioned taskbar-background-helper DLL");
        Expect(IsConflictingModuleName(L"floating-taskbar_2.3.0_777777.dll", &comp) &&
               comp == ConflictComponent::FloatingTaskbar,
               "Detects floating-taskbar DLL");
        Expect(IsConflictingModuleName(L"top-taskbar-bleed_1.3.0_888888.dll", &comp) &&
               comp == ConflictComponent::TopTaskbarBleed,
               "Detects top-taskbar-bleed DLL");
        Expect(IsConflictingModuleName(L"adaptive-tray-contrast_0.3.16_999999.dll", &comp) &&
               comp == ConflictComponent::AdaptiveTrayContrast,
               "Detects adaptive-tray-contrast DLL");
        Expect(IsConflictingModuleName(L"taskbar-brightness-and-opacity-tuner_1.13.0_111111.dll", &comp) &&
               comp == ConflictComponent::TaskbarBrightnessAndOpacityTuner,
               "Detects taskbar-brightness-and-opacity-tuner DLL");

        // Negative cases: non-conflicting Windhawk mods & near-miss names.
        const wchar_t* const safeModules[] = {
            L"local@adaptive-taskbar-morph_1.0.0_849482.dll",
            L"taskbar-clock-customization_1.4.2_123456.dll",
            L"taskbar-icon-size_1.2.0_123456.dll",
            L"taskbar-button-click_1.0.0_123456.dll",
            L"taskbar-auto-hide-speed_1.1.0_123456.dll",
            L"dynamicdock_1.0.2_123456.dll",
            L"windows-11-start-menu-styler_1.5.0_123456.dll",
            L"windows-11-file-explorer-styler_1.5.0_123456.dll",
            L"windows-11-notification-center-styler_1.5.0_123456.dll",
            L"translucent-windows_1.8.0_123456.dll",
            L"windows-11-taskbar-styler-helper_1.0_123.dll",
            L"floating-taskbar-extra.dll",
            L"my-top-taskbar-bleed.dll",
        };
        for (const wchar_t* safeMod : safeModules) {
            Expect(!IsConflictingModuleName(safeMod, &comp) &&
                   comp == ConflictComponent::None,
                   "Safe or near-miss module must not trigger conflict");
        }

        // Out-of-process detection
        Expect(IsConflictingProcessName(L"TranslucentTB.exe", &comp) &&
               comp == ConflictComponent::TranslucentTB,
               "Detects out-of-process TranslucentTB.exe");
        Expect(IsConflictingProcessName(L"translucenttb.exe", &comp) &&
               comp == ConflictComponent::TranslucentTB,
               "Case-insensitive out-of-process translucenttb.exe");
        Expect(!IsConflictingProcessName(L"explorer.exe", &comp) &&
               comp == ConflictComponent::None,
               "explorer.exe is not a conflicting process");
        Expect(!IsConflictingProcessName(L"Fences.exe", &comp) &&
               comp == ConflictComponent::None,
               "Fences.exe is not a conflicting process");

        // Safe restore policy: never clobber external writes during fail-safe.
        Expect(EvaluatePropertyRestorePolicy(true, true) ==
                   PropertyRestorePolicy::RelinquishWithoutOverwrite,
               "Fail-safe skips restore for externally modified property");
        Expect(EvaluatePropertyRestorePolicy(true, false) ==
                   PropertyRestorePolicy::RestoreOriginal,
               "Fail-safe restores untouched Morph-owned property");
        Expect(EvaluatePropertyRestorePolicy(false, true) ==
                   PropertyRestorePolicy::RestoreOriginal,
               "Normal unload restores original property");
    }

    // 11. Settings-change reconciliation & visual re-registration state.
    {
        ConflictStateMachine sm;
        Expect(sm.OnPropertyDivergence(L"BackgroundFill.Opacity", L"0.5", L"0.0"),
               "Native property divergence enters fail-safe");
        Expect(sm.NeedsVisualReregistration(),
               "Fail-safe marks visuals for re-registration");
        Expect(!sm.ReconcileOnSettingsChange(false),
               "Saving settings must NOT clear PropertyDivergence fail-safe");
        Expect(sm.IsFailSafeActive() && !sm.AreVisualWritesAllowed(),
               "Remains read-only in PropertyDivergence fail-safe");

        ConflictStateMachine sm2;
        Expect(sm2.OnConflictDetected(
                   ConflictComponent::TaskbarStyler,
                   L"windows-11-taskbar-styler_1.11.2_849482.dll"),
               "Module conflict enters fail-safe");
        Expect(sm2.NeedsVisualReregistration(),
               "Module conflict marks visuals for re-registration");
        Expect(!sm2.ReconcileOnSettingsChange(true),
               "Cannot exit fail-safe while module conflict remains");
        Expect(sm2.ReconcileOnSettingsChange(false),
               "Exits fail-safe once module conflict is gone");
        Expect(sm2.NeedsVisualReregistration(),
               "Visual re-registration stays pending until marked complete");
        sm2.MarkVisualsReregistered();
        Expect(!sm2.NeedsVisualReregistration(),
               "Visual re-registration flag clears after re-registration");
        Expect(!sm2.OnConflictDetected(ConflictComponent::None, L""),
               "ConflictComponent::None never triggers fail-safe");
    }

    // 12. New component string representations.
    {
        Expect(std::wstring_view(ConflictComponentToString(ConflictComponent::FloatingTaskbar)) == L"FloatingTaskbar",
               "ConflictComponentToString FloatingTaskbar");
        Expect(std::wstring_view(ConflictComponentToString(ConflictComponent::TopTaskbarBleed)) == L"TopTaskbarBleed",
               "ConflictComponentToString TopTaskbarBleed");
        Expect(std::wstring_view(ConflictComponentToString(ConflictComponent::AdaptiveTrayContrast)) == L"AdaptiveTrayContrast",
               "ConflictComponentToString AdaptiveTrayContrast");
        Expect(std::wstring_view(ConflictComponentToString(ConflictComponent::TaskbarBrightnessAndOpacityTuner)) == L"TaskbarBrightnessAndOpacityTuner",
               "ConflictComponentToString TaskbarBrightnessAndOpacityTuner");
    }

    // 13. Clearing deferred conflict handler during teardown never invokes it.
    {
        ConflictStateMachine sm;
        bool handlerInvoked = false;
        sm.SetDeferredConflictHandler(
            [&](ConflictComponent, std::wstring) { handlerInvoked = true; });
        auto writeLease = sm.TryAcquireVisualWriteLease();
        Expect(writeLease.has_value(),
               "Clean state grants lease for cleared-handler test");
        sm.OnConflictDetected(
            ConflictComponent::TaskbarStyler,
            L"Conflict before handler clear");
        sm.SetDeferredConflictHandler(nullptr);
        writeLease.reset();
        Expect(sm.IsFailSafeActive(),
               "Fail-safe still activates when deferred handler is cleared");
        Expect(!handlerInvoked,
               "Cleared deferred handler is never invoked");
    }

    // 14. OnConflictDetected from another thread does not block on VisualWriteLease.
    {
        ConflictStateMachine sm;
        std::atomic<bool> handlerInvoked{false};
        std::atomic<bool> conflictReturned{false};
        sm.SetDeferredConflictHandler(
            [&](ConflictComponent comp, std::wstring) {
                if (comp == ConflictComponent::TaskbarStyler) {
                    handlerInvoked.store(true, std::memory_order_release);
                }
            });
        auto writeLease = sm.TryAcquireVisualWriteLease();
        Expect(writeLease.has_value(),
               "Clean state grants lease for cross-thread conflict test");
        std::thread detector([&]() {
            bool immediate = sm.OnConflictDetected(
                ConflictComponent::TaskbarStyler,
                L"Cross-thread conflict during visual write");
            Expect(!immediate,
                   "Cross-thread conflict defers activation while lease is held");
            conflictReturned.store(true, std::memory_order_release);
        });
        detector.join();
        Expect(conflictReturned.load(std::memory_order_acquire),
               "OnConflictDetected returned without blocking on active lease");
        Expect(!sm.IsFailSafeActive() &&
                   !handlerInvoked.load(std::memory_order_acquire),
               "Fail-safe remains deferred until VisualWriteLease is released");
        writeLease.reset();
        Expect(sm.IsFailSafeActive() &&
                   handlerInvoked.load(std::memory_order_acquire),
               "Fail-safe activates and invokes handler once lease is released");
    }

    std::cout << "All conflict detection tests passed!\n";
    return 0;
}

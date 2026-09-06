#define ADAPTIVE_TASKBAR_MORPH_LOGIC_TEST
#include "../mods/adaptive-taskbar-morph.wh.cpp"

#include <cstdlib>
#include <iostream>
#include <stdexcept>
#include <string_view>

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

    std::cout << "All conflict detection tests passed!\n";
    return 0;
}

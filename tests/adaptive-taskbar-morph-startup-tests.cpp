#define ADAPTIVE_TASKBAR_MORPH_LOGIC_TEST
#include "../mods/adaptive-taskbar-morph.wh.cpp"
#include <iostream>
#include <optional>

int main() {
    using namespace adaptive_taskbar_morph;
    int failures = 0;
    auto expect = [&](bool ok, const char* message) {
        if (!ok) { std::cerr << "FAILED: " << message << '\n'; ++failures; }
    };
    std::optional<bool> configured;
    int builds = 0;
    bool gradient = false;
    auto build = [&](bool adaptive) { ++builds; gradient = adaptive; return true; };
    auto apply = [&](VisualMode mode, bool adaptive = true) {
        return SynchronizeFullSurfaceBrush(mode, adaptive, configured, build);
    };
    expect(apply(VisualMode::Capsules) && !gradient, "desktop starts with hidden solid surface");
    expect(apply(VisualMode::FullBar) && gradient, "maximize after desktop startup creates gradient");
    int before = builds;
    expect(apply(VisualMode::FullBar) && builds == before, "repeat scan preserves live gradient controller");
    expect(apply(VisualMode::FullBar, false) && !gradient, "static full bar replaces adaptive brush");
    expect(apply(VisualMode::AdaptiveColorOnly, false) && gradient, "color-only ignores static full-bar setting");
    expect(apply(VisualMode::FullBar, false) && !gradient, "return from color-only restores static color");
    expect(apply(VisualMode::Transparent) && !gradient, "transparent scene hides adaptive surface");
    expect(apply(VisualMode::FullBar) && gradient, "maximize after transparent scene recovers gradient");
    configured.reset();
    expect(!SynchronizeFullSurfaceBrush(VisualMode::FullBar, true, configured,
               [](bool) { return false; }) && !configured.has_value(),
           "failed construction remains retryable");
    expect(apply(VisualMode::FullBar) && gradient, "failed construction can retry");
    expect(HideNativeTaskbarStroke(VisualMode::Capsules), "desktop capsules hide stock separator at first apply");
    expect(HideNativeTaskbarStroke(VisualMode::Transparent), "transparent mode hides stock separator");
    expect(HideNativeTaskbarStroke(VisualMode::AdaptiveColorOnly), "color-only uses the configured Morph separator");
    expect(HideNativeTaskbarStroke(VisualMode::FullBar), "full bar hides stock separator");
    expect(!HideNativeTaskbarStroke(VisualMode::WindowsDefault), "Windows default retains original separator");
    expect(ResolveTrayContainerType(L"Windows.UI.Xaml.Controls.Grid") == TrayContainerType::Grid,
           "resolves fully qualified Grid tray container");
    expect(ResolveTrayContainerType(L"Grid") == TrayContainerType::Grid,
           "resolves short Grid tray container");
    expect(ResolveTrayContainerType(L"Windows.UI.Xaml.Controls.StackPanel") == TrayContainerType::StackPanel,
           "resolves fully qualified StackPanel tray container");
    expect(ResolveTrayContainerType(L"StackPanel") == TrayContainerType::StackPanel,
           "resolves short StackPanel tray container");
    expect(ResolveTrayContainerType(L"Windows.UI.Xaml.Controls.Canvas") == TrayContainerType::Unsupported,
           "unsupported container type rejected");
    expect(IsSupportedTrayContainer(L"StackPanel"), "StackPanel recognized as supported tray container");
    expect(IsSupportedTrayContainer(L"Grid"), "Grid recognized as supported tray container");
    expect(!IsSupportedTrayContainer(L"Border"), "Border recognized as unsupported tray container");
    return failures ? 1 : 0;
}

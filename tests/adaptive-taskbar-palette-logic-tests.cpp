#define ADAPTIVE_TASKBAR_PALETTE_LOGIC_TEST
#include "../mods/adaptive-taskbar-palette.wh.cpp"

#include <array>
#include <cstdlib>
#include <cmath>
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
    using namespace adaptive_taskbar_palette;

    // Test Scene classification
    Expect(ResolveScene(false, false) == Scene::Desktop, "No windows resolved to Desktop");
    Expect(ResolveScene(true, false) == Scene::Windowed, "Windowed state resolved to Windowed");
    Expect(ResolveScene(true, true) == Scene::Maximized, "Maximized state resolved to Maximized");

    // A destroyed MultitaskingView window can no longer be identified by its
    // thread description. The remembered handle must still clear Desktop mode.
    SpecialWindowTracker specialWindows;
    Expect(specialWindows.Add(42), "New special-view handle is tracked");
    Expect(specialWindows.Active(), "Tracked special-view window activates Desktop mode");
    Expect(specialWindows.Remove(42), "Destroyed special-view handle is removed without re-identification");
    Expect(!specialWindows.Active(), "Removing the last special-view handle clears Desktop mode");
    Expect(!ShouldActivateMultitaskingView(EVENT_OBJECT_CREATE, false),
           "Invisible MultitaskingView creation does not activate Desktop mode");
    Expect(ShouldActivateMultitaskingView(EVENT_OBJECT_SHOW, true),
           "Showing MultitaskingView activates Desktop mode");
    Expect(ShouldActivateMultitaskingView(kEventObjectUncloaked, true),
           "Uncloaking MultitaskingView activates Desktop mode");

    // Contrast protection is defined against the standard taskbar foreground,
    // not against arbitrary byte luminance thresholds.
    winrt::Windows::UI::Color black{0xFF, 0, 0, 0};
    winrt::Windows::UI::Color white{0xFF, 255, 255, 255};
    winrt::Windows::UI::Color brightBlue{0xFF, 80, 180, 255};
    Expect(std::abs(CalculateRelativeLuminance(black)) < 0.0001,
           "Relative luminance of black is zero");
    Expect(std::abs(CalculateRelativeLuminance(white) - 1.0) < 0.0001,
           "Relative luminance of white is one");
    auto protectedForWhite = ProtectContrast(brightBlue, white, 4.5);
    Expect(CalculateContrastRatio(protectedForWhite, white) >= 4.5,
           "Protected palette keeps white taskbar foreground readable");
    winrt::Windows::UI::Color darkPurple{0xFF, 35, 15, 70};
    auto protectedForBlack = ProtectContrast(darkPurple, black, 4.5);
    Expect(CalculateContrastRatio(protectedForBlack, black) >= 4.5,
           "Protected palette keeps black taskbar foreground readable");

    std::array<winrt::Windows::UI::Color, 5> samples{{
        {0xFF, 10, 30, 80}, {0xFF, 20, 50, 100},
        {0xFF, 140, 40, 30}, {0xFF, 180, 60, 20},
        {0xFF, 80, 20, 120},
    }};
    auto palette = BuildPalette(samples, {0xFF, 0x10, 0x12, 0x18}, 65,
                                true, white);
    Expect(palette.left != palette.center && palette.center != palette.right,
           "Five screen samples produce a real three-stop gradient");
    Expect(CalculateContrastRatio(palette.left, white) >= 4.5 &&
               CalculateContrastRatio(palette.center, white) >= 4.5 &&
               CalculateContrastRatio(palette.right, white) >= 4.5,
           "Every gradient stop passes contrast protection");
    auto fallbackOnly = BuildPalette(samples, {0xFF, 16, 18, 24}, 0,
                                     false, white);
    Expect(fallbackOnly.left.R == 16 && fallbackOnly.center.G == 18 &&
               fallbackOnly.right.B == 24,
           "Zero adaptive strength returns the fallback palette");

    // Test Palette caching
    PaletteCache cache;
    GradientPalette testPalette{{0xFF, 100, 150, 200},
                                {0xFF, 80, 120, 160},
                                {0xFF, 40, 70, 100}};
    cache.Set((HMONITOR)1, Scene::Maximized, testPalette);
    cache.Set((HMONITOR)1, Scene::Desktop,
              {{0xFF, 1, 2, 3}, {0xFF, 4, 5, 6}, {0xFF, 7, 8, 9}});
    
    auto retrieved = cache.Get((HMONITOR)1, Scene::Maximized);
    Expect(retrieved.has_value(), "Cached color retrieved successfully");
    Expect(retrieved->left.R == 100 && retrieved->center.G == 120 &&
               retrieved->right.B == 100,
           "Retrieved gradient matches cached scene value");
    auto desktop = cache.Get((HMONITOR)1, Scene::Desktop);
    Expect(desktop.has_value() && desktop->left.R == 1,
           "Palette cache separates scenes on one monitor");
    Expect(!cache.Get((HMONITOR)2, Scene::Desktop).has_value(),
           "Palette cache separates monitors");

    Expect(SurfaceName(Scene::Desktop, SurfaceRole::Bar) ==
               L"AdaptivePaletteDesktopBar",
           "Surface Interface uses Scene before role");
    Expect(SurfaceName(Scene::Maximized, SurfaceRole::Tray) ==
               L"AdaptivePaletteMaximizedTray",
           "All public surface names follow the approved contract");

    std::cout << "Adaptive Taskbar Palette logic tests passed successfully.\n";
    return 0;
}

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

bool RectEqual(const RECT& a, const RECT& b) {
    return a.left == b.left && a.top == b.top &&
           a.right == b.right && a.bottom == b.bottom;
}

int RectWidth(const RECT& r) {
    return r.right - r.left;
}

int RectHeight(const RECT& r) {
    return r.bottom - r.top;
}

bool RectContains(const RECT& outer, const RECT& inner) {
    return outer.left <= inner.left && outer.right >= inner.right &&
           outer.top <= inner.top && outer.bottom >= inner.bottom;
}

bool RectIntersects(const RECT& a, const RECT& b) {
    return !(a.right <= b.left || a.left >= b.right ||
             a.bottom <= b.top || a.top >= b.bottom);
}

}  // namespace

int main() {
    using adaptive_taskbar_morph::AdaptiveSampleRequest;
    using adaptive_taskbar_morph::CalculateCaptureRegions;
    using adaptive_taskbar_morph::CaptureRegions;
    using adaptive_taskbar_morph::Scene;
    using adaptive_taskbar_morph::TaskbarEdge;
    using adaptive_taskbar_morph::VisualMode;
    using adaptive_taskbar_morph::FallbackProbeState;

    // Safety gap constant contract: taskbar exclusion must enforce a 4px safety gap
    Expect(adaptive_taskbar_morph::kCaptureSafetyGap == 4,
           "Capture safety gap must be exactly 4px");

    // Maximized primary lower capture height contract: up to 72px
    Expect(adaptive_taskbar_morph::kMaximizedPrimaryCaptureHeight == 72,
           "Maximized lower primary capture height must be 72px");

    // -------------------------------------------------------------------------
    // Case 1: Standard Primary 1080p Monitor (Bottom Taskbar)
    // Monitor: [0, 0, 1920, 1080], Taskbar: [0, 1032, 1920, 1080] (height 48)
    // Safety gap: 4px -> available bottom boundary = 1028
    // -------------------------------------------------------------------------
    {
        const RECT monitorRect{0, 0, 1920, 1080};
        const RECT taskbarRect{0, 1032, 1920, 1080};

        // Desktop scene
        CaptureRegions desktop = CalculateCaptureRegions(
            monitorRect, taskbarRect, TaskbarEdge::Bottom, Scene::Desktop, false);
        const RECT expectedDesktop{0, 0, 1920, 1028};
        Expect(RectEqual(desktop.primary, expectedDesktop),
               "Primary 1080p Desktop: spans full monitor excluding taskbar and 4px safety gap");
        Expect(!RectIntersects(desktop.primary, taskbarRect),
               "Primary 1080p Desktop: does not intersect taskbar");
        Expect(desktop.fallback == std::nullopt,
               "Primary 1080p Desktop: does not use a secondary fallback rectangle");

        // Windowed scene
        CaptureRegions windowed = CalculateCaptureRegions(
            monitorRect, taskbarRect, TaskbarEdge::Bottom, Scene::Windowed, false);
        const RECT expectedWindowed{0, 0, 1920, 1028};
        Expect(RectEqual(windowed.primary, expectedWindowed),
               "Primary 1080p Windowed: spans full monitor composition excluding taskbar and safety gap");
        Expect(!RectIntersects(windowed.primary, taskbarRect),
               "Primary 1080p Windowed: does not intersect taskbar");

        // Maximized scene: lower primary region (height 72) + broader fallback region
        CaptureRegions maximized = CalculateCaptureRegions(
            monitorRect, taskbarRect, TaskbarEdge::Bottom, Scene::Maximized, false);
        const RECT expectedMaxPrimary{0, 956, 1920, 1028};
        const RECT expectedMaxFallback{0, 0, 1920, 1028};
        Expect(RectEqual(maximized.primary, expectedMaxPrimary),
               "Primary 1080p Maximized: lower primary region height is 72px directly above safety gap");
        Expect(RectHeight(maximized.primary) == 72,
               "Primary 1080p Maximized: lower primary height is exactly 72px");
        Expect(maximized.fallback.has_value(),
               "Primary 1080p Maximized: provides broader fallback region");
        Expect(RectEqual(*maximized.fallback, expectedMaxFallback),
               "Primary 1080p Maximized: broader fallback region covers available monitor composition");
        Expect(RectContains(*maximized.fallback, maximized.primary),
               "Primary 1080p Maximized: broader fallback region fully encloses lower primary region");
        Expect(!RectIntersects(maximized.primary, taskbarRect) &&
               !RectIntersects(*maximized.fallback, taskbarRect),
               "Primary 1080p Maximized: neither primary nor fallback intersects taskbar");
    }

    // -------------------------------------------------------------------------
    // Case 2: Secondary Monitor with Negative Coordinates
    // Monitor: [-1920, 0, 0, 1080], Taskbar: [-1920, 1040, 0, 1080] (height 40)
    // Safety gap: 4px -> available bottom boundary = 1036
    // -------------------------------------------------------------------------
    {
        const RECT monNeg{-1920, 0, 0, 1080};
        const RECT tbNeg{-1920, 1040, 0, 1080};

        CaptureRegions negDesktop = CalculateCaptureRegions(
            monNeg, tbNeg, TaskbarEdge::Bottom, Scene::Desktop, false);
        const RECT expectedNegDesktop{-1920, 0, 0, 1036};
        Expect(RectEqual(negDesktop.primary, expectedNegDesktop),
               "Secondary Negative Desktop: preserves negative coordinates and 4px safety gap");

        CaptureRegions negMax = CalculateCaptureRegions(
            monNeg, tbNeg, TaskbarEdge::Bottom, Scene::Maximized, false);
        const RECT expectedNegMaxPrimary{-1920, 964, 0, 1036};
        const RECT expectedNegMaxFallback{-1920, 0, 0, 1036};
        Expect(RectEqual(negMax.primary, expectedNegMaxPrimary),
               "Secondary Negative Maximized: lower primary region is in negative space with height 72");
        Expect(RectHeight(negMax.primary) == 72,
               "Secondary Negative Maximized: primary height is 72px");
        Expect(negMax.fallback.has_value() &&
               RectEqual(*negMax.fallback, expectedNegMaxFallback),
               "Secondary Negative Maximized: broader fallback is preserved in negative coordinates");
        Expect(!RectIntersects(negMax.primary, tbNeg) &&
               !RectIntersects(*negMax.fallback, tbNeg),
               "Secondary Negative: does not intersect secondary taskbar");
    }

    // -------------------------------------------------------------------------
    // Case 3: High-DPI 4K Monitor (3840x2160, Taskbar height 80)
    // Monitor: [0, 0, 3840, 2160], Taskbar: [0, 2080, 3840, 2160]
    // Safety gap: 4px -> available bottom boundary = 2076
    // -------------------------------------------------------------------------
    {
        const RECT mon4k{0, 0, 3840, 2160};
        const RECT tb4k{0, 2080, 3840, 2160};

        CaptureRegions max4k = CalculateCaptureRegions(
            mon4k, tb4k, TaskbarEdge::Bottom, Scene::Maximized, false);
        const RECT expected4kPrimary{0, 2004, 3840, 2076};
        const RECT expected4kFallback{0, 0, 3840, 2076};
        Expect(RectEqual(max4k.primary, expected4kPrimary),
               "High-DPI 4K Maximized: primary rect spans 3840 width with 72px height above 2076");
        Expect(RectWidth(max4k.primary) == 3840,
               "High-DPI 4K Maximized: primary width spans full 3840");
        Expect(max4k.fallback.has_value() &&
               RectEqual(*max4k.fallback, expected4kFallback),
               "High-DPI 4K Maximized: fallback spans full available 3840x2076 area");
    }

    // -------------------------------------------------------------------------
    // Case 4: Narrow / Portrait Monitor (1080x1920)
    // Monitor: [1920, 0, 3000, 1920], Taskbar: [1920, 1872, 3000, 1920] (height 48)
    // Safety gap: 4px -> available bottom boundary = 1868
    // -------------------------------------------------------------------------
    {
        const RECT monNarrow{1920, 0, 3000, 1920};
        const RECT tbNarrow{1920, 1872, 3000, 1920};

        CaptureRegions narrowWindowed = CalculateCaptureRegions(
            monNarrow, tbNarrow, TaskbarEdge::Bottom, Scene::Windowed, false);
        const RECT expectedNarrow{1920, 0, 3000, 1868};
        Expect(RectEqual(narrowWindowed.primary, expectedNarrow),
               "Narrow Portrait Windowed: width 1080 respected within offset 1920..3000");
        Expect(RectWidth(narrowWindowed.primary) == 1080,
               "Narrow Portrait Windowed: width is 1080px");
        Expect(RectContains(monNarrow, narrowWindowed.primary),
               "Narrow Portrait Windowed: capture region stays inside monitor boundaries");
    }

    // -------------------------------------------------------------------------
    // Case 5: Taskbar at Top, Left, and Right Coordinates / Edges
    // Monitor: [0, 0, 1920, 1080]
    // -------------------------------------------------------------------------
    {
        const RECT monitor{0, 0, 1920, 1080};

        // Top taskbar: [0, 0, 1920, 48]. Safety gap 4px -> top boundary = 52
        const RECT tbTop{0, 0, 1920, 48};
        CaptureRegions topMax = CalculateCaptureRegions(
            monitor, tbTop, TaskbarEdge::Top, Scene::Maximized, false);
        const RECT expectedTopPrimary{0, 52, 1920, 124};
        const RECT expectedTopFallback{0, 52, 1920, 1080};
        Expect(RectEqual(topMax.primary, expectedTopPrimary),
               "Top Taskbar Maximized: primary starts at taskbar.bottom + 4 with height 72");
        Expect(topMax.fallback.has_value() &&
               RectEqual(*topMax.fallback, expectedTopFallback),
               "Top Taskbar Maximized: fallback covers space below top taskbar");
        Expect(!RectIntersects(topMax.primary, tbTop) &&
               !RectIntersects(*topMax.fallback, tbTop),
               "Top Taskbar Maximized: does not intersect top taskbar");

        // Left taskbar: [0, 0, 60, 1080]. Safety gap 4px -> left boundary = 64
        const RECT tbLeft{0, 0, 60, 1080};
        CaptureRegions leftMax = CalculateCaptureRegions(
            monitor, tbLeft, TaskbarEdge::Left, Scene::Maximized, false);
        const RECT expectedLeftPrimary{64, 0, 136, 1080};
        const RECT expectedLeftFallback{64, 0, 1920, 1080};
        Expect(RectEqual(leftMax.primary, expectedLeftPrimary),
               "Left Taskbar Maximized: primary starts at taskbar.right + 4 with width 72");
        Expect(leftMax.fallback.has_value() &&
               RectEqual(*leftMax.fallback, expectedLeftFallback),
               "Left Taskbar Maximized: fallback covers space right of left taskbar");
        Expect(!RectIntersects(leftMax.primary, tbLeft) &&
               !RectIntersects(*leftMax.fallback, tbLeft),
               "Left Taskbar Maximized: does not intersect left taskbar");

        // Right taskbar: [1860, 0, 1920, 1080]. Safety gap 4px -> right boundary = 1856
        const RECT tbRight{1860, 0, 1920, 1080};
        CaptureRegions rightMax = CalculateCaptureRegions(
            monitor, tbRight, TaskbarEdge::Right, Scene::Maximized, false);
        const RECT expectedRightPrimary{1784, 0, 1856, 1080};
        const RECT expectedRightFallback{0, 0, 1856, 1080};
        Expect(RectEqual(rightMax.primary, expectedRightPrimary),
               "Right Taskbar Maximized: primary ends at taskbar.left - 4 with width 72");
        Expect(rightMax.fallback.has_value() &&
               RectEqual(*rightMax.fallback, expectedRightFallback),
               "Right Taskbar Maximized: fallback covers space left of right taskbar");
        Expect(!RectIntersects(rightMax.primary, tbRight) &&
               !RectIntersects(*rightMax.fallback, tbRight),
               "Right Taskbar Maximized: does not intersect right taskbar");
    }

    // -------------------------------------------------------------------------
    // Case 6: Auto-Hide Taskbar Rectangles
    // Auto-hide taskbar collapses to monitor edge (e.g. 2px sliver [0, 1078, 1920, 1080]).
    // Available capture area extends to monitor edge minus safety gap (bottom = 1076).
    // -------------------------------------------------------------------------
    {
        const RECT monitor{0, 0, 1920, 1080};
        const RECT tbAutoHide{0, 1078, 1920, 1080};

        CaptureRegions autoHideDesktop = CalculateCaptureRegions(
            monitor, tbAutoHide, TaskbarEdge::Bottom, Scene::Desktop, true);
        const RECT expectedAutoHide{0, 0, 1920, 1076};
        Expect(RectEqual(autoHideDesktop.primary, expectedAutoHide),
               "Auto-Hide Desktop: available capture area extends to monitor bottom minus 4px safety gap");
        Expect(RectHeight(autoHideDesktop.primary) == 1076,
               "Auto-Hide Desktop: height is 1076 (larger than 1028 for normal taskbar)");
    }

    // -------------------------------------------------------------------------
    // Case 7: AdaptiveSampleRequest structure contract
    // Verifies the per-monitor request structure contract
    // -------------------------------------------------------------------------
    {
        AdaptiveSampleRequest request{};
        request.monitor = reinterpret_cast<HMONITOR>(static_cast<uintptr_t>(0x1234));
        request.scene = Scene::Windowed;
        request.mode = VisualMode::FullBar;
        request.primaryRect = RECT{0, 0, 1920, 1028};
        request.fallbackRect = std::nullopt;
        request.generation = 42;
        request.requiresForegroundValidation = false;

        Expect(request.monitor == reinterpret_cast<HMONITOR>(static_cast<uintptr_t>(0x1234)),
               "AdaptiveSampleRequest: monitor handle preserved");
        Expect(request.scene == Scene::Windowed,
               "AdaptiveSampleRequest: resolved scene preserved");
        Expect(request.mode == VisualMode::FullBar,
               "AdaptiveSampleRequest: visual mode preserved");
        Expect(!request.requiresForegroundValidation,
               "AdaptiveSampleRequest: Desktop/Windowed composition does not require foreground validation");
    }

    // Stable solid-black content probes broadly once, then backs off for a
    // bounded interval before checking again.
    {
        AdaptiveSampleRequest request{};
        request.monitor = reinterpret_cast<HMONITOR>(static_cast<uintptr_t>(1));
        request.scene = Scene::Maximized;
        request.fallbackRect = RECT{0, 0, 1920, 1028};
        request.generation = 10;
        request.window = reinterpret_cast<HWND>(static_cast<uintptr_t>(2));
        FallbackProbeState state{};

        Expect(adaptive_taskbar_morph::ShouldProbeFallback(
                   state, request, true, 1000),
               "First black primary sample probes the broader region");
        adaptive_taskbar_morph::RecordProbeResult(
            state, request, true, true, 1000);
        Expect(!adaptive_taskbar_morph::ShouldProbeFallback(
                   state, request, true, 1001),
               "Confirmed solid black suppresses repeated broad probes");
        Expect(adaptive_taskbar_morph::ShouldProbeFallback(
                   state, request, true,
                   1000 + adaptive_taskbar_morph::kStableBlackProbeSuppressionIntervalMs),
               "Stable black is re-probed after the bounded interval");
    }

    // Black bars keep broad sampling active, while request identity changes
    // immediately invalidate a prior solid-black suppression decision.
    {
        AdaptiveSampleRequest request{};
        request.monitor = reinterpret_cast<HMONITOR>(static_cast<uintptr_t>(3));
        request.scene = Scene::Maximized;
        request.fallbackRect = RECT{0, 0, 1920, 1028};
        request.generation = 20;
        request.window = reinterpret_cast<HWND>(static_cast<uintptr_t>(4));
        FallbackProbeState state{};

        adaptive_taskbar_morph::RecordProbeResult(
            state, request, true, false, 2000);
        Expect(adaptive_taskbar_morph::ShouldProbeFallback(
                   state, request, true, 2001),
               "Black primary with non-black broader content keeps probing");

        adaptive_taskbar_morph::RecordProbeResult(
            state, request, true, true, 2000);
        request.generation++;
        Expect(adaptive_taskbar_morph::ShouldProbeFallback(
                   state, request, true, 2001),
               "Generation changes invalidate suppression immediately");

        adaptive_taskbar_morph::RecordProbeResult(
            state, request, true, true, 2001);
        request.window = reinterpret_cast<HWND>(static_cast<uintptr_t>(5));
        Expect(adaptive_taskbar_morph::ShouldProbeFallback(
                   state, request, true, 2002),
               "Source-window changes invalidate suppression immediately");

        adaptive_taskbar_morph::RecordProbeResult(
            state, request, true, true, 2002);
        request.scene = Scene::Windowed;
        Expect(!adaptive_taskbar_morph::ShouldProbeFallback(
                   state, request, false, 2003),
               "Scene changes clear suppression when no fallback is needed");
    }

    // -------------------------------------------------------------------------
    // Case 8: Direct IsAllBlack tests
    // -------------------------------------------------------------------------
    {
        using adaptive_taskbar_morph::RgbColor;
        using adaptive_taskbar_morph::kSpatialCaptureSampleCount;

        std::array<RgbColor, kSpatialCaptureSampleCount> allBlack{};
        Expect(adaptive_taskbar_morph::IsAllBlack(allBlack),
               "IsAllBlack: all zeros must return true");

        auto copy = allBlack;
        copy[0].r = 1;
        Expect(!adaptive_taskbar_morph::IsAllBlack(copy),
               "IsAllBlack: non-zero red at first index must return false");

        copy = allBlack;
        copy[4].g = 1;
        Expect(!adaptive_taskbar_morph::IsAllBlack(copy),
               "IsAllBlack: non-zero green at middle index must return false");

        copy = allBlack;
        copy[copy.size() - 1].b = 1;
        Expect(!adaptive_taskbar_morph::IsAllBlack(copy),
               "IsAllBlack: non-zero blue at last index must return false");

        std::vector<RgbColor> emptyVec;
        Expect(adaptive_taskbar_morph::IsAllBlack(emptyVec),
               "IsAllBlack: empty span must return true");

        std::vector<RgbColor> nonBlackVec{{0, 0, 0}, {0, 5, 0}};
        Expect(!adaptive_taskbar_morph::IsAllBlack(nonBlackVec),
               "IsAllBlack: span with non-black sample must return false");
    }

    // -------------------------------------------------------------------------
    // Case 9: Direct SelectAdaptiveSamples tests
    // -------------------------------------------------------------------------
    {
        using adaptive_taskbar_morph::RgbColor;
        using adaptive_taskbar_morph::kSpatialCaptureSampleCount;
        using Samples = std::array<RgbColor, kSpatialCaptureSampleCount>;

        Samples primaryColor{};
        for (auto& s : primaryColor) { s = {10, 20, 30}; }
        Samples fallbackColor{};
        for (auto& s : fallbackColor) { s = {40, 50, 60}; }
        Samples blackSamples{};

        // Value overload:
        // 1) Primary is not black -> keeps primary even if fallback is present
        auto chosen = adaptive_taskbar_morph::SelectAdaptiveSamples(
            primaryColor, false, std::optional(fallbackColor), false);
        Expect(chosen[0].r == 10 && chosen[0].g == 20 && chosen[0].b == 30,
               "SelectAdaptiveSamples: non-black primary must be preserved");

        // 2) Primary is black, fallback is non-black -> selects fallback
        chosen = adaptive_taskbar_morph::SelectAdaptiveSamples(
            blackSamples, true, std::optional(fallbackColor), false);
        Expect(chosen[0].r == 40 && chosen[0].g == 50 && chosen[0].b == 60,
               "SelectAdaptiveSamples: black primary with non-black fallback selects fallback");

        // 3) Primary is black, fallback is black -> keeps primary
        chosen = adaptive_taskbar_morph::SelectAdaptiveSamples(
            blackSamples, true, std::optional(blackSamples), true);
        Expect(chosen[0].r == 0 && chosen[0].g == 0 && chosen[0].b == 0,
               "SelectAdaptiveSamples: black primary with black fallback retains primary");

        // 4) Primary is black, fallback is nullopt -> retains primary
        chosen = adaptive_taskbar_morph::SelectAdaptiveSamples(
            blackSamples, true, std::optional<Samples>(std::nullopt), true);
        Expect(chosen[0].r == 0,
               "SelectAdaptiveSamples: black primary without fallback retains primary");

        // Optional overload:
        std::optional<Samples> optPrimary = primaryColor;
        std::optional<Samples> optFallback = fallbackColor;
        std::optional<Samples> optBlack = blackSamples;
        std::optional<Samples> optNull = std::nullopt;

        // Non-black primary keeps primary
        auto optChosen = adaptive_taskbar_morph::SelectAdaptiveSamples(
            optPrimary, false, optFallback, false);
        Expect(optChosen.has_value() && (*optChosen)[0].r == 10,
               "SelectAdaptiveSamples (opt): non-black primary preserved");

        // Black primary with valid non-black fallback selects fallback
        optChosen = adaptive_taskbar_morph::SelectAdaptiveSamples(
            optBlack, true, optFallback, false);
        Expect(optChosen.has_value() && (*optChosen)[0].r == 40,
               "SelectAdaptiveSamples (opt): black primary selects fallback");

        // Null primary with valid fallback selects fallback
        optChosen = adaptive_taskbar_morph::SelectAdaptiveSamples(
            optNull, true, optFallback, false);
        Expect(optChosen.has_value() && (*optChosen)[0].r == 40,
               "SelectAdaptiveSamples (opt): null primary selects fallback");

        // Null primary with null fallback returns null
        optChosen = adaptive_taskbar_morph::SelectAdaptiveSamples(
            optNull, true, optNull, true);
        Expect(!optChosen.has_value(),
               "SelectAdaptiveSamples (opt): both null returns nullopt");
    }

    // -------------------------------------------------------------------------
    // Case 10: Capture weighting tests for Bottom, Top, Left, and Right edges
    // -------------------------------------------------------------------------
    {
        const int width = 100;
        const int height = 72;

        // Bottom edge: lower half (y >= 36) has weight 3, upper half (y < 36) has weight 2
        Expect(adaptive_taskbar_morph::CalculateCapturePixelWeight(
                   50, 0, width, height, TaskbarEdge::Bottom) == 2,
               "Bottom weighting: y=0 (top, far from bottom taskbar) must have weight 2");
        Expect(adaptive_taskbar_morph::CalculateCapturePixelWeight(
                   50, 35, width, height, TaskbarEdge::Bottom) == 2,
               "Bottom weighting: y=35 (upper half) must have weight 2");
        Expect(adaptive_taskbar_morph::CalculateCapturePixelWeight(
                   50, 36, width, height, TaskbarEdge::Bottom) == 3,
               "Bottom weighting: y=36 (lower half boundary) must have weight 3");
        Expect(adaptive_taskbar_morph::CalculateCapturePixelWeight(
                   50, 71, width, height, TaskbarEdge::Bottom) == 3,
               "Bottom weighting: y=71 (bottom, nearest taskbar) must have weight 3");

        // Top edge: upper half (y < 36) has weight 3, lower half (y >= 36) has weight 2
        Expect(adaptive_taskbar_morph::CalculateCapturePixelWeight(
                   50, 0, width, height, TaskbarEdge::Top) == 3,
               "Top weighting: y=0 (top, nearest top taskbar) must have weight 3");
        Expect(adaptive_taskbar_morph::CalculateCapturePixelWeight(
                   50, 35, width, height, TaskbarEdge::Top) == 3,
               "Top weighting: y=35 (upper half) must have weight 3");
        Expect(adaptive_taskbar_morph::CalculateCapturePixelWeight(
                   50, 36, width, height, TaskbarEdge::Top) == 2,
               "Top weighting: y=36 (lower half boundary) must have weight 2");
        Expect(adaptive_taskbar_morph::CalculateCapturePixelWeight(
                   50, 71, width, height, TaskbarEdge::Top) == 2,
               "Top weighting: y=71 (bottom, far from top taskbar) must have weight 2");

        // Left edge: left half (x < 50) has weight 3, right half (x >= 50) has weight 2
        Expect(adaptive_taskbar_morph::CalculateCapturePixelWeight(
                   0, 36, width, height, TaskbarEdge::Left) == 3,
               "Left weighting: x=0 (nearest left taskbar) must have weight 3");
        Expect(adaptive_taskbar_morph::CalculateCapturePixelWeight(
                   49, 36, width, height, TaskbarEdge::Left) == 3,
               "Left weighting: x=49 (left half) must have weight 3");
        Expect(adaptive_taskbar_morph::CalculateCapturePixelWeight(
                   50, 36, width, height, TaskbarEdge::Left) == 2,
               "Left weighting: x=50 (right half boundary) must have weight 2");
        Expect(adaptive_taskbar_morph::CalculateCapturePixelWeight(
                   99, 36, width, height, TaskbarEdge::Left) == 2,
               "Left weighting: x=99 (far from left taskbar) must have weight 2");

        // Right edge: right half (x >= 50) has weight 3, left half (x < 50) has weight 2
        Expect(adaptive_taskbar_morph::CalculateCapturePixelWeight(
                   0, 36, width, height, TaskbarEdge::Right) == 2,
               "Right weighting: x=0 (far from right taskbar) must have weight 2");
        Expect(adaptive_taskbar_morph::CalculateCapturePixelWeight(
                   49, 36, width, height, TaskbarEdge::Right) == 2,
               "Right weighting: x=49 (left half) must have weight 2");
        Expect(adaptive_taskbar_morph::CalculateCapturePixelWeight(
                   50, 36, width, height, TaskbarEdge::Right) == 3,
               "Right weighting: x=50 (right half boundary) must have weight 3");
        Expect(adaptive_taskbar_morph::CalculateCapturePixelWeight(
                   99, 36, width, height, TaskbarEdge::Right) == 3,
               "Right weighting: x=99 (nearest right taskbar) must have weight 3");
    }

    // -------------------------------------------------------------------------
    // Case 11: Per-monitor maximized sampling identity stability across focus moves
    // -------------------------------------------------------------------------
    {
        using adaptive_taskbar_morph::ResolveSampleTargetIdentity;
        using adaptive_taskbar_morph::SampleTargetIdentity;

        HMONITOR mon1 = reinterpret_cast<HMONITOR>(static_cast<uintptr_t>(0x100));
        HMONITOR mon2 = reinterpret_cast<HMONITOR>(static_cast<uintptr_t>(0x200));
        HWND win1 = reinterpret_cast<HWND>(static_cast<uintptr_t>(0x111));
        HWND win2 = reinterpret_cast<HWND>(static_cast<uintptr_t>(0x222));

        // State 1: Foreground is win1 on mon1. Both mon1 and mon2 have maximized windows.
        SampleTargetIdentity idM1_fg1 = ResolveSampleTargetIdentity(
            Scene::Maximized, mon1, win1, mon1, win1, win1);
        Expect(idM1_fg1.window == win1, "M1 with foreground win1 has window win1");
        Expect(idM1_fg1.anchorWindow == win1, "M1 with foreground win1 has anchor win1");
        Expect(idM1_fg1.requiresForegroundValidation,
               "M1 with active foreground requires foreground validation");

        SampleTargetIdentity idM2_fg1 = ResolveSampleTargetIdentity(
            Scene::Maximized, mon2, win1, mon1, win2, win2);
        Expect(idM2_fg1.window == win2, "M2 while foreground is on M1 preserves window win2");
        Expect(idM2_fg1.anchorWindow == win2, "M2 while foreground is on M1 preserves anchor win2");
        Expect(!idM2_fg1.requiresForegroundValidation,
               "M2 while foreground is on M1 must NOT require foreground validation");

        // State 2: Focus moves to win2 on mon2!
        SampleTargetIdentity idM1_fg2 = ResolveSampleTargetIdentity(
            Scene::Maximized, mon1, win2, mon2, win1, win1);
        Expect(idM1_fg2.window == win1,
               "M1 while foreground moved to M2 STABLY retains window win1");
        Expect(idM1_fg2.anchorWindow == win1,
               "M1 while foreground moved to M2 STABLY retains anchor win1");
        Expect(!idM1_fg2.requiresForegroundValidation,
               "M1 after focus moved to M2 must NOT require foreground validation");

        SampleTargetIdentity idM2_fg2 = ResolveSampleTargetIdentity(
            Scene::Maximized, mon2, win2, mon2, win2, win2);
        Expect(idM2_fg2.window == win2,
               "M2 with foreground win2 STABLY retains window win2");
        Expect(idM2_fg2.anchorWindow == win2,
               "M2 with foreground win2 STABLY retains anchor win2");
        Expect(idM2_fg2.requiresForegroundValidation,
               "M2 with active foreground now requires foreground validation");

        // Across focus switches, M1's window is ALWAYS win1, M2's window is ALWAYS win2
        Expect(idM1_fg1.window == idM1_fg2.window,
               "M1 sampling identity window is strictly invariant across focus switches");
        Expect(idM2_fg1.window == idM2_fg2.window,
               "M2 sampling identity window is strictly invariant across focus switches");

        // State 3: Non-maximized dialog dialogWin on mon1 is foreground over maximized win1
        HWND dialogWin = reinterpret_cast<HWND>(static_cast<uintptr_t>(0x119));
        SampleTargetIdentity idM1_dialog = ResolveSampleTargetIdentity(
            Scene::Maximized, mon1, dialogWin, mon1, win1, win1);
        Expect(idM1_dialog.window == win1,
               "M1 with dialog foreground preserves maximized target window win1");
        Expect(idM1_dialog.anchorWindow == win1,
               "M1 with dialog foreground preserves maximized anchor window win1");
        Expect(!idM1_dialog.requiresForegroundValidation,
               "M1 with dialog foreground does NOT require foreground validation for background target");
        Expect(idM1_dialog.window == idM1_fg1.window,
               "M1 sampling identity remains strictly invariant when dialog opens");

        // Desktop scene never targets windows or validates foreground
        SampleTargetIdentity idDesktop = ResolveSampleTargetIdentity(
            Scene::Desktop, mon1, win1, mon1, win1, win1);
        Expect(idDesktop.window == nullptr && idDesktop.anchorWindow == nullptr &&
               !idDesktop.requiresForegroundValidation,
               "Desktop scene identity is always null and requires no validation");

        // Windowed scene preserves tracked target without foreground validation
        SampleTargetIdentity idWindowed = ResolveSampleTargetIdentity(
            Scene::Windowed, mon1, win1, mon1, win1, win1);
        Expect(idWindowed.window == win1 && idWindowed.anchorWindow == win1 &&
               !idWindowed.requiresForegroundValidation,
               "Windowed scene preserves identity without foreground validation");
    }

    std::cout << "adaptive-taskbar-morph capture sources tests passed\n";
    return 0;
}

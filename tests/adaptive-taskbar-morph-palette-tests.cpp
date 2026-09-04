#define ADAPTIVE_TASKBAR_MORPH_LOGIC_TEST
#include "../mods/adaptive-taskbar-morph.wh.cpp"

#include <algorithm>
#include <cmath>
#include <cstdint>
#include <cstdlib>
#include <iostream>
#include <span>
#include <vector>

namespace {

void Expect(bool condition, const char* message) {
    if (!condition) {
        std::cerr << "FAILED: " << message << '\n';
        std::exit(1);
    }
}
int Chroma(adaptive_taskbar_morph::RgbColor c) {
    return std::max({c.r, c.g, c.b}) - std::min({c.r, c.g, c.b});
}

double Luminance(adaptive_taskbar_morph::RgbColor c) {
    return 0.2126 * c.r + 0.7152 * c.g + 0.0722 * c.b;
}

double ColorDistance(adaptive_taskbar_morph::RgbColor a,
                     adaptive_taskbar_morph::RgbColor b) {
    double dr = static_cast<double>(a.r) - b.r;
    double dg = static_cast<double>(a.g) - b.g;
    double db = static_cast<double>(a.b) - b.b;
    return std::sqrt(dr * dr + dg * dg + db * db);
}

}  // namespace

int main() {
    using adaptive_taskbar_morph::AdaptiveProfile;
    using adaptive_taskbar_morph::ApplyPaletteProfile;
    using adaptive_taskbar_morph::BlendSpatialPalette;
    using adaptive_taskbar_morph::BuildSpatialPalette;
    using adaptive_taskbar_morph::HarmonizeSpatialStops;
    using adaptive_taskbar_morph::InterpolateSpatialPalette;
    using adaptive_taskbar_morph::PaletteChangeThreshold;
    using adaptive_taskbar_morph::PartitionSpatialSamples;
    using adaptive_taskbar_morph::PerceptualColorDistance;
    using adaptive_taskbar_morph::ReduceZoneRobustly;
    using adaptive_taskbar_morph::RgbColor;
    using adaptive_taskbar_morph::ShouldAcceptPaletteChange;
    using adaptive_taskbar_morph::SpatialPalette;
    using adaptive_taskbar_morph::SpatialSampleSet;

    // Existing profile contract baseline
    Expect(static_cast<int>(AdaptiveProfile::Subtle) !=
               static_cast<int>(AdaptiveProfile::Balanced),
           "Subtle and Balanced profiles are distinct");
    Expect(static_cast<int>(AdaptiveProfile::Balanced) !=
               static_cast<int>(AdaptiveProfile::Vibrant),
           "Balanced and Vibrant profiles are distinct");
    Expect(adaptive_taskbar_morph::GetDefaultAdaptiveProfile() ==
               AdaptiveProfile::Balanced,
           "Balanced is the default adaptive profile");

    // Production sampling topology: three independent observations per zone.
    {
        std::vector<RgbColor> orderedSamples{
            RgbColor{20, 30, 60},
            RgbColor{22, 32, 62},
            RgbColor{255, 255, 255},
            RgbColor{80, 30, 20},
            RgbColor{82, 32, 22},
            RgbColor{255, 0, 255},
            RgbColor{20, 70, 65},
            RgbColor{22, 72, 67},
            RgbColor{255, 255, 255},
        };

        SpatialSampleSet productionShape =
            PartitionSpatialSamples(orderedSamples);
        Expect(productionShape.left.size() == 3 &&
                   productionShape.center.size() == 3 &&
                   productionShape.right.size() == 3,
               "Production topology: every spatial zone has three independent observations");
        Expect(productionShape.left.front() == orderedSamples.front() &&
                   productionShape.right.back() == orderedSamples.back(),
               "Production topology: ordered samples retain left-to-right mapping");

        SpatialPalette robust =
            BuildSpatialPalette(productionShape, AdaptiveProfile::Balanced);
        Expect(robust.left.b > robust.left.r,
               "Production topology: isolated white does not erase the left blue zone");
        Expect(robust.center.r > robust.center.b,
               "Production topology: isolated magenta does not erase the warm center zone");
        Expect(robust.right.g > robust.right.r,
               "Production topology: isolated white does not erase the right teal zone");
    }

    // 1. Spatial red / green / blue left-center-right input
    {
        SpatialSampleSet rgbSamples{
            .left = {
                RgbColor{220, 20, 25},
                RgbColor{240, 30, 20},
                RgbColor{210, 15, 30},
                RgbColor{230, 25, 20},
            },
            .center = {
                RgbColor{20, 210, 30},
                RgbColor{25, 230, 35},
                RgbColor{15, 200, 25},
                RgbColor{30, 220, 40},
            },
            .right = {
                RgbColor{20, 30, 220},
                RgbColor{25, 35, 240},
                RgbColor{15, 25, 210},
                RgbColor{30, 40, 230},
            },
        };

        SpatialPalette palette = BuildSpatialPalette(rgbSamples, AdaptiveProfile::Balanced);

        // Left is red-dominant
        Expect(palette.left.r > palette.left.g && palette.left.r > palette.left.b,
               "Spatial RGB: left zone is red dominant");
        // Center is green-dominant
        Expect(palette.center.g > palette.center.r && palette.center.g > palette.center.b,
               "Spatial RGB: center zone is green dominant");
        // Right is blue-dominant
        Expect(palette.right.b > palette.right.r && palette.right.b > palette.right.g,
               "Spatial RGB: right zone is blue dominant");

        // Zones remain distinct across the bar
        Expect(palette.left != palette.center, "Spatial RGB: left and center are distinct");
        Expect(palette.center != palette.right, "Spatial RGB: center and right are distinct");
        Expect(palette.left != palette.right, "Spatial RGB: left and right are distinct");
    }

    // 2. Cool / Warm / Mixed scenes
    {
        // Cool scene: deep navy, cyan-teal, cool slate (#071B3C, #08737C, #144A7A)
        SpatialSampleSet coolSamples{
            .left = {
                RgbColor{7, 27, 60},
                RgbColor{10, 32, 68},
                RgbColor{8, 25, 55},
            },
            .center = {
                RgbColor{8, 115, 124},
                RgbColor{12, 125, 134},
                RgbColor{10, 110, 118},
            },
            .right = {
                RgbColor{20, 74, 122},
                RgbColor{24, 82, 130},
                RgbColor{18, 70, 115},
            },
        };

        // Warm scene: dark wine, burnt orange, berry (#491020, #B34320, #741B52)
        SpatialSampleSet warmSamples{
            .left = {
                RgbColor{73, 16, 32},
                RgbColor{80, 20, 38},
                RgbColor{68, 14, 28},
            },
            .center = {
                RgbColor{179, 67, 32},
                RgbColor{190, 75, 38},
                RgbColor{170, 60, 28},
            },
            .right = {
                RgbColor{116, 27, 82},
                RgbColor{125, 32, 90},
                RgbColor{110, 24, 76},
            },
        };

        // Mixed scene: cyan left, purple center, magenta right (#00A6C8, #6D28D9, #DB2777)
        SpatialSampleSet mixedSamples{
            .left = {
                RgbColor{0, 166, 200},
                RgbColor{5, 175, 210},
                RgbColor{0, 158, 190},
            },
            .center = {
                RgbColor{109, 40, 217},
                RgbColor{118, 48, 228},
                RgbColor{102, 35, 208},
            },
            .right = {
                RgbColor{219, 39, 119},
                RgbColor{230, 45, 128},
                RgbColor{210, 35, 112},
            },
        };

        SpatialPalette coolPalette = BuildSpatialPalette(coolSamples, AdaptiveProfile::Balanced);
        SpatialPalette warmPalette = BuildSpatialPalette(warmSamples, AdaptiveProfile::Balanced);
        SpatialPalette mixedPalette = BuildSpatialPalette(mixedSamples, AdaptiveProfile::Balanced);

        // Scene character invariants
        Expect(coolPalette.center.b > coolPalette.center.r &&
                   coolPalette.center.g > coolPalette.center.r,
               "Cool scene: center maintains cool hue (blue & green > red)");
        Expect(warmPalette.center.r > warmPalette.center.b &&
                   warmPalette.center.r > warmPalette.center.g,
               "Warm scene: center maintains warm hue (red > blue & green)");
        Expect(mixedPalette.left.b > mixedPalette.left.r &&
                   mixedPalette.right.r > mixedPalette.right.g,
               "Mixed scene: preserves spatial cool-to-warm variance across stops");

        // Mutual scene differentiation (at least 18 RGB units apart, matching verify-adaptive-pixels.ps1)
        Expect(ColorDistance(coolPalette.center, warmPalette.center) >= 18.0,
               "Cool and Warm scene center colors are distinctly differentiated (>= 18.0)");
        Expect(ColorDistance(coolPalette.center, mixedPalette.center) >= 18.0,
               "Cool and Mixed scene center colors are distinctly differentiated (>= 18.0)");
        Expect(ColorDistance(warmPalette.center, mixedPalette.center) >= 18.0,
               "Warm and Mixed scene center colors are distinctly differentiated (>= 18.0)");
    }

    // 3. Isolated white and saturated outliers
    {
        // Dark blue base zone with 7 consistent pixels
        std::vector<RgbColor> cleanZone{
            RgbColor{15, 30, 60},
            RgbColor{16, 32, 62},
            RgbColor{14, 28, 58},
            RgbColor{15, 30, 60},
            RgbColor{16, 31, 61},
            RgbColor{15, 29, 59},
            RgbColor{14, 30, 60},
        };

        // Same zone corrupted by an isolated pure white outlier and an isolated saturated magenta outlier
        std::vector<RgbColor> outlierZone = cleanZone;
        outlierZone.push_back(RgbColor{255, 255, 255});  // isolated white outlier
        outlierZone.push_back(RgbColor{255, 0, 255});    // isolated saturated outlier

        RgbColor cleanReduced = ReduceZoneRobustly(cleanZone);
        RgbColor outlierReduced = ReduceZoneRobustly(outlierZone);

        // Outlier rejection invariant: single outliers do not skew the zone significantly
        Expect(std::abs(Luminance(outlierReduced) - Luminance(cleanReduced)) < 12.0,
               "Isolated outliers: luminance shift is bounded under 12.0");
        Expect(ColorDistance(outlierReduced, cleanReduced) < 20.0,
               "Isolated outliers: color distance shift is bounded under 20.0");
        Expect(outlierReduced.b > outlierReduced.r && outlierReduced.b > outlierReduced.g,
               "Isolated outliers: zone remains blue dominant despite white/magenta outliers");
        Expect(outlierReduced.r < 50,
               "Isolated outliers: red channel does not spike from saturated outlier");
    }

    // 4. Almost-black and almost-white inputs
    {
        // Near-black samples
        std::vector<RgbColor> nearBlackZone{
            RgbColor{0, 0, 0},
            RgbColor{2, 1, 3},
            RgbColor{1, 2, 1},
            RgbColor{0, 1, 0},
        };
        RgbColor nearBlackReduced = ReduceZoneRobustly(nearBlackZone);
        Expect(nearBlackReduced.r >= 0 && nearBlackReduced.g >= 0 && nearBlackReduced.b >= 0,
               "Almost-black: channel values do not underflow");
        Expect(Luminance(nearBlackReduced) <= 15.0,
               "Almost-black: reduced luminance remains near black baseline");

        // Near-white samples
        std::vector<RgbColor> nearWhiteZone{
            RgbColor{255, 255, 255},
            RgbColor{250, 252, 254},
            RgbColor{254, 253, 255},
            RgbColor{252, 250, 251},
        };
        RgbColor nearWhiteReduced = ReduceZoneRobustly(nearWhiteZone);

        // Clamped luminance ceiling invariant: taskbar must not be blinding white
        Expect(Luminance(nearWhiteReduced) <= 200.0,
               "Almost-white: reduced luminance is clamped below 200.0 for taskbar contrast");
        Expect(nearWhiteReduced.r <= 200 && nearWhiteReduced.g <= 200 && nearWhiteReduced.b <= 200,
               "Almost-white: channels are clamped to prevent unconstrained white wash");
    }

    // 5. Legitimate solid colors
    {
        // Uniform solid slate blue across all zones
        SpatialSampleSet solidSamples{
            .left = {RgbColor{26, 75, 140}, RgbColor{26, 75, 140}},
            .center = {RgbColor{26, 75, 140}, RgbColor{26, 75, 140}},
            .right = {RgbColor{26, 75, 140}, RgbColor{26, 75, 140}},
        };

        SpatialPalette solidPalette = BuildSpatialPalette(solidSamples, AdaptiveProfile::Balanced);

        // Legitimate solid color is preserved as a valid, stable palette (no fallback error)
        Expect(solidPalette.center.b > solidPalette.center.r &&
                   solidPalette.center.b > solidPalette.center.g,
               "Solid color: maintains blue dominance in center");
        Expect(ColorDistance(solidPalette.left, solidPalette.center) < 15.0,
               "Solid color: left and center remain closely matched in uniform scene");
        Expect(ColorDistance(solidPalette.right, solidPalette.center) < 15.0,
               "Solid color: right and center remain closely matched in uniform scene");
    }

    // 6. Extreme neighboring hues requiring cohesion
    {
        // Adjacent stops with 180-degree opposing hues (cyan vs bright orange-red)
        SpatialPalette rawPalette{
            .left = RgbColor{0, 190, 220},    // saturated cyan
            .center = RgbColor{240, 60, 20},  // saturated orange-red
            .right = RgbColor{0, 190, 220},   // saturated cyan
        };

        SpatialPalette harmonized = HarmonizeSpatialStops(rawPalette);

        // Cohesion pass pulls extreme neighboring stops toward shared perceptual midpoint
        double rawDistance = ColorDistance(rawPalette.left, rawPalette.center);
        double harmonizedDistance = ColorDistance(harmonized.left, harmonized.center);
        Expect(harmonizedDistance < rawDistance,
               "Harmonization: extreme adjacent hue disparity is reduced toward midpoint");

        // Spatial identity is preserved (no collapse into identical colors or inversion)
        Expect(harmonized.left != harmonized.center,
               "Harmonization: adjacent stops do not collapse into identical color");
        Expect(harmonized.left.b > harmonized.left.r,
               "Harmonization: left stop retains cyan/blue hue identity");
        Expect(harmonized.center.r > harmonized.center.b,
               "Harmonization: center stop retains warm/red hue identity");

        SpatialPalette blackWhite{
            .left = RgbColor{0, 0, 0},
            .center = RgbColor{255, 255, 255},
            .right = RgbColor{255, 255, 255},
        };
        SpatialPalette linearMidpoint = HarmonizeSpatialStops(blackWhite);
        Expect(linearMidpoint.left.r >= 37,
               "Harmonization: cohesion moves through a linear-light midpoint rather than a dark sRGB midpoint");
    }

    // 7. Subtle / Balanced / Vibrant ordering
    {
        SpatialSampleSet saturatedSamples{
            .left = {RgbColor{210, 40, 60}, RgbColor{220, 50, 70}},
            .center = {RgbColor{30, 180, 160}, RgbColor{40, 190, 170}},
            .right = {RgbColor{50, 60, 220}, RgbColor{60, 70, 230}},
        };

        SpatialPalette subtle = BuildSpatialPalette(saturatedSamples, AdaptiveProfile::Subtle);
        SpatialPalette balanced = BuildSpatialPalette(saturatedSamples, AdaptiveProfile::Balanced);
        SpatialPalette vibrant = BuildSpatialPalette(saturatedSamples, AdaptiveProfile::Vibrant);

        // Profile ordering invariant: chroma(Subtle) <= chroma(Balanced) <= chroma(Vibrant)
        Expect(Chroma(subtle.center) <= Chroma(balanced.center),
               "Profile ordering: Subtle center chroma <= Balanced center chroma");
        Expect(Chroma(balanced.center) <= Chroma(vibrant.center),
               "Profile ordering: Balanced center chroma <= Vibrant center chroma");
        Expect(Chroma(subtle.center) < Chroma(vibrant.center),
               "Profile ordering: Subtle center chroma strictly < Vibrant center chroma");

        Expect(Chroma(subtle.left) <= Chroma(balanced.left),
               "Profile ordering: Subtle left chroma <= Balanced left chroma");
        Expect(Chroma(balanced.left) <= Chroma(vibrant.left),
               "Profile ordering: Balanced left chroma <= Vibrant left chroma");

        SpatialPalette grayscaleContrast{
            .left = RgbColor{40, 40, 40},
            .center = RgbColor{100, 100, 100},
            .right = RgbColor{160, 160, 160},
        };
        SpatialPalette subtleContrast =
            ApplyPaletteProfile(grayscaleContrast, AdaptiveProfile::Subtle);
        SpatialPalette balancedContrast =
            ApplyPaletteProfile(grayscaleContrast, AdaptiveProfile::Balanced);
        SpatialPalette vibrantContrast =
            ApplyPaletteProfile(grayscaleContrast, AdaptiveProfile::Vibrant);
        double subtleSpan = PerceptualColorDistance(
            subtleContrast.left, subtleContrast.right);
        double balancedSpan = PerceptualColorDistance(
            balancedContrast.left, balancedContrast.right);
        double vibrantSpan = PerceptualColorDistance(
            vibrantContrast.left, vibrantContrast.right);
        Expect(subtleSpan < balancedSpan && balancedSpan < vibrantSpan,
               "Profile ordering: spatial contrast increases from Subtle through Balanced to Vibrant");

        SpatialSampleSet extremeSamples{
            .left = {RgbColor{255, 0, 0}},
            .center = {RgbColor{0, 255, 0}},
            .right = {RgbColor{0, 0, 255}},
        };
        SpatialPalette constrained =
            BuildSpatialPalette(extremeSamples, AdaptiveProfile::Vibrant);
        for (RgbColor stop :
             {constrained.left, constrained.center, constrained.right}) {
            Expect(std::max({stop.r, stop.g, stop.b}) <= 195,
                   "Vibrant safety: channel ceiling is enforced after profile scaling");
            Expect(Chroma(stop) <= 160,
                   "Vibrant safety: chroma ceiling is enforced after profile scaling");
            Expect(Luminance(stop) <= 180.5,
                   "Vibrant safety: luminance ceiling is enforced after profile scaling");
        }
    }

    // 8. Perceptual threshold and hysteresis
    {
        SpatialPalette current{
            .left = RgbColor{30, 40, 80},
            .center = RgbColor{40, 60, 100},
            .right = RgbColor{30, 40, 80},
        };

        // Identical palette: no change accepted
        Expect(!ShouldAcceptPaletteChange(current, current),
               "Threshold: identical palette change is rejected");

        // Sub-threshold imperceptible drift (jitter <= 2 RGB units)
        SpatialPalette jitter{
            .left = RgbColor{31, 40, 80},
            .center = RgbColor{40, 61, 99},
            .right = RgbColor{30, 41, 80},
        };
        Expect(!ShouldAcceptPaletteChange(current, jitter),
               "Hysteresis: sub-threshold jitter change is rejected");

        Expect(PaletteChangeThreshold(AdaptiveProfile::Subtle) >
                   PaletteChangeThreshold(AdaptiveProfile::Balanced) &&
                   PaletteChangeThreshold(AdaptiveProfile::Balanced) >
                       PaletteChangeThreshold(AdaptiveProfile::Vibrant),
               "Hysteresis: profile thresholds order temporal responsiveness");

        SpatialPalette profileBoundary = current;
        profileBoundary.center = RgbColor{48, 68, 108};
        Expect(PerceptualColorDistance(current.center,
                                       profileBoundary.center) > 2.5,
               "Hysteresis fixture crosses the Vibrant perceptual threshold");
        Expect(!ShouldAcceptPaletteChange(
                   current, profileBoundary, AdaptiveProfile::Subtle),
               "Hysteresis: Subtle rejects a moderate perceptual change");
        Expect(ShouldAcceptPaletteChange(
                   current, profileBoundary, AdaptiveProfile::Vibrant),
               "Hysteresis: Vibrant accepts the same moderate perceptual change");

        SpatialPalette accumulatedDrift = current;
        accumulatedDrift.center = RgbColor{50, 70, 110};
        Expect(ShouldAcceptPaletteChange(
                   current, accumulatedDrift, AdaptiveProfile::Balanced),
               "Hysteresis: drift accumulated from the last accepted palette eventually crosses the deadband");

        // Perceptible significant change (>= 20 RGB units on center)
        SpatialPalette significantChange{
            .left = RgbColor{30, 40, 80},
            .center = RgbColor{80, 120, 160},
            .right = RgbColor{30, 40, 80},
        };
        Expect(ShouldAcceptPaletteChange(current, significantChange),
               "Threshold: significant perceptible change is accepted");
    }

    // 9. Temporal smoothing and animation retarget source
    {
        SpatialPalette paletteA{
            .left = RgbColor{20, 30, 50},
            .center = RgbColor{30, 50, 90},
            .right = RgbColor{40, 60, 100},
        };
        SpatialPalette paletteB{
            .left = RgbColor{120, 140, 180},
            .center = RgbColor{150, 180, 220},
            .right = RgbColor{160, 190, 230},
        };

        // Boundary conditions
        SpatialPalette atStart = InterpolateSpatialPalette(paletteA, paletteB, 0.0);
        SpatialPalette atEnd = InterpolateSpatialPalette(paletteA, paletteB, 1.0);
        Expect(atStart == paletteA, "Interpolation: progress 0.0 returns source palette exactly");
        Expect(atEnd == paletteB, "Interpolation: progress 1.0 returns target palette exactly");

        // Midpoint interpolation
        SpatialPalette mid = InterpolateSpatialPalette(paletteA, paletteB, 0.5);
        Expect(mid.center.r > paletteA.center.r && mid.center.r < paletteB.center.r,
               "Interpolation: mid center red is strictly between start and end");
        Expect(mid.center.g > paletteA.center.g && mid.center.g < paletteB.center.g,
               "Interpolation: mid center green is strictly between start and end");
        Expect(mid.center.b > paletteA.center.b && mid.center.b < paletteB.center.b,
               "Interpolation: mid center blue is strictly between start and end");

        // Animation retarget source invariant:
        // When retargeting from mid-animation toward a new target C, the new transition starts
        // at mid-state at t=0.0 with zero jump
        SpatialPalette paletteC{
            .left = RgbColor{80, 20, 40},
            .center = RgbColor{100, 30, 60},
            .right = RgbColor{90, 25, 50},
        };
        SpatialPalette retargetStart = InterpolateSpatialPalette(mid, paletteC, 0.0);
        Expect(retargetStart == mid,
               "Retarget source: starting new transition at t=0.0 from current mid-state is continuous");
    }

    // 10. The spatial result retains the existing 65 percent tint strength contract
    {
        SpatialPalette extracted{
            .left = RgbColor{100, 120, 140},
            .center = RgbColor{120, 140, 160},
            .right = RgbColor{140, 160, 180},
        };
        RgbColor tint{16, 18, 24};
        SpatialPalette blended = BlendSpatialPalette(extracted, tint, 0.65);
        Expect(blended.left == RgbColor{71, 84, 99},
               "Strength: 65 percent preserves the established tint-to-adaptive blend");
        Expect(BlendSpatialPalette(extracted, tint, 0.0).center == tint,
               "Strength: zero returns the configured tint");
        Expect(BlendSpatialPalette(extracted, tint, 1.0) == extracted,
               "Strength: one returns the extracted spatial palette");

        SpatialPalette unsafeTintBlend =
            BlendSpatialPalette(extracted, RgbColor{255, 255, 255}, 0.1);
        for (RgbColor stop : {unsafeTintBlend.left, unsafeTintBlend.center,
                              unsafeTintBlend.right}) {
            Expect(std::max({stop.r, stop.g, stop.b}) <= 195,
                   "Strength safety: channel ceiling is enforced after tint blending");
            Expect(Luminance(stop) <= 180.5,
                   "Strength safety: luminance ceiling is enforced after tint blending");
        }
    }

    // 11. No left/right collapse into one shared base
    {
        // Spatially asymmetric input: left is violet, right is teal
        SpatialSampleSet asymmetricSamples{
            .left = {
                RgbColor{130, 20, 190},
                RgbColor{140, 25, 200},
                RgbColor{120, 15, 180},
            },
            .center = {
                RgbColor{40, 40, 50},
                RgbColor{45, 45, 55},
                RgbColor{35, 35, 45},
            },
            .right = {
                RgbColor{20, 170, 150},
                RgbColor{25, 180, 160},
                RgbColor{15, 160, 140},
            },
        };

        SpatialPalette palette = BuildSpatialPalette(asymmetricSamples, AdaptiveProfile::Balanced);

        // Architecture invariant: left and right MUST NOT collapse into one shared edge/base color
        Expect(palette.left != palette.right,
               "No collapse: left and right stops must remain distinct in asymmetric scenes");
        Expect(palette.left.r > palette.left.g && palette.left.b > palette.left.g,
               "No collapse: left stop retains violet hue (r & b > g)");
        Expect(palette.right.g > palette.right.r,
               "No collapse: right stop retains teal hue (g > r)");
        Expect(ColorDistance(palette.left, palette.right) >= 25.0,
               "No collapse: left and right distance is substantial (>= 25.0), not mirrored edges");
    }

    std::cout << "adaptive-taskbar-morph palette tests passed\n";
    return 0;
}

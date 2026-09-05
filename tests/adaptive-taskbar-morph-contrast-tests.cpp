#define ADAPTIVE_TASKBAR_MORPH_LOGIC_TEST
#include <windows.h>
#include "../mods/adaptive-taskbar-morph.wh.cpp"

#include <cmath>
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

bool CloseTo(double a, double b, double epsilon = 0.01) {
    return std::fabs(a - b) <= epsilon;
}

}  // namespace

int main() {
    using adaptive_taskbar_morph::ForegroundChoice;
    using adaptive_taskbar_morph::ForegroundDecision;
    using adaptive_taskbar_morph::ForegroundDiagnosticOverride;
    using adaptive_taskbar_morph::ForegroundOwnership;
    using adaptive_taskbar_morph::ForegroundTone;
    using adaptive_taskbar_morph::RgbColor;
    using adaptive_taskbar_morph::SpatialPalette;
    using adaptive_taskbar_morph::VisualMode;
    using adaptive_taskbar_morph::CalculateContrastRatio;
    using adaptive_taskbar_morph::CalculateRelativeLuminance;
    using adaptive_taskbar_morph::CalculateWorstStopContrast;
    using adaptive_taskbar_morph::CorrectBackgroundForContrast;
    using adaptive_taskbar_morph::EvaluateForegroundChoice;

    // -------------------------------------------------------------------------
    // Contract 1: WCAG Constants & Diagnostics Override Enum
    // -------------------------------------------------------------------------
    Expect(static_cast<int>(ForegroundDiagnosticOverride::Automatic) !=
               static_cast<int>(ForegroundDiagnosticOverride::Light),
           "Automatic and Light foreground overrides are distinct");
    Expect(static_cast<int>(ForegroundDiagnosticOverride::Light) !=
               static_cast<int>(ForegroundDiagnosticOverride::Dark),
           "Light and Dark foreground overrides are distinct");

    Expect(adaptive_taskbar_morph::GetDefaultForegroundDiagnosticOverride() ==
               ForegroundDiagnosticOverride::Automatic,
           "Automatic is the default foreground diagnostic override");

    Expect(adaptive_taskbar_morph::kMinTextContrastRatio == 4.5,
           "WCAG AA text contrast ratio threshold must be 4.5:1");
    Expect(adaptive_taskbar_morph::kMinGraphicContrastRatio == 3.0,
           "WCAG graphical contrast ratio threshold must be 3.0:1");
    Expect(adaptive_taskbar_morph::kForegroundHysteresisMargin == 0.5,
           "Foreground hysteresis margin must be 0.5");

    // -------------------------------------------------------------------------
    // Contract 2: Pure UsesAdaptiveForeground contracts (from Slice 1)
    // -------------------------------------------------------------------------
    Expect(adaptive_taskbar_morph::UsesAdaptiveForeground(
               VisualMode::Transparent, true),
           "Transparent mode with automatic foreground uses adaptive input");
    Expect(!adaptive_taskbar_morph::UsesAdaptiveForeground(
                VisualMode::Transparent, false),
           "Transparent mode with static/manual foreground does not use adaptive input");
    Expect(adaptive_taskbar_morph::UsesAdaptiveForeground(
               VisualMode::AdaptiveColorOnly, true),
           "AdaptiveColorOnly with automatic foreground uses adaptive input");
    Expect(adaptive_taskbar_morph::UsesAdaptiveForeground(
               VisualMode::FullBar, true, true),
           "FullBar with adaptive color and automatic foreground uses adaptive input");
    Expect(!adaptive_taskbar_morph::UsesAdaptiveForeground(
                VisualMode::Capsules, true, false),
           "Capsules with static tint does not use adaptive foreground input");
    Expect(!adaptive_taskbar_morph::UsesAdaptiveForeground(
                VisualMode::WindowsDefault, true),
           "WindowsDefault does not use adaptive foreground input");

    // -------------------------------------------------------------------------
    // Contract 3: Relative Luminance and Contrast Ratio Math
    // -------------------------------------------------------------------------
    RgbColor black{0, 0, 0};
    RgbColor white{255, 255, 255};

    double blackLum = CalculateRelativeLuminance(black);
    double whiteLum = CalculateRelativeLuminance(white);
    Expect(CloseTo(blackLum, 0.0), "Black luminance must be 0.0");
    Expect(CloseTo(whiteLum, 1.0), "White luminance must be 1.0");

    double maxContrast = CalculateContrastRatio(white, black);
    Expect(CloseTo(maxContrast, 21.0), "White on black contrast must be 21.0:1");

    double identityContrast = CalculateContrastRatio(white, white);
    Expect(CloseTo(identityContrast, 1.0), "Color on itself contrast must be 1.0:1");

    // -------------------------------------------------------------------------
    // Contract 4: Three Dark Stops Choosing Light Foreground
    // -------------------------------------------------------------------------
    SpatialPalette darkPalette{
        RgbColor{24, 28, 36},
        RgbColor{18, 22, 30},
        RgbColor{20, 24, 32}
    };
    {
        auto decision = EvaluateForegroundChoice(
            darkPalette, VisualMode::FullBar, ForegroundDiagnosticOverride::Automatic);

        Expect(decision.ownership == ForegroundOwnership::OwnLight,
               "Dark palette must select OwnLight");
        Expect(decision.tone.has_value() && *decision.tone == ForegroundTone::Light,
               "Dark palette tone must be Light");
        Expect(decision.worstStopContrast >= adaptive_taskbar_morph::kMinTextContrastRatio,
               "Worst stop contrast on dark palette with light text must exceed 4.5:1");
        Expect(decision.worstStopContrast >= adaptive_taskbar_morph::kMinGraphicContrastRatio,
               "Worst stop contrast on dark palette with light text must exceed 3.0:1 graphic threshold");
    }

    // -------------------------------------------------------------------------
    // Contract 5: Three Light Stops Choosing Dark Foreground
    // -------------------------------------------------------------------------
    SpatialPalette lightPalette{
        RgbColor{230, 235, 240},
        RgbColor{245, 248, 250},
        RgbColor{225, 230, 235}
    };
    {
        auto decision = EvaluateForegroundChoice(
            lightPalette, VisualMode::FullBar, ForegroundDiagnosticOverride::Automatic);

        Expect(decision.ownership == ForegroundOwnership::OwnDark,
               "Light palette must select OwnDark");
        Expect(decision.tone.has_value() && *decision.tone == ForegroundTone::Dark,
               "Light palette tone must be Dark");
        Expect(decision.worstStopContrast >= adaptive_taskbar_morph::kMinTextContrastRatio,
               "Worst stop contrast on light palette with dark text must exceed 4.5:1");
        Expect(decision.worstStopContrast >= adaptive_taskbar_morph::kMinGraphicContrastRatio,
               "Worst stop contrast on light palette with dark text must exceed 3.0:1 graphic threshold");
    }

    // -------------------------------------------------------------------------
    // Contract 6: Mixed Stops Evaluated by Worst Stop
    // -------------------------------------------------------------------------
    // Left & Center are very dark, but Right is medium-bright (e.g. RGB(170, 170, 170))
    SpatialPalette mixedPalette{
        RgbColor{20, 20, 20},
        RgbColor{25, 25, 25},
        RgbColor{170, 170, 170}
    };
    {
        double worstLight = CalculateWorstStopContrast(
            mixedPalette, adaptive_taskbar_morph::kLightForegroundRgb);
        double worstDark = CalculateWorstStopContrast(
            mixedPalette, adaptive_taskbar_morph::kDarkForegroundRgb);

        // On mixed palette, the bright right stop gives poor contrast against white (~2.4:1),
        // while the dark left stop gives poor contrast against dark (~1.2:1).
        Expect(worstLight < adaptive_taskbar_morph::kMinTextContrastRatio,
               "Worst light stop on mixed palette fails 4.5:1 before correction");
        Expect(worstDark < adaptive_taskbar_morph::kMinTextContrastRatio,
               "Worst dark stop on mixed palette fails 4.5:1 before correction");

        auto decision = EvaluateForegroundChoice(
            mixedPalette, VisualMode::FullBar, ForegroundDiagnosticOverride::Automatic);

        // Background correction must ensure the corrected palette meets 4.5:1 on all stops
        Expect(decision.worstStopContrast >= adaptive_taskbar_morph::kMinTextContrastRatio,
               "After background correction, worst stop contrast must be >= 4.5:1");
        Expect(decision.worstStopContrast >= adaptive_taskbar_morph::kMinGraphicContrastRatio,
               "After background correction, worst stop contrast must be >= 3.0:1 graphic threshold");
    }

    // -------------------------------------------------------------------------
    // Contract 7: Neither Passing Triggers Background Safety Correction
    // -------------------------------------------------------------------------
    // Mid-gray palette where contrast with both white and near-black is < 4.5:1
    SpatialPalette midGrayPalette{
        RgbColor{120, 120, 120},
        RgbColor{121, 121, 121},
        RgbColor{120, 120, 120}
    };
    {
        double worstLight = CalculateWorstStopContrast(
            midGrayPalette, adaptive_taskbar_morph::kLightForegroundRgb);
        double worstDark = CalculateWorstStopContrast(
            midGrayPalette, adaptive_taskbar_morph::kDarkForegroundRgb);
        Expect(worstLight < adaptive_taskbar_morph::kMinTextContrastRatio,
               "Mid-gray palette fails 4.5:1 for light foreground before correction");
        Expect(worstDark < adaptive_taskbar_morph::kMinTextContrastRatio,
               "Mid-gray palette fails 4.5:1 for dark foreground before correction");

        auto decision = EvaluateForegroundChoice(
            midGrayPalette, VisualMode::FullBar, ForegroundDiagnosticOverride::Automatic);

        Expect(decision.ownership == ForegroundOwnership::OwnLight ||
               decision.ownership == ForegroundOwnership::OwnDark,
               "Must resolve to an owned foreground");
        Expect(decision.worstStopContrast >= adaptive_taskbar_morph::kMinTextContrastRatio,
               "Background correction must lift worst stop contrast to >= 4.5:1");
        Expect(decision.worstStopContrast >= adaptive_taskbar_morph::kMinGraphicContrastRatio,
               "Background correction must lift worst stop contrast to >= 3.0:1 graphic threshold");
        // Check that corrected palette differs from original to achieve contrast
        Expect(decision.correctedPalette.center.r != midGrayPalette.center.r ||
               decision.correctedPalette.center.g != midGrayPalette.center.g ||
               decision.correctedPalette.center.b != midGrayPalette.center.b,
               "Corrected palette must adjust stops when neither foreground initially passes");
    }

    // -------------------------------------------------------------------------
    // Contract 8: Hysteresis Near Transition Boundary
    // -------------------------------------------------------------------------
    // Palette near the switch point where dark and light contrasts are close
    SpatialPalette borderlinePalette{
        RgbColor{121, 121, 121},
        RgbColor{121, 121, 121},
        RgbColor{121, 121, 121}
    };
    {
        // When already Light, within hysteresis margin it should retain Light
        auto decisionLightPrior = EvaluateForegroundChoice(
            borderlinePalette, VisualMode::FullBar, ForegroundDiagnosticOverride::Automatic,
            ForegroundTone::Light);
        Expect(decisionLightPrior.tone.has_value() && *decisionLightPrior.tone == ForegroundTone::Light,
               "Hysteresis must preserve Light tone when diff is within margin");

        // When already Dark, within hysteresis margin it should retain Dark
        auto decisionDarkPrior = EvaluateForegroundChoice(
            borderlinePalette, VisualMode::FullBar, ForegroundDiagnosticOverride::Automatic,
            ForegroundTone::Dark);
        Expect(decisionDarkPrior.tone.has_value() && *decisionDarkPrior.tone == ForegroundTone::Dark,
               "Hysteresis must preserve Dark tone when diff is within margin");
    }

    // -------------------------------------------------------------------------
    // Contract 9: Windows Default Non-Ownership
    // -------------------------------------------------------------------------
    {
        auto decision = EvaluateForegroundChoice(
            darkPalette, VisualMode::WindowsDefault, ForegroundDiagnosticOverride::Automatic);

        Expect(decision.ownership == ForegroundOwnership::DoNotOwn,
               "WindowsDefault must return DoNotOwn");
        Expect(!decision.tone.has_value(),
               "WindowsDefault must not choose a foreground tone");
    }

    // -------------------------------------------------------------------------
    // Contract 10: Diagnostic Overrides
    // -------------------------------------------------------------------------
    {
        // Force Dark on dark palette (which would normally choose Light)
        auto forcedDark = EvaluateForegroundChoice(
            darkPalette, VisualMode::FullBar, ForegroundDiagnosticOverride::Dark);
        Expect(forcedDark.ownership == ForegroundOwnership::OwnDark,
               "Override Dark must force OwnDark");
        Expect(forcedDark.tone.has_value() && *forcedDark.tone == ForegroundTone::Dark,
               "Override Dark tone must be Dark");

        // Force Light on light palette (which would normally choose Dark)
        auto forcedLight = EvaluateForegroundChoice(
            lightPalette, VisualMode::FullBar, ForegroundDiagnosticOverride::Light);
        Expect(forcedLight.ownership == ForegroundOwnership::OwnLight,
               "Override Light must force OwnLight");
        Expect(forcedLight.tone.has_value() && *forcedLight.tone == ForegroundTone::Light,
               "Override Light tone must be Light");
    }

    // -------------------------------------------------------------------------
    // Contract 11: ContrastController State Transitions and Hysteresis Tracking
    // -------------------------------------------------------------------------
    {
        adaptive_taskbar_morph::ContrastController controller;
        Expect(controller.CurrentOwnership() == ForegroundOwnership::DoNotOwn,
               "Initial controller ownership must be DoNotOwn");
        Expect(!controller.CurrentTone().has_value(),
               "Initial controller tone must be nullopt");

        // 1. First update with dark palette -> OwnLight
        auto d1 = controller.Update(darkPalette, VisualMode::FullBar,
                                    ForegroundDiagnosticOverride::Automatic);
        Expect(d1.ownership == ForegroundOwnership::OwnLight,
               "Dark palette update must yield OwnLight");
        Expect(controller.CurrentTone().has_value() &&
                   *controller.CurrentTone() == ForegroundTone::Light,
               "CurrentTone must be Light after dark palette");

        // 2. Update with borderline palette -> should retain Light due to hysteresis
        auto d2 = controller.Update(borderlinePalette, VisualMode::FullBar,
                                    ForegroundDiagnosticOverride::Automatic);
        Expect(d2.ownership == ForegroundOwnership::OwnLight,
               "Borderline palette must retain OwnLight via hysteresis");
        Expect(controller.CurrentTone().has_value() &&
                   *controller.CurrentTone() == ForegroundTone::Light,
               "CurrentTone must remain Light on borderline");

        // 3. Update with light palette -> switches to OwnDark
        auto d3 = controller.Update(lightPalette, VisualMode::FullBar,
                                    ForegroundDiagnosticOverride::Automatic);
        Expect(d3.ownership == ForegroundOwnership::OwnDark,
               "Light palette must switch to OwnDark");
        Expect(controller.CurrentTone().has_value() &&
                   *controller.CurrentTone() == ForegroundTone::Dark,
               "CurrentTone must be Dark after light palette");

        // 4. Update with borderline palette again -> should retain Dark due to hysteresis
        auto d4 = controller.Update(borderlinePalette, VisualMode::FullBar,
                                    ForegroundDiagnosticOverride::Automatic);
        Expect(d4.ownership == ForegroundOwnership::OwnDark,
               "Borderline palette must retain OwnDark via hysteresis");
        Expect(controller.CurrentTone().has_value() &&
                   *controller.CurrentTone() == ForegroundTone::Dark,
               "CurrentTone must remain Dark on borderline");

        // 5. Update with WindowsDefault -> returns DoNotOwn and resets tone
        auto d5 = controller.Update(lightPalette, VisualMode::WindowsDefault,
                                    ForegroundDiagnosticOverride::Automatic);
        Expect(d5.ownership == ForegroundOwnership::DoNotOwn,
               "WindowsDefault must return DoNotOwn from controller");
        Expect(!controller.CurrentTone().has_value(),
               "WindowsDefault must reset tone to nullopt");

        // 6. Reset explicitly restores initial state
        controller.Update(darkPalette, VisualMode::FullBar,
                          ForegroundDiagnosticOverride::Automatic);
        Expect(controller.CurrentTone().has_value(), "Tone should be set before reset");
        controller.Reset();
        Expect(controller.CurrentOwnership() == ForegroundOwnership::DoNotOwn,
               "Reset must restore DoNotOwn");
        Expect(!controller.CurrentTone().has_value(),
               "Reset must clear tone");
    }

    std::cout << "adaptive-taskbar-morph contrast tests passed\n";
    return 0;
}

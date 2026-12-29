// ==WindhawkMod==
// @id              adaptive-taskbar-morph
// @name            Adaptive Taskbar Morph
// @name:ru-RU      Adaptive Taskbar Morph
// @description     Adapts the Windows 11 taskbar background to desktop, windowed, and maximized scenes
// @description:ru-RU Адаптирует фон панели задач Windows 11 для рабочего стола, обычных и развёрнутых окон
// @version         1.0.0
// @author          Pavel Kudryavtsev
// @github          https://github.com/PalPalych5
// @homepage        https://github.com/PalPalych5/adaptive-taskbar-morph
// @include         explorer.exe
// @architecture    x86-64
// @compilerOptions -ldwmapi -lgdi32 -lole32 -loleaut32 -lruntimeobject
// @license         GPL-3.0
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Adaptive Taskbar Morph

![Desktop, windowed, and maximized scenes](https://raw.githubusercontent.com/PalPalych5/adaptive-taskbar-morph/main/assets/hero-static.png)

Give every monitor a taskbar background that matches what is happening on it.
Choose from five presets or independently assign **Capsules**, **Full bar**,
**Adaptive Color Only**, **Windows default**, or **Transparent** to the
Desktop, Windowed, and Maximized scenes.

The default **Adaptive Morph** preset keeps floating glass capsules on the
desktop and around normal windows, then morphs into an adaptive full-width bar
for maximized windows.

## Presets

- **Adaptive Morph** (Default): Capsules / Capsules / Full bar. Balanced everyday adaptation.
- **Adaptive Color Only**: Retains standard Windows 11 taskbar geometry with dynamic adaptive tinting.
- **Minimal**: Transparent / Transparent / Full bar. Clear until a maximized window needs an adaptive bar.
- **Always Capsules**: Capsules / Capsules / Capsules. Compact frosted surfaces in all scenes.
- **Always Full bar**: Full bar / Full bar / Full bar. Continuous adaptive color bar across all window states.

## Key Features

- **3-Zone Spatial Palette**: Adaptive Full bar dynamically samples screen colors across Left, Center, and Right zones for seamless horizontal blending.
- **Readability Protection**: Chooses a unified light or dark foreground using a logic-tested 4.5:1 text-contrast target.
- **Top Separator Line**: Choose from Neutral hairline, Adaptive hairline, Adaptive glow, or None.
- **Windows Animation Coordination**: Synchronizes transition speeds with system animation settings.
- **Fail-Safe Architecture**: Yields on known conflicts and attempts to restore captured XAML properties on unload.

## Quick start

1. Install and enable the mod.
2. Open **Settings** and choose a preset.
3. Optionally override any scene under **Scenes**.

The mod is event-driven and works per monitor. It doesn't hide the taskbar or
change icon sizes.

## Compatibility

Avoid combining it with mods or tools that also replace the Windows 11 taskbar
background, `RootGrid`, `SystemTrayFrameGrid`, `BackgroundFill`, taskbar
geometry, or auto-hide behavior (e.g. Windows 11 Taskbar Styler, Taskbar
Background Helper, TranslucentTB, ExplorerBlurMica).

[Documentation and screenshots](https://github.com/PalPalych5/adaptive-taskbar-morph)

---

# Adaptive Taskbar Morph (Русский)

Мод отдельно распознаёт рабочий стол, обычные окна и развёрнутые окна на каждом
мониторе. Для каждой сцены доступно пять режимов: **Капсулы**, **Полная полоса**,
**Только адаптивный цвет**, **Штатный фон Windows** или **Прозрачный фон**.

## Пресеты

- **Адаптивный морф** (По умолчанию): Капсулы / Капсулы / Полная полоса.
- **Только адаптивный цвет**: Штатная панель Windows 11 с динамической адаптивной окраской.
- **Минималистичный**: Прозрачный фон / Прозрачный фон / Полная полоса.
- **Всегда капсулы**: Капсулы во всех трёх сценах.
- **Всегда полная полоса**: Непрерывная адаптивная полоса во всех трёх сценах.

## Основные возможности

- **3-зонная пространственная палитра**: Мягкий градиент слева, по центру и справа по цвету окна.
- **Защита читаемости**: Выбор светлого или тёмного foreground с проверенным в чистой логике целевым контрастом 4.5:1.
- **Верхняя разделительная линия**: Нейтральная, Адаптивная, Свечение или Без линии.
- **Синхронизация с анимациями Windows**: Переходы согласованы с настройками системы.
- **Отказоустойчивость**: Безопасный откат при конфликтах и полное восстановление свойств при выгрузке.

[Подробное описание на русском](https://github.com/PalPalych5/adaptive-taskbar-morph/blob/main/README.ru.md)
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- preset: adaptiveMorph
  $name: Preset
  $name:ru-RU: Пресет
  $options:
  - adaptiveMorph: Adaptive Morph
  - adaptiveColorOnly: Adaptive Color Only
  - minimal: Minimal
  - alwaysCapsules: Always Capsules
  - alwaysFullBar: Always Full bar
  $options:ru-RU:
  - adaptiveMorph: Адаптивный морфинг
  - adaptiveColorOnly: Только адаптивный цвет
  - minimal: Минимальный
  - alwaysCapsules: Всегда капсулы
  - alwaysFullBar: Всегда полная полоса
- scenes:
  - desktop: usePreset
    $name: Desktop
    $name:ru-RU: Рабочий стол
    $options:
    - usePreset: Use preset
    - capsules: Capsules
    - fullBar: Full bar
    - adaptiveColorOnly: Adaptive Color Only
    - windowsDefault: Windows default
    - transparent: Transparent
    $options:ru-RU:
    - usePreset: Использовать пресет
    - capsules: Капсулы
    - fullBar: Полная полоса
    - adaptiveColorOnly: Только адаптивный цвет
    - windowsDefault: Штатный фон Windows
    - transparent: Прозрачный фон
  - windowed: usePreset
    $name: Windowed
    $name:ru-RU: Обычные окна
    $options:
    - usePreset: Use preset
    - capsules: Capsules
    - fullBar: Full bar
    - adaptiveColorOnly: Adaptive Color Only
    - windowsDefault: Windows default
    - transparent: Transparent
    $options:ru-RU:
    - usePreset: Использовать пресет
    - capsules: Капсулы
    - fullBar: Полная полоса
    - adaptiveColorOnly: Только адаптивный цвет
    - windowsDefault: Штатный фон Windows
    - transparent: Прозрачный фон
  - maximized: usePreset
    $name: Maximized
    $name:ru-RU: Развёрнутое окно
    $options:
    - usePreset: Use preset
    - capsules: Capsules
    - fullBar: Full bar
    - adaptiveColorOnly: Adaptive Color Only
    - windowsDefault: Windows default
    - transparent: Transparent
    $options:ru-RU:
    - usePreset: Использовать пресет
    - capsules: Капсулы
    - fullBar: Полная полоса
    - adaptiveColorOnly: Только адаптивный цвет
    - windowsDefault: Штатный фон Windows
    - transparent: Прозрачный фон
- adaptiveProfile: balanced
  $name: Adaptive profile
  $name:ru-RU: Адаптивный профиль
  $options:
  - balanced: Balanced
  - subtle: Subtle
  - vibrant: Vibrant
  $options:ru-RU:
  - balanced: Сбалансированный
  - subtle: Сдержанный
  - vibrant: Насыщенный
- topLine: neutral
  $name: Top line
  $name:ru-RU: Верхняя линия
  $options:
  - neutral: Neutral hairline
  - adaptive: Adaptive hairline
  - adaptiveGlow: Adaptive glow
  - none: None
  $options:ru-RU:
  - neutral: Нейтральная линия
  - adaptive: Адаптивная линия
  - adaptiveGlow: Адаптивное свечение
  - none: Без линии
- animationPolicy: followWindows
  $name: Animation policy
  $name:ru-RU: Режим анимации
  $options:
  - followWindows: Follow Windows
  - always: Always
  - off: Off
  $options:ru-RU:
  - followWindows: Как в Windows
  - always: Всегда
  - off: Выключена
- capsuleAppearance:
  - tintColor: "#303238"
    $name: Tint color
    $name:ru-RU: Цвет оттенка
  - tintOpacity: 18
    $name: Tint opacity (%)
    $name:ru-RU: Непрозрачность оттенка (%)
  - blurAmount: 20
    $name: Blur amount
    $name:ru-RU: Сила размытия
  - cornerRadius: 10
    $name: Corner radius
    $name:ru-RU: Радиус скругления
  - topInset: 0
    $name: Top inset
    $name:ru-RU: Верхний отступ
  - bottomInset: 4
    $name: Bottom inset
    $name:ru-RU: Нижний отступ
- fullBarAppearance:
  - colorMode: adaptive
    $name: Color mode
    $name:ru-RU: Режим цвета
    $options:
    - adaptive: Adaptive to displayed content
    - static: Static
    $options:ru-RU:
    - adaptive: По изображению на экране
    - static: Статический
  - staticColor: "#101218"
    $name: Static full-bar color
    $name:ru-RU: Статический цвет полной полосы
  - fallbackColor: "#101218"
    $name: Neutral fallback color
    $name:ru-RU: Резервный нейтральный цвет
  - cornerRadius: 0
    $name: Corner radius
    $name:ru-RU: Радиус скругления
  - topInset: 0
    $name: Top inset
    $name:ru-RU: Верхний отступ
  - bottomInset: 0
    $name: Bottom inset
    $name:ru-RU: Нижний отступ
- topLineOverrides:
  - desktop: none
    $name: Desktop top line
    $name:ru-RU: Линия на рабочем столе
    $options:
    - useGlobal: Use global
    - neutral: Neutral hairline
    - adaptive: Adaptive hairline
    - adaptiveGlow: Adaptive glow
    - none: None
    $options:ru-RU:
    - useGlobal: Общий параметр
    - neutral: Нейтральная линия
    - adaptive: Адаптивная линия
    - adaptiveGlow: Адаптивное свечение
    - none: Без линии
  - windowed: none
    $name: Windowed top line
    $name:ru-RU: Линия для обычных окон
    $options:
    - useGlobal: Use global
    - neutral: Neutral hairline
    - adaptive: Adaptive hairline
    - adaptiveGlow: Adaptive glow
    - none: None
    $options:ru-RU:
    - useGlobal: Общий параметр
    - neutral: Нейтральная линия
    - adaptive: Адаптивная линия
    - adaptiveGlow: Адаптивное свечение
    - none: Без линии
  - maximized: useGlobal
    $name: Maximized top line
    $name:ru-RU: Линия для развёрнутого окна
    $options:
    - useGlobal: Use global
    - neutral: Neutral hairline
    - adaptive: Adaptive hairline
    - adaptiveGlow: Adaptive glow
    - none: None
    $options:ru-RU:
    - useGlobal: Общий параметр
    - neutral: Нейтральная линия
    - adaptive: Адаптивная линия
    - adaptiveGlow: Адаптивное свечение
    - none: Без линии
- behavior:
  - animationDurationMs: 260
    $name: Animation duration (ms)
    $name:ru-RU: Длительность анимации (мс)
  - captureGracePeriodMs: 3000
    $name: Capture grace period (ms)
    $name:ru-RU: Удержание цвета при сбое (мс)
  - fullscreen: ignore
    $name: Fullscreen behavior
    $name:ru-RU: Полноэкранные окна
    $options:
    - ignore: Ignore
    - useMaximizedProfile: Use Maximized profile
    $options:ru-RU:
    - ignore: Игнорировать
    - useMaximizedProfile: Использовать профиль Maximized
  - excludedPrograms: [""]
    $name: Excluded programs
    $name:ru-RU: Исключённые программы
    $description: Process names, full paths, or application IDs
    $description:ru-RU: Имена процессов, полные пути или идентификаторы приложений
- advanced:
  - foregroundOverride: automatic
    $name: Diagnostic foreground override
    $name:ru-RU: Диагностика цвета текста и значков
    $options:
    - automatic: Automatic
    - light: Light
    - dark: Dark
    $options:ru-RU:
    - automatic: Автоматически
    - light: Светлый
    - dark: Тёмный
  - debugLogging: false
    $name: Debug logging
    $name:ru-RU: Журнал отладки
*/
// ==/WindhawkModSettings==

#include <algorithm>
#include <array>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <functional>
#include <mutex>
#include <optional>
#include <span>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

#ifndef _WINDOWS_
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#endif

namespace adaptive_taskbar_morph {

enum class PropertyRestoreAction {
    None,
    SetValue,
    ClearValue,
};

enum class ConflictComponent {
    None,
    TaskbarStyler,
    DynamicTaskbarTransparency,
    TranslucentTB,
    TaskbarBackgroundHelper,
    ExplorerBlurMica,
    PropertyDivergence,
};

constexpr const wchar_t* ConflictComponentToString(ConflictComponent comp) {
    switch (comp) {
    case ConflictComponent::None:
        return L"None";
    case ConflictComponent::TaskbarStyler:
        return L"TaskbarStyler";
    case ConflictComponent::DynamicTaskbarTransparency:
        return L"DynamicTaskbarTransparency";
    case ConflictComponent::TranslucentTB:
        return L"TranslucentTB";
    case ConflictComponent::TaskbarBackgroundHelper:
        return L"TaskbarBackgroundHelper";
    case ConflictComponent::ExplorerBlurMica:
        return L"ExplorerBlurMica";
    case ConflictComponent::PropertyDivergence:
        return L"PropertyDivergence";
    }
    return L"Unknown";
}

struct CapturedPropertyState {
    bool captured = false;
    bool hasLocalValue = false;
    bool isSupported = true;
    bool isOwned = false;
    PropertyRestoreAction restoreAction = PropertyRestoreAction::None;

    constexpr bool Capture(bool localValueExists, bool supported = true) {
        if (captured) {
            return isSupported;
        }

        isSupported = supported;
        if (!isSupported) {
            return false;
        }

        captured = true;
        hasLocalValue = localValueExists;
        restoreAction = hasLocalValue ? PropertyRestoreAction::SetValue
                                      : PropertyRestoreAction::ClearValue;
        return true;
    }

    constexpr bool CanWrite() const {
        return captured && isSupported;
    }

    constexpr bool FinishWrite(bool succeeded) {
        if (!CanWrite() || !succeeded) {
            return false;
        }

        isOwned = true;
        return true;
    }

    constexpr bool NeedsRestore() const {
        return captured && isSupported && isOwned;
    }

    constexpr bool FinishRestore(bool succeeded) {
        if (!NeedsRestore()) {
            return true;
        }
        if (succeeded) {
            isOwned = false;
        }
        return succeeded;
    }
};

enum class Scene {
    Desktop,
    Windowed,
    Maximized,
};

enum class VisualMode {
    Capsules,
    FullBar,
    AdaptiveColorOnly,
    WindowsDefault,
    Transparent,
};

struct VisualPresentation {
    bool showCapsules;
    bool showFullSurface;
    bool ownsCustomGeometry;
};

constexpr VisualPresentation ResolveVisualPresentation(VisualMode mode) {
    switch (mode) {
        case VisualMode::Capsules:
            return {.showCapsules = true,
                    .showFullSurface = false,
                    .ownsCustomGeometry = true};
        case VisualMode::FullBar:
            return {.showCapsules = false,
                    .showFullSurface = true,
                    .ownsCustomGeometry = true};
        case VisualMode::AdaptiveColorOnly:
            return {.showCapsules = false,
                    .showFullSurface = true,
                    .ownsCustomGeometry = false};
        case VisualMode::WindowsDefault:
        case VisualMode::Transparent:
            return {.showCapsules = false,
                    .showFullSurface = false,
                    .ownsCustomGeometry = false};
    }
    return {};
}

enum class SceneMode {
    UsePreset,
    Capsules,
    FullBar,
    AdaptiveColorOnly,
    WindowsDefault,
    Transparent,
};

enum class Preset {
    AdaptiveMorph,
    AdaptiveColorOnly,
    Minimal,
    AlwaysCapsules,
    AlwaysFullBar,
};

enum class AdaptiveProfile {
    Subtle,
    Balanced,
    Vibrant,
};

enum class TopLineStyle {
    Neutral,
    Adaptive,
    AdaptiveGlow,
    None,
};

enum class AnimationPolicy {
    FollowWindows,
    Always,
    Off,
};

enum class FullscreenBehavior {
    Ignore,
    UseMaximized,
};

enum class ForegroundDiagnosticOverride {
    Automatic,
    Light,
    Dark,
};

struct WindowSceneInput {
    bool isWindowed{false};
    bool isMaximized{false};
    bool isFullscreen{false};
    bool isExcluded{false};
};

constexpr AdaptiveProfile GetDefaultAdaptiveProfile() {
    return AdaptiveProfile::Balanced;
}

constexpr ForegroundDiagnosticOverride GetDefaultForegroundDiagnosticOverride() {
    return ForegroundDiagnosticOverride::Automatic;
}

constexpr wchar_t FoldTaskbarClassCharacter(wchar_t character) {
    return character >= L'A' && character <= L'Z'
               ? character + (L'a' - L'A')
               : character;
}

constexpr bool TaskbarClassNameEquals(const wchar_t* actual,
                                      const wchar_t* expected) {
    if (!actual || !expected) {
        return false;
    }
    while (*actual && *expected) {
        if (FoldTaskbarClassCharacter(*actual) !=
            FoldTaskbarClassCharacter(*expected)) {
            return false;
        }
        actual++;
        expected++;
    }
    return *actual == L'\0' && *expected == L'\0';
}

constexpr bool IsAllowedTaskbarClassName(const wchar_t* className) {
    return TaskbarClassNameEquals(className, L"Shell_TrayWnd") ||
           TaskbarClassNameEquals(className, L"Shell_SecondaryTrayWnd");
}

constexpr Scene ResolveScene(bool hasWindowed,
                             bool hasMaximized,
                             bool specialViewActive,
                             bool hasFullscreen = false,
                             FullscreenBehavior fullscreenBehavior = FullscreenBehavior::Ignore) {
    if (specialViewActive) {
        return Scene::Desktop;
    }
    bool effectiveMaximized =
        hasMaximized || (hasFullscreen && fullscreenBehavior == FullscreenBehavior::UseMaximized);
    if (effectiveMaximized) {
        return Scene::Maximized;
    }
    return hasWindowed ? Scene::Windowed : Scene::Desktop;
}

constexpr Scene ResolveSceneFromInputs(
    const WindowSceneInput* inputs,
    size_t count,
    bool specialViewActive = false,
    FullscreenBehavior fullscreenBehavior = FullscreenBehavior::Ignore) {
    if (specialViewActive || !inputs || count == 0) {
        return Scene::Desktop;
    }

    bool hasWindowed = false;
    bool hasMaximized = false;

    for (size_t i = 0; i < count; ++i) {
        if (inputs[i].isExcluded) {
            continue;
        }
        if (inputs[i].isFullscreen) {
            if (fullscreenBehavior == FullscreenBehavior::Ignore) {
                continue;
            } else if (fullscreenBehavior == FullscreenBehavior::UseMaximized) {
                hasMaximized = true;
                continue;
            }
        }
        if (inputs[i].isMaximized) {
            hasMaximized = true;
        }
        if (inputs[i].isWindowed) {
            hasWindowed = true;
        }
    }

    if (hasMaximized) {
        return Scene::Maximized;
    }
    return hasWindowed ? Scene::Windowed : Scene::Desktop;
}

constexpr VisualMode ResolvePresetMode(Preset preset, Scene scene) {
    switch (preset) {
        case Preset::AdaptiveMorph:
            return scene == Scene::Maximized ? VisualMode::FullBar
                                             : VisualMode::Capsules;
        case Preset::AdaptiveColorOnly:
            return VisualMode::AdaptiveColorOnly;
        case Preset::Minimal:
            return scene == Scene::Maximized ? VisualMode::FullBar
                                             : VisualMode::Transparent;
        case Preset::AlwaysCapsules:
            return VisualMode::Capsules;
        case Preset::AlwaysFullBar:
            return VisualMode::FullBar;
    }
    return VisualMode::Capsules;
}

constexpr VisualMode ResolveVisualMode(Preset preset,
                                       Scene scene,
                                       SceneMode sceneMode) {
    switch (sceneMode) {
        case SceneMode::UsePreset:
            return ResolvePresetMode(preset, scene);
        case SceneMode::Capsules:
            return VisualMode::Capsules;
        case SceneMode::FullBar:
            return VisualMode::FullBar;
        case SceneMode::AdaptiveColorOnly:
            return VisualMode::AdaptiveColorOnly;
        case SceneMode::WindowsDefault:
            return VisualMode::WindowsDefault;
        case SceneMode::Transparent:
            return VisualMode::Transparent;
    }
    return ResolvePresetMode(preset, scene);
}

enum class SceneTopLineStyle {
    UseGlobal,
    Neutral,
    Adaptive,
    AdaptiveGlow,
    None,
};

constexpr bool WCSMatches(const wchar_t* actual, const wchar_t* expected) {
    if (!actual || !expected) return false;
    while (*actual && *expected) {
        if (*actual != *expected) return false;
        actual++;
        expected++;
    }
    return *actual == L'\0' && *expected == L'\0';
}

constexpr Preset ParsePreset(const wchar_t* value, Preset fallback = Preset::AdaptiveMorph) {
    if (WCSMatches(value, L"adaptiveMorph")) return Preset::AdaptiveMorph;
    if (WCSMatches(value, L"adaptiveColorOnly")) return Preset::AdaptiveColorOnly;
    if (WCSMatches(value, L"minimal")) return Preset::Minimal;
    if (WCSMatches(value, L"alwaysCapsules")) return Preset::AlwaysCapsules;
    if (WCSMatches(value, L"alwaysFullBar")) return Preset::AlwaysFullBar;
    return fallback;
}

constexpr SceneMode ParseSceneMode(const wchar_t* value, SceneMode fallback = SceneMode::UsePreset) {
    if (WCSMatches(value, L"usePreset")) return SceneMode::UsePreset;
    if (WCSMatches(value, L"capsules")) return SceneMode::Capsules;
    if (WCSMatches(value, L"fullBar")) return SceneMode::FullBar;
    if (WCSMatches(value, L"adaptiveColorOnly")) return SceneMode::AdaptiveColorOnly;
    if (WCSMatches(value, L"windowsDefault")) return SceneMode::WindowsDefault;
    if (WCSMatches(value, L"transparent")) return SceneMode::Transparent;
    return fallback;
}

constexpr AdaptiveProfile ParseAdaptiveProfile(const wchar_t* value, AdaptiveProfile fallback = AdaptiveProfile::Balanced) {
    if (WCSMatches(value, L"subtle")) return AdaptiveProfile::Subtle;
    if (WCSMatches(value, L"balanced")) return AdaptiveProfile::Balanced;
    if (WCSMatches(value, L"vibrant")) return AdaptiveProfile::Vibrant;
    return fallback;
}

constexpr AdaptiveProfile ParseAdaptiveProfileWithLegacyFallback(
    const wchar_t* profileValue,
    bool hasLegacyStrength,
    int legacyStrength,
    AdaptiveProfile fallback = AdaptiveProfile::Balanced) {
    if (profileValue && *profileValue != L'\0') {
        if (WCSMatches(profileValue, L"subtle")) return AdaptiveProfile::Subtle;
        if (WCSMatches(profileValue, L"balanced")) return AdaptiveProfile::Balanced;
        if (WCSMatches(profileValue, L"vibrant")) return AdaptiveProfile::Vibrant;
        return fallback;
    }
    if (hasLegacyStrength) {
        if (legacyStrength >= 1 && legacyStrength <= 49) {
            return AdaptiveProfile::Subtle;
        }
        if (legacyStrength >= 50 && legacyStrength <= 79) {
            return AdaptiveProfile::Balanced;
        }
        if (legacyStrength >= 80 && legacyStrength <= 100) {
            return AdaptiveProfile::Vibrant;
        }
    }
    return fallback;
}

constexpr TopLineStyle ParseTopLineStyle(const wchar_t* value, TopLineStyle fallback = TopLineStyle::Neutral) {
    if (WCSMatches(value, L"neutral")) return TopLineStyle::Neutral;
    if (WCSMatches(value, L"adaptive")) return TopLineStyle::Adaptive;
    if (WCSMatches(value, L"adaptiveGlow")) return TopLineStyle::AdaptiveGlow;
    if (WCSMatches(value, L"none")) return TopLineStyle::None;
    return fallback;
}

constexpr SceneTopLineStyle ParseSceneTopLineStyle(const wchar_t* value, SceneTopLineStyle fallback = SceneTopLineStyle::UseGlobal) {
    if (WCSMatches(value, L"useGlobal")) return SceneTopLineStyle::UseGlobal;
    if (WCSMatches(value, L"neutral")) return SceneTopLineStyle::Neutral;
    if (WCSMatches(value, L"adaptive")) return SceneTopLineStyle::Adaptive;
    if (WCSMatches(value, L"adaptiveGlow")) return SceneTopLineStyle::AdaptiveGlow;
    if (WCSMatches(value, L"none")) return SceneTopLineStyle::None;
    return fallback;
}

constexpr SceneTopLineStyle DefaultTopLineStyleForScene(Scene scene) {
    return (scene == Scene::Desktop || scene == Scene::Windowed)
               ? SceneTopLineStyle::None
               : SceneTopLineStyle::UseGlobal;
}

constexpr TopLineStyle ResolveTopLineStyle(TopLineStyle globalStyle, SceneTopLineStyle sceneOverride) {
    switch (sceneOverride) {
        case SceneTopLineStyle::UseGlobal:
            return globalStyle;
        case SceneTopLineStyle::Neutral:
            return TopLineStyle::Neutral;
        case SceneTopLineStyle::Adaptive:
            return TopLineStyle::Adaptive;
        case SceneTopLineStyle::AdaptiveGlow:
            return TopLineStyle::AdaptiveGlow;
        case SceneTopLineStyle::None:
            return TopLineStyle::None;
    }
    return globalStyle;
}

constexpr TopLineStyle ResolveEffectiveTopLineStyle(
    VisualMode mode,
    TopLineStyle globalStyle,
    SceneTopLineStyle sceneOverride) {
    if (mode == VisualMode::WindowsDefault) {
        return TopLineStyle::None;
    }
    return ResolveTopLineStyle(globalStyle, sceneOverride);
}

constexpr TopLineStyle ResolveEffectiveTopLineStyle(
    VisualMode mode,
    TopLineStyle resolvedStyle) {
    if (mode == VisualMode::WindowsDefault) {
        return TopLineStyle::None;
    }
    return resolvedStyle;
}

constexpr AnimationPolicy ParseAnimationPolicy(const wchar_t* value, AnimationPolicy fallback = AnimationPolicy::FollowWindows) {
    if (WCSMatches(value, L"followWindows")) return AnimationPolicy::FollowWindows;
    if (WCSMatches(value, L"always")) return AnimationPolicy::Always;
    if (WCSMatches(value, L"off")) return AnimationPolicy::Off;
    return fallback;
}

constexpr AnimationPolicy ParseAnimationPolicyWithLegacyFallback(
    const wchar_t* policyValue,
    bool hasEnableAnimation,
    bool enableAnimation,
    AnimationPolicy fallback = AnimationPolicy::FollowWindows) {
    if (policyValue && *policyValue != L'\0') {
        if (WCSMatches(policyValue, L"followWindows")) return AnimationPolicy::FollowWindows;
        if (WCSMatches(policyValue, L"always")) return AnimationPolicy::Always;
        if (WCSMatches(policyValue, L"off")) return AnimationPolicy::Off;
        return fallback;
    }
    if (hasEnableAnimation) {
        return enableAnimation ? AnimationPolicy::FollowWindows : AnimationPolicy::Off;
    }
    return fallback;
}

constexpr FullscreenBehavior ParseFullscreenBehavior(const wchar_t* value, FullscreenBehavior fallback = FullscreenBehavior::Ignore) {
    if (WCSMatches(value, L"ignore")) return FullscreenBehavior::Ignore;
    if (WCSMatches(value, L"useMaximizedProfile") || WCSMatches(value, L"useMaximized")) return FullscreenBehavior::UseMaximized;
    return fallback;
}

constexpr ForegroundDiagnosticOverride ParseForegroundDiagnosticOverride(const wchar_t* value, ForegroundDiagnosticOverride fallback = ForegroundDiagnosticOverride::Automatic) {
    if (WCSMatches(value, L"automatic")) return ForegroundDiagnosticOverride::Automatic;
    if (WCSMatches(value, L"light")) return ForegroundDiagnosticOverride::Light;
    if (WCSMatches(value, L"dark")) return ForegroundDiagnosticOverride::Dark;
    return fallback;
}

constexpr int ClampTransitionDuration(int durationMs, int defaultDurationMs = 260) {
    if (durationMs <= 0) return defaultDurationMs;
    return durationMs > 5000 ? 5000 : durationMs;
}

constexpr int ClampCaptureGracePeriod(int graceMs, int defaultGraceMs = 3000) {
    if (graceMs <= 0) return defaultGraceMs;
    return graceMs > 30000 ? 30000 : graceMs;
}

constexpr bool UsesAdaptiveBackground(VisualMode mode, bool isFullBarAdaptive = true) {
    switch (mode) {
        case VisualMode::AdaptiveColorOnly:
            return true;
        case VisualMode::FullBar:
            return isFullBarAdaptive;
        case VisualMode::Capsules:
        case VisualMode::WindowsDefault:
        case VisualMode::Transparent:
            return false;
    }
    return false;
}

// Brush construction is distinct from whether the current scene samples colors.
template <typename BuildBrush>
bool SynchronizeFullSurfaceBrush(VisualMode mode, bool adaptiveColor,
                                 std::optional<bool>& configuredAdaptive,
                                 BuildBrush&& buildBrush) {
    const bool adaptive = UsesAdaptiveBackground(mode, adaptiveColor);
    if (configuredAdaptive == adaptive) {
        return true;
    }
    if (!buildBrush(adaptive)) {
        return false;
    }
    configuredAdaptive = adaptive;
    return true;
}

constexpr bool HideNativeTaskbarStroke(VisualMode mode) {
    return mode != VisualMode::WindowsDefault;
}

constexpr bool UsesAdaptiveLine(TopLineStyle style, VisualMode mode) {
    if (mode == VisualMode::WindowsDefault) {
        return false;
    }
    return style == TopLineStyle::Adaptive || style == TopLineStyle::AdaptiveGlow;
}

constexpr bool UsesAdaptiveForeground(VisualMode mode,
                                       bool isAutomaticForeground = true,
                                       bool isFullBarAdaptive = true) {
    if (mode == VisualMode::WindowsDefault) {
        return false;
    }
    if (!isAutomaticForeground) {
        return false;
    }
    if (mode == VisualMode::Transparent) {
        return true;
    }
    return UsesAdaptiveBackground(mode, isFullBarAdaptive);
}

constexpr bool UsesAdaptiveInput(VisualMode mode,
                                 TopLineStyle lineStyle = TopLineStyle::Neutral,
                                 bool isAutomaticForeground = true,
                                 bool isFullBarAdaptive = true) {
    return UsesAdaptiveBackground(mode, isFullBarAdaptive) ||
           UsesAdaptiveLine(lineStyle, mode) ||
           UsesAdaptiveForeground(mode, isAutomaticForeground, isFullBarAdaptive);
}

// Named internal constants for Slice 4 spatial palette core
constexpr double kMaxSafeLuminanceCeiling = 180.0;
constexpr uint8_t kMaxSafeChannelCeiling = 195;
constexpr double kMaxSafeChroma = 160.0;
constexpr double kOutlierDistanceFactor = 2.5;
constexpr double kMinOutlierDistanceThreshold = 35.0;

constexpr double kCohesionDistanceThreshold = 80.0;
constexpr double kCohesionBlendFactor = 0.20;

constexpr double kProfileChromaScaleSubtle = 0.50;
constexpr double kProfileChromaScaleBalanced = 0.85;
constexpr double kProfileChromaScaleVibrant = 1.15;
constexpr double kProfileSpatialContrastSubtle = 0.75;
constexpr double kProfileSpatialContrastBalanced = 1.0;
constexpr double kProfileSpatialContrastVibrant = 1.10;

constexpr double kPaletteChangeThresholdSubtle = 5.0;
constexpr double kPaletteChangeThresholdBalanced = 3.5;
constexpr double kPaletteChangeThresholdVibrant = 2.5;

struct RgbColor {
    uint8_t r{0};
    uint8_t g{0};
    uint8_t b{0};

    constexpr bool operator==(const RgbColor& other) const = default;
};

struct RgbaColor {
    uint8_t a{255};
    uint8_t r{0};
    uint8_t g{0};
    uint8_t b{0};

    constexpr bool operator==(const RgbaColor& other) const = default;
};

struct SpatialPalette {
    RgbColor left{};
    RgbColor center{};
    RgbColor right{};

    constexpr bool operator==(const SpatialPalette& other) const = default;
};

struct SpatialSampleSet {
    std::vector<RgbColor> left;
    std::vector<RgbColor> center;
    std::vector<RgbColor> right;
};

constexpr size_t kMinimumSamplesPerSpatialZone = 3;
constexpr size_t kSpatialZoneCount = 3;
constexpr size_t kSpatialCaptureSampleCount =
    kMinimumSamplesPerSpatialZone * kSpatialZoneCount;

inline SpatialSampleSet PartitionSpatialSamples(
    std::span<const RgbColor> orderedSamples) {
    SpatialSampleSet result;
    if (orderedSamples.size() < kSpatialCaptureSampleCount) {
        return result;
    }

    result.left.assign(
        orderedSamples.begin(),
        orderedSamples.begin() + kMinimumSamplesPerSpatialZone);
    result.center.assign(
        orderedSamples.begin() + kMinimumSamplesPerSpatialZone,
        orderedSamples.begin() + kMinimumSamplesPerSpatialZone * 2);
    result.right.assign(
        orderedSamples.begin() + kMinimumSamplesPerSpatialZone * 2,
        orderedSamples.begin() + kSpatialCaptureSampleCount);
    return result;
}

constexpr double InternalLuminance(RgbColor c) {
    return 0.2126 * c.r + 0.7152 * c.g + 0.0722 * c.b;
}

constexpr uint8_t ClampByte(double val) {
    return static_cast<uint8_t>(
        val <= 0.0 ? 0 : val >= 255.0 ? 255 : static_cast<int>(val + 0.5));
}

inline double SrgbChannelToLinear(uint8_t c) {
    double v = static_cast<double>(c) / 255.0;
    return v <= 0.04045 ? v / 12.92 : std::pow((v + 0.055) / 1.055, 2.4);
}

inline uint8_t LinearChannelToSrgb(double lin) {
    double c = lin <= 0.0031308 ? 12.92 * lin : 1.055 * std::pow(std::max(0.0, lin), 1.0 / 2.4) - 0.055;
    return ClampByte(c * 255.0);
}

inline double LinearColorDistance(RgbColor first, RgbColor second) {
    double red = SrgbChannelToLinear(first.r) -
                 SrgbChannelToLinear(second.r);
    double green = SrgbChannelToLinear(first.g) -
                   SrgbChannelToLinear(second.g);
    double blue = SrgbChannelToLinear(first.b) -
                  SrgbChannelToLinear(second.b);
    return std::sqrt(red * red + green * green + blue * blue) * 255.0;
}

inline RgbColor MixLinearLight(RgbColor from, RgbColor to, double amount) {
    double blend = std::clamp(amount, 0.0, 1.0);
    auto MixChannel = [blend](uint8_t first, uint8_t second) {
        double linearFirst = SrgbChannelToLinear(first);
        double linearSecond = SrgbChannelToLinear(second);
        return LinearChannelToSrgb(
            linearFirst + (linearSecond - linearFirst) * blend);
    };
    return {
        MixChannel(from.r, to.r),
        MixChannel(from.g, to.g),
        MixChannel(from.b, to.b),
    };
}

inline RgbColor ConstrainPaletteColor(RgbColor color) {
    double red = color.r;
    double green = color.g;
    double blue = color.b;
    double luminance = InternalLuminance(color);
    if (luminance > kMaxSafeLuminanceCeiling) {
        double scale = kMaxSafeLuminanceCeiling / luminance;
        red *= scale;
        green *= scale;
        blue *= scale;
    }

    double maximum = std::max({red, green, blue});
    double minimum = std::min({red, green, blue});
    double chroma = maximum - minimum;
    if (chroma > kMaxSafeChroma) {
        double constrainedLuminance =
            0.2126 * red + 0.7152 * green + 0.0722 * blue;
        double scale = kMaxSafeChroma / chroma;
        red = constrainedLuminance + (red - constrainedLuminance) * scale;
        green = constrainedLuminance + (green - constrainedLuminance) * scale;
        blue = constrainedLuminance + (blue - constrainedLuminance) * scale;
    }

    maximum = std::max({red, green, blue});
    if (maximum > kMaxSafeChannelCeiling) {
        double scale = static_cast<double>(kMaxSafeChannelCeiling) / maximum;
        red *= scale;
        green *= scale;
        blue *= scale;
    }
    return {ClampByte(red), ClampByte(green), ClampByte(blue)};
}

inline RgbColor ReduceZoneRobustly(std::span<const RgbColor> samples) {
    if (samples.empty()) {
        return RgbColor{16, 18, 24};
    }
    if (samples.size() == 1) {
        return ConstrainPaletteColor(samples[0]);
    }

    std::vector<uint8_t> rVals;
    std::vector<uint8_t> gVals;
    std::vector<uint8_t> bVals;
    rVals.reserve(samples.size());
    gVals.reserve(samples.size());
    bVals.reserve(samples.size());
    for (const auto& s : samples) {
        rVals.push_back(s.r);
        gVals.push_back(s.g);
        bVals.push_back(s.b);
    }
    std::sort(rVals.begin(), rVals.end());
    std::sort(gVals.begin(), gVals.end());
    std::sort(bVals.begin(), bVals.end());

    size_t midIdx = samples.size() / 2;
    RgbColor medianColor{rVals[midIdx], gVals[midIdx], bVals[midIdx]};

    std::vector<double> distances;
    distances.reserve(samples.size());
    for (const auto& s : samples) {
        distances.push_back(LinearColorDistance(s, medianColor));
    }
    std::vector<double> sortedDistances = distances;
    std::sort(sortedDistances.begin(), sortedDistances.end());
    double medianDist = sortedDistances[midIdx];

    double rejectionThreshold = std::max(
        kMinOutlierDistanceThreshold, kOutlierDistanceFactor * medianDist);

    std::vector<RgbColor> kept;
    kept.reserve(samples.size());
    for (size_t i = 0; i < samples.size(); ++i) {
        if (distances[i] <= rejectionThreshold) {
            kept.push_back(samples[i]);
        }
    }
    if (kept.empty()) {
        kept.assign(samples.begin(), samples.end());
    }

    double linR = 0.0;
    double linG = 0.0;
    double linB = 0.0;
    for (const auto& k : kept) {
        linR += SrgbChannelToLinear(k.r);
        linG += SrgbChannelToLinear(k.g);
        linB += SrgbChannelToLinear(k.b);
    }
    double count = static_cast<double>(kept.size());
    linR /= count;
    linG /= count;
    linB /= count;

    uint8_t srgbR = LinearChannelToSrgb(linR);
    uint8_t srgbG = LinearChannelToSrgb(linG);
    uint8_t srgbB = LinearChannelToSrgb(linB);
    RgbColor result{srgbR, srgbG, srgbB};

    return ConstrainPaletteColor(result);
}

inline SpatialPalette HarmonizeSpatialStops(const SpatialPalette& rawPalette) {
    SpatialPalette harmonized = rawPalette;
    double distLeftCenter = LinearColorDistance(
        rawPalette.left, rawPalette.center);
    double distCenterRight = LinearColorDistance(
        rawPalette.center, rawPalette.right);

    bool harmonizeLeft = distLeftCenter > kCohesionDistanceThreshold;
    bool harmonizeRight = distCenterRight > kCohesionDistanceThreshold;

    if (!harmonizeLeft && !harmonizeRight) {
        return harmonized;
    }

    double blend = kCohesionBlendFactor;

    if (harmonizeLeft) {
        auto midpoint = MixLinearLight(
            rawPalette.left, rawPalette.center, 0.5);
        harmonized.left = MixLinearLight(
            rawPalette.left, midpoint, blend);
    }

    if (harmonizeRight) {
        auto midpoint = MixLinearLight(
            rawPalette.center, rawPalette.right, 0.5);
        harmonized.right = MixLinearLight(
            rawPalette.right, midpoint, blend);
    }

    if (harmonizeLeft && harmonizeRight) {
        auto edgeMidpoint = MixLinearLight(
            rawPalette.left, rawPalette.right, 0.5);
        auto weightedMidpoint = MixLinearLight(
            rawPalette.center, edgeMidpoint, 0.5);
        harmonized.center = MixLinearLight(
            rawPalette.center, weightedMidpoint, blend);
    } else if (harmonizeLeft) {
        auto midpoint = MixLinearLight(
            rawPalette.left, rawPalette.center, 0.5);
        harmonized.center = MixLinearLight(
            rawPalette.center, midpoint, blend);
    } else if (harmonizeRight) {
        auto midpoint = MixLinearLight(
            rawPalette.center, rawPalette.right, 0.5);
        harmonized.center = MixLinearLight(
            rawPalette.center, midpoint, blend);
    }

    return harmonized;
}

inline RgbColor ApplyProfileToColor(RgbColor color, AdaptiveProfile profile) {
    double chromaScale = kProfileChromaScaleBalanced;
    switch (profile) {
        case AdaptiveProfile::Subtle:
            chromaScale = kProfileChromaScaleSubtle;
            break;
        case AdaptiveProfile::Balanced:
            chromaScale = kProfileChromaScaleBalanced;
            break;
        case AdaptiveProfile::Vibrant:
            chromaScale = kProfileChromaScaleVibrant;
            break;
    }

    double lum = InternalLuminance(color);
    double adjR = lum + (static_cast<double>(color.r) - lum) * chromaScale;
    double adjG = lum + (static_cast<double>(color.g) - lum) * chromaScale;
    double adjB = lum + (static_cast<double>(color.b) - lum) * chromaScale;

    return ConstrainPaletteColor(
        RgbColor{ClampByte(adjR), ClampByte(adjG), ClampByte(adjB)});
}

constexpr double ProfileSpatialContrastScale(AdaptiveProfile profile) {
    switch (profile) {
        case AdaptiveProfile::Subtle:
            return kProfileSpatialContrastSubtle;
        case AdaptiveProfile::Balanced:
            return kProfileSpatialContrastBalanced;
        case AdaptiveProfile::Vibrant:
            return kProfileSpatialContrastVibrant;
    }
    return kProfileSpatialContrastBalanced;
}

inline SpatialPalette ApplyPaletteProfile(const SpatialPalette& palette, AdaptiveProfile profile) {
    SpatialPalette profiled{
        .left = ApplyProfileToColor(palette.left, profile),
        .center = ApplyProfileToColor(palette.center, profile),
        .right = ApplyProfileToColor(palette.right, profile),
    };

    std::array<double, 3> anchor{
        (SrgbChannelToLinear(profiled.left.r) +
         SrgbChannelToLinear(profiled.center.r) +
         SrgbChannelToLinear(profiled.right.r)) /
            3.0,
        (SrgbChannelToLinear(profiled.left.g) +
         SrgbChannelToLinear(profiled.center.g) +
         SrgbChannelToLinear(profiled.right.g)) /
            3.0,
        (SrgbChannelToLinear(profiled.left.b) +
         SrgbChannelToLinear(profiled.center.b) +
         SrgbChannelToLinear(profiled.right.b)) /
            3.0,
    };
    double contrastScale = ProfileSpatialContrastScale(profile);
    auto ApplySpatialContrast = [&](RgbColor color) {
        auto ScaleChannel = [&](uint8_t channel, double channelAnchor) {
            double linear = SrgbChannelToLinear(channel);
            return LinearChannelToSrgb(std::clamp(
                channelAnchor + (linear - channelAnchor) * contrastScale,
                0.0, 1.0));
        };
        return ConstrainPaletteColor({
            ScaleChannel(color.r, anchor[0]),
            ScaleChannel(color.g, anchor[1]),
            ScaleChannel(color.b, anchor[2]),
        });
    };
    return {
        .left = ApplySpatialContrast(profiled.left),
        .center = ApplySpatialContrast(profiled.center),
        .right = ApplySpatialContrast(profiled.right),
    };
}

inline SpatialPalette BuildSpatialPalette(
    const SpatialSampleSet& samples,
    AdaptiveProfile profile = AdaptiveProfile::Balanced) {
    RgbColor rawLeft = ReduceZoneRobustly(samples.left);
    RgbColor rawCenter = ReduceZoneRobustly(samples.center);
    RgbColor rawRight = ReduceZoneRobustly(samples.right);

    SpatialPalette rawPalette{rawLeft, rawCenter, rawRight};
    SpatialPalette profiled = ApplyPaletteProfile(rawPalette, profile);
    return HarmonizeSpatialStops(profiled);
}

struct PerceptualColor {
    double lightness;
    double greenRed;
    double blueYellow;
};

inline PerceptualColor ToPerceptualColor(RgbColor color) {
    double red = SrgbChannelToLinear(color.r);
    double green = SrgbChannelToLinear(color.g);
    double blue = SrgbChannelToLinear(color.b);
    double l = std::cbrt(0.4122214708 * red + 0.5363325363 * green +
                         0.0514459929 * blue);
    double m = std::cbrt(0.2119034982 * red + 0.6806995451 * green +
                         0.1073969566 * blue);
    double s = std::cbrt(0.0883024619 * red + 0.2817188376 * green +
                         0.6299787005 * blue);
    return {
        .lightness = 0.2104542553 * l + 0.7936177850 * m -
                     0.0040720468 * s,
        .greenRed = 1.9779984951 * l - 2.4285922050 * m +
                    0.4505937099 * s,
        .blueYellow = 0.0259040371 * l + 0.7827717662 * m -
                      0.8086757660 * s,
    };
}

inline double PerceptualColorDistance(RgbColor first, RgbColor second) {
    auto a = ToPerceptualColor(first);
    auto b = ToPerceptualColor(second);
    double deltaL = (a.lightness - b.lightness) * 100.0;
    double deltaA = (a.greenRed - b.greenRed) * 100.0;
    double deltaB = (a.blueYellow - b.blueYellow) * 100.0;
    return std::sqrt(deltaL * deltaL + deltaA * deltaA + deltaB * deltaB);
}

constexpr double PaletteChangeThreshold(AdaptiveProfile profile) {
    switch (profile) {
        case AdaptiveProfile::Subtle:
            return kPaletteChangeThresholdSubtle;
        case AdaptiveProfile::Balanced:
            return kPaletteChangeThresholdBalanced;
        case AdaptiveProfile::Vibrant:
            return kPaletteChangeThresholdVibrant;
    }
    return kPaletteChangeThresholdBalanced;
}

inline bool ShouldAcceptPaletteChange(
    const SpatialPalette& current,
    const SpatialPalette& candidate,
    AdaptiveProfile profile = AdaptiveProfile::Balanced) {
    double threshold = PaletteChangeThreshold(profile);
    return PerceptualColorDistance(current.left, candidate.left) >= threshold ||
           PerceptualColorDistance(current.center, candidate.center) >= threshold ||
           PerceptualColorDistance(current.right, candidate.right) >= threshold;
}

constexpr RgbColor InterpolateColor(RgbColor from, RgbColor to, double progress) {
    double p = std::clamp(progress, 0.0, 1.0);
    return RgbColor{
        .r = ClampByte(from.r + (static_cast<double>(to.r) - from.r) * p),
        .g = ClampByte(from.g + (static_cast<double>(to.g) - from.g) * p),
        .b = ClampByte(from.b + (static_cast<double>(to.b) - from.b) * p),
    };
}

constexpr SpatialPalette InterpolateSpatialPalette(
    const SpatialPalette& from,
    const SpatialPalette& to,
    double progress) {
    double p = std::clamp(progress, 0.0, 1.0);
    return SpatialPalette{
        .left = InterpolateColor(from.left, to.left, p),
        .center = InterpolateColor(from.center, to.center, p),
        .right = InterpolateColor(from.right, to.right, p),
    };
}

inline SpatialPalette BlendSpatialPalette(
    const SpatialPalette& palette,
    RgbColor tint,
    double strength) {
    double amount = std::clamp(strength, 0.0, 1.0);
    return {
        .left = ConstrainPaletteColor(
            InterpolateColor(tint, palette.left, amount)),
        .center = ConstrainPaletteColor(
            InterpolateColor(tint, palette.center, amount)),
        .right = ConstrainPaletteColor(
            InterpolateColor(tint, palette.right, amount)),
    };
}

inline constexpr int kCaptureSafetyGap = 4;
inline constexpr int kMaximizedPrimaryCaptureHeight = 72;

enum class TaskbarEdge {
    Bottom,
    Top,
    Left,
    Right,
};

inline constexpr uint64_t CalculateCapturePixelWeight(
    int pixelX,
    int pixelY,
    int bufferWidth,
    int bufferHeight,
    TaskbarEdge edge) {
    switch (edge) {
        case TaskbarEdge::Bottom:
            return (pixelY * 2 >= bufferHeight) ? 3 : 2;
        case TaskbarEdge::Top:
            return (pixelY * 2 < bufferHeight) ? 3 : 2;
        case TaskbarEdge::Left:
            return (pixelX * 2 < bufferWidth) ? 3 : 2;
        case TaskbarEdge::Right:
            return (pixelX * 2 >= bufferWidth) ? 3 : 2;
    }
    return 2;
}

struct CaptureRegions {
    RECT primary{};
    std::optional<RECT> fallback{std::nullopt};
};

struct AdaptiveSampleRequest {
    HMONITOR monitor{nullptr};
    Scene scene{Scene::Desktop};
    VisualMode mode{VisualMode::FullBar};
    TaskbarEdge edge{TaskbarEdge::Bottom};
    RECT primaryRect{};
    std::optional<RECT> fallbackRect{std::nullopt};
    uint64_t generation{0};
    bool requiresForegroundValidation{false};
    HWND window{nullptr};
    HWND anchorWindow{nullptr};
    unsigned reason{0};
};

struct SampleTargetIdentity {
    HWND window{nullptr};
    HWND anchorWindow{nullptr};
    bool requiresForegroundValidation{false};
};

inline constexpr SampleTargetIdentity ResolveSampleTargetIdentity(
    Scene scene,
    HMONITOR monitor,
    HWND foregroundWindow,
    HMONITOR foregroundMonitor,
    HWND trackedTargetWindow,
    HWND trackedAnchorWindow) {
    if (scene == Scene::Desktop) {
        return SampleTargetIdentity{
            .window = nullptr,
            .anchorWindow = nullptr,
            .requiresForegroundValidation = false,
        };
    }

    HWND targetWindow = trackedTargetWindow;
    HWND anchorWindow = trackedAnchorWindow;

    bool isForegroundOnMonitor =
        (foregroundWindow != nullptr) &&
        (foregroundMonitor == monitor);

    if (isForegroundOnMonitor) {
        if (!targetWindow || targetWindow == foregroundWindow) {
            targetWindow = foregroundWindow;
        }
        if (!anchorWindow) {
            anchorWindow = foregroundWindow;
        }
    } else {
        if (!targetWindow && anchorWindow) {
            targetWindow = anchorWindow;
        }
    }

    bool requiresForegroundValidation =
        (scene == Scene::Maximized) &&
        isForegroundOnMonitor &&
        (targetWindow != nullptr) &&
        (targetWindow == foregroundWindow);

    return SampleTargetIdentity{
        .window = targetWindow,
        .anchorWindow = anchorWindow,
        .requiresForegroundValidation = requiresForegroundValidation,
    };
}

inline CaptureRegions CalculateCaptureRegions(
    const RECT& monitorRect,
    const RECT& taskbarRect,
    TaskbarEdge edge,
    Scene scene,
    bool autoHide) {
    RECT available = monitorRect;

    switch (edge) {
        case TaskbarEdge::Bottom: {
            int bound = autoHide
                ? (monitorRect.bottom - kCaptureSafetyGap)
                : (taskbarRect.top - kCaptureSafetyGap);
            available.bottom = std::max<int>(monitorRect.top, bound);
            break;
        }
        case TaskbarEdge::Top: {
            int bound = autoHide
                ? (monitorRect.top + kCaptureSafetyGap)
                : (taskbarRect.bottom + kCaptureSafetyGap);
            available.top = std::min<int>(monitorRect.bottom, bound);
            break;
        }
        case TaskbarEdge::Left: {
            int bound = autoHide
                ? (monitorRect.left + kCaptureSafetyGap)
                : (taskbarRect.right + kCaptureSafetyGap);
            available.left = std::min<int>(monitorRect.right, bound);
            break;
        }
        case TaskbarEdge::Right: {
            int bound = autoHide
                ? (monitorRect.right - kCaptureSafetyGap)
                : (taskbarRect.left - kCaptureSafetyGap);
            available.right = std::max<int>(monitorRect.left, bound);
            break;
        }
    }

    if (scene == Scene::Desktop || scene == Scene::Windowed) {
        return CaptureRegions{
            .primary = available,
            .fallback = std::nullopt,
        };
    }

    // Scene::Maximized
    RECT primary = available;
    switch (edge) {
        case TaskbarEdge::Bottom: {
            int height = std::min<int>(
                available.bottom - available.top,
                kMaximizedPrimaryCaptureHeight);
            primary.top = available.bottom - height;
            primary.bottom = available.bottom;
            break;
        }
        case TaskbarEdge::Top: {
            int height = std::min<int>(
                available.bottom - available.top,
                kMaximizedPrimaryCaptureHeight);
            primary.top = available.top;
            primary.bottom = available.top + height;
            break;
        }
        case TaskbarEdge::Left: {
            int width = std::min<int>(
                available.right - available.left,
                kMaximizedPrimaryCaptureHeight);
            primary.left = available.left;
            primary.right = available.left + width;
            break;
        }
        case TaskbarEdge::Right: {
            int width = std::min<int>(
                available.right - available.left,
                kMaximizedPrimaryCaptureHeight);
            primary.left = available.right - width;
            primary.right = available.right;
            break;
        }
    }

    return CaptureRegions{
        .primary = primary,
        .fallback = available,
    };
}

inline constexpr uint64_t kStableBlackProbeSuppressionIntervalMs = 5000;

struct FallbackProbeState {
    uint64_t lastGeneration{0};
    Scene lastScene{Scene::Desktop};
    HWND lastWindow{nullptr};
    uint64_t suppressedUntilTick{0};
    bool isSuppressed{false};

    void Invalidate() {
        isSuppressed = false;
        suppressedUntilTick = 0;
    }
};

struct FallbackProbeDecision {
    bool shouldProbe{false};
    bool isSuppressed{false};
};

inline constexpr bool IsAllBlack(std::span<const RgbColor> samples) {
    for (const auto& sample : samples) {
        if (sample.r != 0 || sample.g != 0 || sample.b != 0) {
            return false;
        }
    }
    return true;
}

template <size_t N>
inline constexpr bool IsAllBlack(const std::array<RgbColor, N>& samples) {
    return IsAllBlack(std::span<const RgbColor>(samples));
}

inline constexpr bool IsAllBlack(
    const std::array<RgbColor, kSpatialCaptureSampleCount>& samples) {
    return IsAllBlack(std::span<const RgbColor>(samples));
}

inline FallbackProbeDecision EvaluateFallbackProbe(
    FallbackProbeState& state,
    const AdaptiveSampleRequest& request,
    bool primaryNeedsFallback,
    uint64_t currentTick) {
    bool identityChanged =
        (request.generation != state.lastGeneration) ||
        (request.scene != state.lastScene) ||
        (request.window != state.lastWindow);

    if (identityChanged) {
        state.Invalidate();
        state.lastGeneration = request.generation;
        state.lastScene = request.scene;
        state.lastWindow = request.window;
    }

    if (!request.fallbackRect.has_value() || !primaryNeedsFallback) {
        if (!primaryNeedsFallback && state.isSuppressed) {
            state.Invalidate();
        }
        return FallbackProbeDecision{
            .shouldProbe = false,
            .isSuppressed = state.isSuppressed,
        };
    }

    if (state.isSuppressed) {
        if (currentTick >= state.suppressedUntilTick) {
            state.Invalidate();
            return FallbackProbeDecision{
                .shouldProbe = true,
                .isSuppressed = false,
            };
        }
        return FallbackProbeDecision{
            .shouldProbe = false,
            .isSuppressed = true,
        };
    }

    return FallbackProbeDecision{
        .shouldProbe = true,
        .isSuppressed = false,
    };
}

inline bool ShouldProbeFallback(
    FallbackProbeState& state,
    const AdaptiveSampleRequest& request,
    bool primaryNeedsFallback,
    uint64_t currentTick) {
    return EvaluateFallbackProbe(state, request, primaryNeedsFallback, currentTick)
        .shouldProbe;
}

inline void RecordProbeResult(
    FallbackProbeState& state,
    const AdaptiveSampleRequest& request,
    bool isPrimaryBlack,
    bool isFallbackBlack,
    uint64_t currentTick,
    uint64_t suppressionIntervalTicks = kStableBlackProbeSuppressionIntervalMs) {
    state.lastGeneration = request.generation;
    state.lastScene = request.scene;
    state.lastWindow = request.window;

    if (isPrimaryBlack && isFallbackBlack) {
        state.isSuppressed = true;
        state.suppressedUntilTick = currentTick + suppressionIntervalTicks;
    } else {
        state.isSuppressed = false;
        state.suppressedUntilTick = 0;
    }
}

template <typename SamplesT>
inline SamplesT SelectAdaptiveSamples(
    const SamplesT& primarySamples,
    bool isPrimaryBlack,
    const std::optional<SamplesT>& fallbackSamples,
    bool isFallbackBlack) {
    if (isPrimaryBlack && fallbackSamples.has_value() && !isFallbackBlack) {
        return *fallbackSamples;
    }
    return primarySamples;
}

template <typename SamplesT>
inline std::optional<SamplesT> SelectAdaptiveSamples(
    const std::optional<SamplesT>& primarySamples,
    bool isPrimaryBlack,
    const std::optional<SamplesT>& fallbackSamples,
    bool isFallbackBlack) {
    if (isPrimaryBlack && fallbackSamples.has_value() && !isFallbackBlack) {
        return fallbackSamples;
    }
    if (!primarySamples.has_value() && fallbackSamples.has_value()) {
        return fallbackSamples;
    }
    return primarySamples;
}

// Slice 6 lifecycle and diagnostics constants and contracts
inline constexpr int kSamplingPeriodicIntervalMs = 1000;
inline constexpr int kSamplingGracePeriodDefaultMs = 3000;

enum class WorkerState {
    Sleeping,
    Active,
    GracePeriod,
    Fallback,
};

enum class FallbackState {
    None,
    GracePeriod,
    InFallback,
};

enum class SamplingFailureReason {
    None,
    CaptureFailed,
    SuspiciousBlack,
    StaleGeneration,
    WindowInvalid,
    SpecialViewActive,
};

enum class SamplingActionType {
    None,
    ApplyPalette,
    HoldCurrent,
    TransitionToFallback,
};

struct SamplingResult {
    bool success{false};
    std::optional<SpatialPalette> palette;
    SamplingFailureReason failureReason{SamplingFailureReason::None};
    uint64_t durationUs{0};
    uint64_t generation{0};
};

struct SamplingDecision {
    SamplingActionType action{SamplingActionType::None};
    std::optional<SpatialPalette> targetPalette;
    SamplingFailureReason reason{SamplingFailureReason::None};
};

struct SamplingLifecycleState {
    WorkerState workerState{WorkerState::Sleeping};
    FallbackState fallbackState{FallbackState::None};
    std::optional<SpatialPalette> lastValidPalette;
    uint64_t lastValidTick{0};
    uint64_t failureStartTick{0};
    uint64_t fallbackTransitionCount{0};
    SamplingFailureReason lastFailureReason{SamplingFailureReason::None};
    uint64_t checks{0};
    uint64_t acceptedChanges{0};
    uint64_t failures{0};
    uint64_t totalDurationUs{0};
    uint64_t maxDurationUs{0};

    void Reset() {
        workerState = WorkerState::Sleeping;
        fallbackState = FallbackState::None;
        lastValidPalette = std::nullopt;
        lastValidTick = 0;
        failureStartTick = 0;
        fallbackTransitionCount = 0;
        lastFailureReason = SamplingFailureReason::None;
        checks = 0;
        acceptedChanges = 0;
        failures = 0;
        totalDurationUs = 0;
        maxDurationUs = 0;
    }
};

struct MonitorSamplingDiagnostics {
    Scene scene{Scene::Desktop};
    VisualMode mode{VisualMode::FullBar};
    RECT sourceRect{};
    uint64_t sampleAgeMs{0};
    std::optional<SpatialPalette> paletteStops;
    WorkerState workerState{WorkerState::Sleeping};
    FallbackState fallbackState{FallbackState::None};
    SamplingFailureReason failureReason{SamplingFailureReason::None};
    uint64_t checks{0};
    uint64_t acceptedChanges{0};
    uint64_t failures{0};
    uint64_t totalDurationUs{0};
    uint64_t maxDurationUs{0};
    ConflictComponent conflictComponent{ConflictComponent::None};
    bool failSafeActive{false};
};

inline SamplingDecision EvaluateSamplingLifecycle(
    SamplingLifecycleState& state,
    const SamplingResult& result,
    uint64_t nowTicks,
    int gracePeriodMs = kSamplingGracePeriodDefaultMs,
    const std::optional<SpatialPalette>& fallbackPalette = std::nullopt,
    std::optional<uint64_t> currentGeneration = std::nullopt) {
    if (currentGeneration.has_value() && result.generation != 0 &&
        result.generation != *currentGeneration) {
        return SamplingDecision{SamplingActionType::None, std::nullopt,
                                SamplingFailureReason::StaleGeneration};
    }

    state.checks++;
    state.totalDurationUs += result.durationUs;
    if (result.durationUs > state.maxDurationUs) {
        state.maxDurationUs = result.durationUs;
    }

    if (result.success && result.palette.has_value()) {
        state.workerState = WorkerState::Active;
        state.fallbackState = FallbackState::None;
        state.lastValidTick = nowTicks;
        state.lastValidPalette = result.palette;
        state.failureStartTick = 0;
        state.lastFailureReason = SamplingFailureReason::None;
        state.acceptedChanges++;
        return SamplingDecision{SamplingActionType::ApplyPalette, result.palette,
                                SamplingFailureReason::None};
    }

    state.failures++;
    state.lastFailureReason = result.failureReason;
    if (state.failureStartTick == 0) {
        state.failureStartTick = nowTicks;
    }

    uint64_t elapsedFailure = nowTicks >= state.failureStartTick
                                  ? (nowTicks - state.failureStartTick)
                                  : 0;

    if (elapsedFailure <= static_cast<uint64_t>(gracePeriodMs)) {
        state.workerState = WorkerState::GracePeriod;
        state.fallbackState = FallbackState::GracePeriod;
        return SamplingDecision{SamplingActionType::HoldCurrent,
                                state.lastValidPalette, result.failureReason};
    }

    state.workerState = WorkerState::Fallback;
    if (state.fallbackState != FallbackState::InFallback) {
        state.fallbackState = FallbackState::InFallback;
        state.fallbackTransitionCount++;
        return SamplingDecision{SamplingActionType::TransitionToFallback,
                                fallbackPalette, result.failureReason};
    }

    return SamplingDecision{SamplingActionType::None, std::nullopt,
                            result.failureReason};
}

inline MonitorSamplingDiagnostics GetMonitorDiagnostics(
    const SamplingLifecycleState& state,
    Scene scene,
    VisualMode mode,
    const RECT& sourceRect,
    uint64_t nowTicks,
    ConflictComponent conflictComponent = ConflictComponent::None,
    bool failSafeActive = false) {
    MonitorSamplingDiagnostics diag{};
    diag.scene = scene;
    diag.mode = mode;
    diag.sourceRect = sourceRect;
    diag.sampleAgeMs = (state.lastValidTick && nowTicks >= state.lastValidTick)
                           ? (nowTicks - state.lastValidTick)
                           : 0;
    diag.paletteStops = state.lastValidPalette;
    diag.workerState = state.workerState;
    diag.fallbackState = state.fallbackState;
    diag.failureReason = state.lastFailureReason;
    diag.checks = state.checks;
    diag.acceptedChanges = state.acceptedChanges;
    diag.failures = state.failures;
    diag.totalDurationUs = state.totalDurationUs;
    diag.maxDurationUs = state.maxDurationUs;
    diag.conflictComponent = conflictComponent;
    diag.failSafeActive = failSafeActive;
    return diag;
}

// Slice 7 automatic unified foreground and contrast contracts
inline constexpr double kMinTextContrastRatio = 4.5;
inline constexpr double kMinGraphicContrastRatio = 3.0;
inline constexpr double kForegroundHysteresisMargin = 0.5;
inline constexpr RgbColor kLightForegroundRgb{255, 255, 255};
inline constexpr RgbColor kDarkForegroundRgb{16, 18, 24};

enum class ForegroundTone {
    Light,
    Dark,
};

enum class ForegroundOwnership {
    DoNotOwn,
    OwnLight,
    OwnDark,
};

struct ForegroundChoice {
    ForegroundOwnership ownership{ForegroundOwnership::DoNotOwn};
    std::optional<ForegroundTone> tone;
};

struct ForegroundDecision {
    ForegroundOwnership ownership{ForegroundOwnership::DoNotOwn};
    std::optional<ForegroundTone> tone;
    SpatialPalette correctedPalette{};
    double worstStopContrast{1.0};
};

// Slice 8 top separator line contracts
inline constexpr uint8_t kNeutralLineAlpha = 0x33;
inline constexpr double kAdaptiveGlowHeight = 4.0;
inline constexpr uint8_t kAdaptiveGlowTopAlpha = 80;
inline constexpr uint8_t kAdaptiveGlowBottomAlpha = 0;

constexpr RgbaColor ResolveNeutralLineColor(ForegroundTone tone) {
    if (tone == ForegroundTone::Dark) {
        return RgbaColor{kNeutralLineAlpha, kDarkForegroundRgb.r, kDarkForegroundRgb.g, kDarkForegroundRgb.b};
    }
    return RgbaColor{kNeutralLineAlpha, kLightForegroundRgb.r, kLightForegroundRgb.g, kLightForegroundRgb.b};
}

inline double CalculateRelativeLuminance(RgbColor color) {
    return 0.2126 * SrgbChannelToLinear(color.r) +
           0.7152 * SrgbChannelToLinear(color.g) +
           0.0722 * SrgbChannelToLinear(color.b);
}

inline double CalculateContrastRatio(double lum1, double lum2) {
    double lighter = std::max(lum1, lum2);
    double darker = std::min(lum1, lum2);
    return (lighter + 0.05) / (darker + 0.05);
}

inline double CalculateContrastRatio(RgbColor c1, RgbColor c2) {
    return CalculateContrastRatio(CalculateRelativeLuminance(c1),
                                  CalculateRelativeLuminance(c2));
}

inline double CalculateWorstStopContrast(const SpatialPalette& palette,
                                        RgbColor foreground) {
    double cLeft = CalculateContrastRatio(palette.left, foreground);
    double cCenter = CalculateContrastRatio(palette.center, foreground);
    double cRight = CalculateContrastRatio(palette.right, foreground);
    return std::min({cLeft, cCenter, cRight});
}

inline RgbColor AdjustStopLuminanceForLightFg(RgbColor stop, double targetMaxLum) {
    double lum = CalculateRelativeLuminance(stop);
    if (lum <= targetMaxLum) {
        return stop;
    }
    double factor = targetMaxLum / lum;
    RgbColor candidate{
        LinearChannelToSrgb(SrgbChannelToLinear(stop.r) * factor),
        LinearChannelToSrgb(SrgbChannelToLinear(stop.g) * factor),
        LinearChannelToSrgb(SrgbChannelToLinear(stop.b) * factor),
    };
    while (CalculateRelativeLuminance(candidate) > targetMaxLum) {
        if (candidate.r > 0) candidate.r--;
        if (candidate.g > 0) candidate.g--;
        if (candidate.b > 0) candidate.b--;
        if (candidate.r == 0 && candidate.g == 0 && candidate.b == 0) break;
    }
    return candidate;
}

inline RgbColor AdjustStopLuminanceForDarkFg(RgbColor stop, double targetMinLum) {
    double lum = CalculateRelativeLuminance(stop);
    if (lum >= targetMinLum) {
        return stop;
    }
    double t = (targetMinLum - lum) / (1.0 - lum);
    t = std::clamp(t, 0.0, 1.0);
    RgbColor candidate{
        LinearChannelToSrgb(SrgbChannelToLinear(stop.r) + (1.0 - SrgbChannelToLinear(stop.r)) * t),
        LinearChannelToSrgb(SrgbChannelToLinear(stop.g) + (1.0 - SrgbChannelToLinear(stop.g)) * t),
        LinearChannelToSrgb(SrgbChannelToLinear(stop.b) + (1.0 - SrgbChannelToLinear(stop.b)) * t),
    };
    while (CalculateRelativeLuminance(candidate) < targetMinLum) {
        if (candidate.r < 255) candidate.r++;
        if (candidate.g < 255) candidate.g++;
        if (candidate.b < 255) candidate.b++;
        if (candidate.r == 255 && candidate.g == 255 && candidate.b == 255) break;
    }
    return candidate;
}

inline SpatialPalette CorrectBackgroundForContrast(
    const SpatialPalette& palette,
    ForegroundTone targetTone,
    double minContrast = kMinTextContrastRatio) {
    SpatialPalette corrected = palette;
    if (targetTone == ForegroundTone::Light) {
        double targetMaxLum = (1.05 / minContrast) - 0.05;
        if (targetMaxLum < 0.0) targetMaxLum = 0.0;
        corrected.left = AdjustStopLuminanceForLightFg(palette.left, targetMaxLum);
        corrected.center = AdjustStopLuminanceForLightFg(palette.center, targetMaxLum);
        corrected.right = AdjustStopLuminanceForLightFg(palette.right, targetMaxLum);
    } else {
        double fgLum = CalculateRelativeLuminance(kDarkForegroundRgb);
        double targetMinLum = minContrast * (fgLum + 0.05) - 0.05;
        if (targetMinLum > 1.0) targetMinLum = 1.0;
        corrected.left = AdjustStopLuminanceForDarkFg(palette.left, targetMinLum);
        corrected.center = AdjustStopLuminanceForDarkFg(palette.center, targetMinLum);
        corrected.right = AdjustStopLuminanceForDarkFg(palette.right, targetMinLum);
    }
    return corrected;
}

inline ForegroundDecision EvaluateForegroundChoice(
    const SpatialPalette& palette,
    VisualMode mode,
    ForegroundDiagnosticOverride overrideOption,
    std::optional<ForegroundTone> currentTone = std::nullopt) {
    if (mode == VisualMode::WindowsDefault) {
        return ForegroundDecision{ForegroundOwnership::DoNotOwn, std::nullopt, palette, 1.0};
    }

    double worstLight = CalculateWorstStopContrast(palette, kLightForegroundRgb);
    double worstDark = CalculateWorstStopContrast(palette, kDarkForegroundRgb);

    ForegroundTone chosenTone = ForegroundTone::Light;
    if (overrideOption == ForegroundDiagnosticOverride::Light) {
        chosenTone = ForegroundTone::Light;
    } else if (overrideOption == ForegroundDiagnosticOverride::Dark) {
        chosenTone = ForegroundTone::Dark;
    } else if (currentTone.has_value()) {
        if (*currentTone == ForegroundTone::Light) {
            chosenTone = (worstDark > worstLight + kForegroundHysteresisMargin)
                             ? ForegroundTone::Dark
                             : ForegroundTone::Light;
        } else {
            chosenTone = (worstLight > worstDark + kForegroundHysteresisMargin)
                             ? ForegroundTone::Light
                             : ForegroundTone::Dark;
        }
    } else {
        chosenTone = (worstLight >= worstDark) ? ForegroundTone::Light : ForegroundTone::Dark;
    }

    SpatialPalette corrected = palette;
    RgbColor targetFg = (chosenTone == ForegroundTone::Light) ? kLightForegroundRgb : kDarkForegroundRgb;
    double finalContrast = CalculateWorstStopContrast(corrected, targetFg);

    if (finalContrast < kMinTextContrastRatio) {
        corrected = CorrectBackgroundForContrast(palette, chosenTone, kMinTextContrastRatio);
        finalContrast = CalculateWorstStopContrast(corrected, targetFg);
    }

    ForegroundOwnership ownership = (chosenTone == ForegroundTone::Light)
                                        ? ForegroundOwnership::OwnLight
                                        : ForegroundOwnership::OwnDark;

    return ForegroundDecision{ownership, chosenTone, corrected, finalContrast};
}

class ContrastController {
   public:
    ContrastController() = default;

    ForegroundDecision Update(
        const SpatialPalette& palette,
        VisualMode mode,
        ForegroundDiagnosticOverride overrideOption) {
        auto decision = EvaluateForegroundChoice(palette, mode, overrideOption, m_currentTone);
        m_currentTone = decision.tone;
        m_currentOwnership = decision.ownership;
        m_lastCorrectedPalette = decision.correctedPalette;
        m_lastWorstContrast = decision.worstStopContrast;
        return decision;
    }

    void Reset() {
        m_currentTone = std::nullopt;
        m_currentOwnership = ForegroundOwnership::DoNotOwn;
        m_lastCorrectedPalette = {};
        m_lastWorstContrast = 1.0;
    }

    std::optional<ForegroundTone> CurrentTone() const { return m_currentTone; }
    ForegroundOwnership CurrentOwnership() const { return m_currentOwnership; }
    const SpatialPalette& LastCorrectedPalette() const { return m_lastCorrectedPalette; }
    double LastWorstContrast() const { return m_lastWorstContrast; }

   private:
    std::optional<ForegroundTone> m_currentTone{std::nullopt};
    ForegroundOwnership m_currentOwnership{ForegroundOwnership::DoNotOwn};
    SpatialPalette m_lastCorrectedPalette{};
    double m_lastWorstContrast{1.0};
};

constexpr bool ResolveAnimationsEnabled(AnimationPolicy policy,
                                        bool windowsAnimationsEnabled) {
    switch (policy) {
        case AnimationPolicy::Always:
            return true;
        case AnimationPolicy::Off:
            return false;
        case AnimationPolicy::FollowWindows:
        default:
            return windowsAnimationsEnabled;
    }
}

constexpr int ResolveTransitionDurationMs(AnimationPolicy policy,
                                         bool windowsAnimationsEnabled,
                                         int configuredDurationMs,
                                         int defaultDurationMs = 260) {
    if (!ResolveAnimationsEnabled(policy, windowsAnimationsEnabled)) {
        return 0;
    }
    if (configuredDurationMs <= 0) {
        return defaultDurationMs;
    }
    return ClampTransitionDuration(configuredDurationMs, defaultDurationMs);
}

constexpr double SmoothstepProgress(double linearProgress) {
    double progress = std::clamp(linearProgress, 0.0, 1.0);
    return progress * progress * (3.0 - 2.0 * progress);
}

struct TransitionTimeline {
    double durationMs{260.0};
    double elapsedMs{0.0};

    constexpr double Progress() const {
        if (durationMs <= 0.0) {
            return 1.0;
        }
        return std::clamp(elapsedMs / durationMs, 0.0, 1.0);
    }

    constexpr double EasedProgress() const {
        return SmoothstepProgress(Progress());
    }

    constexpr bool IsComplete() const {
        return Progress() >= 1.0;
    }
};

struct CoordinatedTransitionTarget {
    SpatialPalette palette{};
    double opacity{1.0};
    TopLineStyle lineStyle{TopLineStyle::Neutral};
    ForegroundTone foregroundTone{ForegroundTone::Light};
    uint64_t generation{0};
};

class CoordinatedTransitionTimeline {
   public:
    constexpr CoordinatedTransitionTimeline() = default;

    void Reset(const CoordinatedTransitionTarget& initial) {
        current = initial;
        from = initial;
        target = initial;
        timeline = TransitionTimeline{.durationMs = 0.0, .elapsedMs = 0.0};
        isTransitioning = false;
    }

    bool Retarget(const CoordinatedTransitionTarget& next, double durationMs) {
        if (next.generation < target.generation) {
            return false;
        }
        if (isTransitioning) {
            current = SampleCurrent(timeline.EasedProgress());
        }
        from = current;
        target = next;
        timeline.durationMs = durationMs;
        timeline.elapsedMs = 0.0;
        if (durationMs <= 0.0) {
            current = target;
            isTransitioning = false;
            return true;
        }
        isTransitioning = true;
        current = SampleCurrent(timeline.EasedProgress());
        return true;
    }

    void Advance(double elapsedIncrementMs) {
        if (!isTransitioning) {
            return;
        }
        timeline.elapsedMs += elapsedIncrementMs;
        double progress = timeline.EasedProgress();
        current = SampleCurrent(progress);
        if (timeline.IsComplete()) {
            current = target;
            isTransitioning = false;
        }
    }

    constexpr const CoordinatedTransitionTarget& CurrentState() const {
        return current;
    }

    constexpr const CoordinatedTransitionTarget& Target() const {
        return target;
    }

    constexpr bool IsTransitioning() const {
        return isTransitioning;
    }

   private:
    CoordinatedTransitionTarget SampleCurrent(double progress) const {
        double p = std::clamp(progress, 0.0, 1.0);
        return CoordinatedTransitionTarget{
            .palette = InterpolateSpatialPalette(from.palette, target.palette, p),
            .opacity = from.opacity + (target.opacity - from.opacity) * p,
            .lineStyle = (p >= 1.0) ? target.lineStyle : from.lineStyle,
            .foregroundTone = (p >= 0.5) ? target.foregroundTone : from.foregroundTone,
            .generation = target.generation,
        };
    }

    CoordinatedTransitionTarget current{};
    CoordinatedTransitionTarget from{};
    CoordinatedTransitionTarget target{};
    TransitionTimeline timeline{};
    bool isTransitioning{false};
};

inline std::wstring NormalizeModuleName(std::wstring_view pathOrName) {
    size_t lastSlash = pathOrName.find_last_of(L"\\/");
    std::wstring_view name = (lastSlash != std::wstring_view::npos)
                                 ? pathOrName.substr(lastSlash + 1)
                                 : pathOrName;

    std::wstring lower;
    lower.reserve(name.size());
    for (wchar_t c : name) {
        lower.push_back((c >= L'A' && c <= L'Z') ? static_cast<wchar_t>(c + (L'a' - L'A')) : c);
    }

    constexpr std::wstring_view kWhDll = L".wh.dll";
    constexpr std::wstring_view kDll = L".dll";
    constexpr std::wstring_view kExe = L".exe";
    constexpr std::wstring_view kWh = L".wh";
    constexpr std::wstring_view kModPrefix = L"windhawk-mod-";

    if (lower.size() >= kWhDll.size() &&
        lower.compare(lower.size() - kWhDll.size(), kWhDll.size(), kWhDll) == 0) {
        lower.erase(lower.size() - kWhDll.size());
    } else if (lower.size() >= kDll.size() &&
               lower.compare(lower.size() - kDll.size(), kDll.size(), kDll) == 0) {
        lower.erase(lower.size() - kDll.size());
    } else if (lower.size() >= kExe.size() &&
               lower.compare(lower.size() - kExe.size(), kExe.size(), kExe) == 0) {
        lower.erase(lower.size() - kExe.size());
    } else if (lower.size() >= kWh.size() &&
               lower.compare(lower.size() - kWh.size(), kWh.size(), kWh) == 0) {
        lower.erase(lower.size() - kWh.size());
    }

    if (lower.starts_with(kModPrefix)) {
        lower.erase(0, kModPrefix.size());
    }

    return lower;
}

inline ConflictComponent ClassifyConflictingModule(std::wstring_view normalized) {
    if (normalized == L"taskbar-styler") {
        return ConflictComponent::TaskbarStyler;
    }
    if (normalized == L"dynamic-taskbar-transparency") {
        return ConflictComponent::DynamicTaskbarTransparency;
    }
    if (normalized == L"translucenttb" ||
        normalized.starts_with(L"translucenttb-") ||
        normalized.starts_with(L"translucenttb_")) {
        return ConflictComponent::TranslucentTB;
    }
    if (normalized == L"taskbar-background-helper") {
        return ConflictComponent::TaskbarBackgroundHelper;
    }
    if (normalized == L"explorerblurmica" ||
        normalized.starts_with(L"explorerblurmica")) {
        return ConflictComponent::ExplorerBlurMica;
    }
    return ConflictComponent::None;
}

inline bool IsConflictingModuleName(std::wstring_view pathOrName,
                                    ConflictComponent* outComponent = nullptr) {
    std::wstring normalized = NormalizeModuleName(pathOrName);
    ConflictComponent comp = ClassifyConflictingModule(normalized);
    if (outComponent) {
        *outComponent = comp;
    }
    return comp != ConflictComponent::None;
}

class ConflictStateMachine {
   public:
    using DeferredConflictHandler =
        std::function<void(ConflictComponent, std::wstring)>;

    class VisualWriteLease {
       public:
        VisualWriteLease(VisualWriteLease&& other) noexcept
            : m_owner(std::exchange(other.m_owner, nullptr)),
              m_lock(std::move(other.m_lock)) {}

        VisualWriteLease& operator=(VisualWriteLease&&) = delete;
        VisualWriteLease(const VisualWriteLease&) = delete;
        VisualWriteLease& operator=(const VisualWriteLease&) = delete;

        ~VisualWriteLease() noexcept {
            if (m_owner) {
                try {
                    m_owner->ReleaseVisualWriteLease(m_lock);
                } catch (...) {
                    // The state transition is committed before deferred effects
                    // run. Never let recovery failure terminate explorer.exe.
                }
            }
        }

       private:
        friend class ConflictStateMachine;

        VisualWriteLease(
            ConflictStateMachine* owner,
            std::unique_lock<std::recursive_mutex>&& lock)
            : m_owner(owner), m_lock(std::move(lock)) {}

        ConflictStateMachine* m_owner;
        std::unique_lock<std::recursive_mutex> m_lock;
    };

    ConflictStateMachine() = default;

    std::optional<VisualWriteLease> TryAcquireVisualWriteLease() const {
        std::unique_lock lock(m_mutex);
        if (m_failSafeActive || m_pendingConflict) {
            return std::nullopt;
        }
        ++m_visualWriteDepth;
        VisualWriteLease lease(const_cast<ConflictStateMachine*>(this),
                               std::move(lock));
        return std::optional<VisualWriteLease>(std::move(lease));
    }

    void SetDeferredConflictHandler(DeferredConflictHandler handler) {
        std::lock_guard lock(m_mutex);
        m_deferredConflictHandler = std::move(handler);
    }

    bool OnConflictDetected(ConflictComponent comp, std::wstring_view reason) {
        std::lock_guard lock(m_mutex);
        if (m_failSafeActive || m_pendingConflict ||
            comp == ConflictComponent::None) {
            return false;
        }
        if (m_visualWriteDepth != 0) {
            m_pendingConflict = true;
            m_pendingComponent = comp;
            m_pendingReason = std::wstring(reason);
            return false;
        }
        m_failSafeActive = true;
        m_component = comp;
        m_conflictReason = std::wstring(reason);
        return true;
    }

    bool OnPropertyDivergence(std::wstring_view propertyName,
                              std::wstring_view observedValue,
                              std::wstring_view expectedValue) {
        std::lock_guard lock(m_mutex);
        if (m_failSafeActive || m_pendingConflict) {
            return false;
        }
        std::wstring reason = L"Competing write on property '" +
                              std::wstring(propertyName) + L"' (observed '" +
                              std::wstring(observedValue) + L"', expected '" +
                              std::wstring(expectedValue) + L"')";
        if (m_visualWriteDepth != 0) {
            m_pendingConflict = true;
            m_pendingComponent = ConflictComponent::PropertyDivergence;
            m_pendingReason = std::move(reason);
            return false;
        }
        m_failSafeActive = true;
        m_component = ConflictComponent::PropertyDivergence;
        m_conflictReason = std::move(reason);
        return true;
    }

    bool Reconcile(bool conflictStillPresent) {
        std::lock_guard lock(m_mutex);
        if (conflictStillPresent) {
            return false;
        }
        if (!m_failSafeActive) {
            return false;
        }
        m_failSafeActive = false;
        m_component = ConflictComponent::None;
        m_conflictReason.clear();
        return true;
    }

    [[nodiscard]] bool IsFailSafeActive() const {
        std::lock_guard lock(m_mutex);
        return m_failSafeActive;
    }

    [[nodiscard]] bool AreVisualWritesAllowed() const {
        std::lock_guard lock(m_mutex);
        return !m_failSafeActive;
    }

    [[nodiscard]] bool ShouldWorkersRun() const {
        std::lock_guard lock(m_mutex);
        return !m_failSafeActive;
    }

    [[nodiscard]] ConflictComponent GetConflictComponent() const {
        std::lock_guard lock(m_mutex);
        return m_component;
    }

    [[nodiscard]] std::wstring GetConflictReason() const {
        std::lock_guard lock(m_mutex);
        return m_conflictReason;
    }

   private:
    void ReleaseVisualWriteLease(
        std::unique_lock<std::recursive_mutex>& lock) {
        DeferredConflictHandler handler;
        ConflictComponent component = ConflictComponent::None;
        std::wstring reason;
        if (--m_visualWriteDepth == 0 && m_pendingConflict) {
            m_pendingConflict = false;
            m_failSafeActive = true;
            m_component = m_pendingComponent;
            m_conflictReason = std::move(m_pendingReason);
            component = m_component;
            reason = m_conflictReason;
            handler = m_deferredConflictHandler;
            m_pendingComponent = ConflictComponent::None;
        }
        lock.unlock();
        if (handler) {
            handler(component, std::move(reason));
        }
    }

    mutable std::recursive_mutex m_mutex;
    mutable size_t m_visualWriteDepth{0};
    bool m_pendingConflict{false};
    ConflictComponent m_pendingComponent{ConflictComponent::None};
    std::wstring m_pendingReason{};
    DeferredConflictHandler m_deferredConflictHandler{};
    bool m_failSafeActive{false};
    ConflictComponent m_component{ConflictComponent::None};
    std::wstring m_conflictReason{};
};

enum class TrayContainerType {
    Unsupported,
    Grid,
    StackPanel,
};

constexpr TrayContainerType ResolveTrayContainerType(
    std::wstring_view className) noexcept {
    if (className == L"Windows.UI.Xaml.Controls.Grid" || className == L"Grid") {
        return TrayContainerType::Grid;
    }
    if (className == L"Windows.UI.Xaml.Controls.StackPanel" ||
        className == L"StackPanel") {
        return TrayContainerType::StackPanel;
    }
    return TrayContainerType::Unsupported;
}

constexpr bool IsSupportedTrayContainer(std::wstring_view className) noexcept {
    return ResolveTrayContainerType(className) != TrayContainerType::Unsupported;
}

}  // namespace adaptive_taskbar_morph

#ifndef ADAPTIVE_TASKBAR_MORPH_LOGIC_TEST

// Source code is published under the GNU General Public License v3.0.
//
// Window tracking and native taskbar backdrop code are adapted from:
// https://github.com/ramensoftware/windhawk-mods/blob/main/mods/taskbar-background-helper.wh.cpp
// Copyright (c) Michael Maltsev (m417z), GPL-3.0.
//
// The Taskbar.View symbol-hook/XAML discovery approach is adapted from:
// https://github.com/ramensoftware/windhawk-mods/blob/main/mods/taskbar-content-presenter-injector.wh.cpp
// Copyright (c) Lockframe, GPL-3.0.
//
// The WindhawkBlur-style XAML composition brush and Direct2D effect interop
// definitions are adapted from:
// https://github.com/ramensoftware/windhawk-mods/blob/main/mods/dynamic-taskbar-transparency.wh.cpp
// Copyright (c) 11581, GPL-3.0.

#ifndef WH_MOD_ID
#define WH_MOD_ID L"adaptive-taskbar-morph"
#endif

#include <windhawk_utils.h>

#include <initguid.h>
#include <d2d1_1.h>
#include <dwmapi.h>
#include <tlhelp32.h>
#include <windows.graphics.effects.h>

#undef GetCurrentTime

#include <winrt/Windows.Foundation.h>
#include <winrt/Windows.Foundation.Collections.h>
#include <winrt/Windows.Graphics.Effects.h>
#include <winrt/Windows.UI.Composition.h>
#include <winrt/Windows.UI.Core.h>
#include <winrt/Windows.UI.Xaml.Automation.Peers.h>
#include <winrt/Windows.UI.Xaml.Controls.h>
#include <winrt/Windows.UI.Xaml.Hosting.h>
#include <winrt/Windows.UI.Xaml.Media.Animation.h>
#include <winrt/Windows.UI.Xaml.Media.h>
#include <winrt/Windows.UI.Xaml.Shapes.h>
#include <winrt/Windows.UI.Xaml.h>
#include <winrt/base.h>

#define WH_WINRT_WINUI2
#include <winrt/Microsoft.UI.Xaml.Controls.h>

#include <algorithm>
#include <array>
#include <atomic>
#include <chrono>
#include <cstdarg>
#include <cstdint>
#include <cmath>
#include <functional>
#include <memory>
#include <mutex>
#include <optional>
#include <string>
#include <string_view>
#include <unordered_map>
#include <unordered_set>
#include <vector>

using namespace winrt::Windows::UI::Xaml;
namespace wuxc = winrt::Windows::UI::Xaml::Controls;
namespace wuxm = winrt::Windows::UI::Xaml::Media;
namespace wuxa = winrt::Windows::UI::Xaml::Media::Animation;
namespace wuxs = winrt::Windows::UI::Xaml::Shapes;
namespace wuxap = winrt::Windows::UI::Xaml::Automation::Peers;
namespace muxc = winrt::Microsoft::UI::Xaml::Controls;
namespace wf = winrt::Windows::Foundation;
namespace wge = winrt::Windows::Graphics::Effects;
namespace wuc = winrt::Windows::UI::Composition;
namespace wuxh = winrt::Windows::UI::Xaml::Hosting;
namespace awge = ABI::Windows::Graphics::Effects;

adaptive_taskbar_morph::ConflictStateMachine g_conflictStateMachine;

void ApplyRuntimeFailSafeEffects(
    adaptive_taskbar_morph::ConflictComponent comp,
    std::wstring_view reason) noexcept;
void TriggerRuntimeFailSafe(adaptive_taskbar_morph::ConflictComponent comp,
                            std::wstring_view reason);
void TriggerRuntimePropertyDivergence(std::wstring_view propertyName,
                                      std::wstring_view observed,
                                      std::wstring_view expected);

bool IsUnsupportedLocalExpression(wf::IInspectable const& value) {
    if (!value) {
        return false;
    }

    try {
        std::wstring_view className = winrt::get_class_name(value);
        return className.find(L"BindingExpression") != std::wstring_view::npos ||
               className.find(L"ResourceReferenceExpression") !=
                   std::wstring_view::npos ||
               className.find(L"ThemeResourceExtension") !=
                   std::wstring_view::npos;
    } catch (...) {
        // An opaque object that can't identify its runtime class can still be
        // restored by identity through SetValue. Refuse only known expression
        // objects whose SetValue round trip isn't supported by the public API.
        return false;
    }
}

class CapturedDependencyProperty {
   public:
    bool Capture(DependencyObject const& target,
                 DependencyProperty const& property,
                 const wchar_t* propertyName) {
        if (m_state.captured) {
            return m_state.isSupported;
        }
        if (!target || !property) {
            m_state.isSupported = false;
            return false;
        }

        try {
            auto localValue = target.ReadLocalValue(property);
            auto unsetValue = DependencyProperty::UnsetValue();
            bool hasLocalValue =
                winrt::get_abi(localValue) != winrt::get_abi(unsetValue);
            if (hasLocalValue && IsUnsupportedLocalExpression(localValue)) {
                m_state.isSupported = false;
                return false;
            }

            m_target = winrt::make_weak(target);
            m_property = property;
            m_propertyName = propertyName;
            if (hasLocalValue) {
                m_originalLocalValue = localValue;
            }
            return m_state.Capture(hasLocalValue);
        } catch (...) {
            m_state.isSupported = false;
            return false;
        }
    }

    bool ApplyValue(wf::IInspectable const& value) {
        auto writeLease =
            g_conflictStateMachine.TryAcquireVisualWriteLease();
        if (!writeLease) {
            return false;
        }
        if (!m_state.CanWrite()) {
            return false;
        }

        try {
            auto target = m_target.get();
            if (!target) {
                return false;
            }
            target.SetValue(m_property, value);
            return m_state.FinishWrite(true);
        } catch (...) {
            return m_state.FinishWrite(false);
        }
    }

    template <typename T>
    bool ApplyBoxed(T const& value) {
        return ApplyValue(winrt::box_value(value));
    }

    bool ApplyClear() {
        auto writeLease =
            g_conflictStateMachine.TryAcquireVisualWriteLease();
        if (!writeLease) {
            return false;
        }
        if (!m_state.CanWrite()) {
            return false;
        }

        try {
            auto target = m_target.get();
            if (!target) {
                return false;
            }
            target.ClearValue(m_property);
            return m_state.FinishWrite(true);
        } catch (...) {
            return m_state.FinishWrite(false);
        }
    }

    bool Restore() {
        if (!m_state.NeedsRestore()) {
            return true;
        }

        try {
            auto target = m_target.get();
            if (!target) {
                return false;
            }
            if (m_state.restoreAction ==
                adaptive_taskbar_morph::PropertyRestoreAction::SetValue) {
                target.SetValue(m_property, m_originalLocalValue);
            } else {
                target.ClearValue(m_property);
            }
            auto restoredLocalValue = target.ReadLocalValue(m_property);
            auto unsetValue = DependencyProperty::UnsetValue();
            bool restoredExactly =
                m_state.restoreAction ==
                        adaptive_taskbar_morph::PropertyRestoreAction::SetValue
                    ? winrt::get_abi(restoredLocalValue) ==
                          winrt::get_abi(m_originalLocalValue)
                    : winrt::get_abi(restoredLocalValue) ==
                          winrt::get_abi(unsetValue);
            if (!restoredExactly) {
                return m_state.FinishRestore(false);
            }
            return m_state.FinishRestore(true);
        } catch (...) {
            return m_state.FinishRestore(false);
        }
    }

    bool IsSupported() const {
        return m_state.isSupported;
    }

    bool IsOwned() const {
        return m_state.isOwned;
    }

    bool HadLocalValue() const {
        return m_state.hasLocalValue;
    }

    const wchar_t* Name() const {
        return m_propertyName ? m_propertyName : L"unknown";
    }

    DependencyProperty Property() const {
        return m_property;
    }

    winrt::weak_ref<DependencyObject> Target() const {
        return m_target;
    }

   private:
    winrt::weak_ref<DependencyObject> m_target;
    DependencyProperty m_property{nullptr};
    const wchar_t* m_propertyName{nullptr};
    wf::IInspectable m_originalLocalValue{nullptr};
    adaptive_taskbar_morph::CapturedPropertyState m_state;
};

struct ForegroundTargetEntry {
    std::wstring name;
    std::unique_ptr<CapturedDependencyProperty> property;
};

class ForegroundTargetRegistry {
   public:
    ForegroundTargetRegistry() = default;
    ~ForegroundTargetRegistry() {
        RestoreAll();
    }

    ForegroundTargetRegistry(const ForegroundTargetRegistry&) = delete;
    ForegroundTargetRegistry& operator=(const ForegroundTargetRegistry&) = delete;
    ForegroundTargetRegistry(ForegroundTargetRegistry&&) = default;
    ForegroundTargetRegistry& operator=(ForegroundTargetRegistry&&) = default;

    void Clear() {
        RestoreAll();
        m_targets.clear();
    }

    void PruneDeadTargets() {
        std::erase_if(m_targets, [](const ForegroundTargetEntry& entry) {
            return !entry.property || !entry.property->Target().get();
        });
    }

    bool RegisterTarget(
        DependencyObject const& target,
        DependencyProperty const& property,
        const wchar_t* name) {
        if (!target || !property) {
            return false;
        }

        PruneDeadTargets();
        void* targetAbi = winrt::get_abi(target);
        void* propAbi = winrt::get_abi(property);

        for (auto const& entry : m_targets) {
            if (entry.property) {
                auto existingTarget = entry.property->Target().get();
                if (existingTarget && winrt::get_abi(existingTarget) == targetAbi &&
                    winrt::get_abi(entry.property->Property()) == propAbi) {
                    return true;
                }
            }
        }

        auto captured = std::make_unique<CapturedDependencyProperty>();
        if (!captured->Capture(target, property, name)) {
            return false;
        }

        ForegroundTargetEntry entry{
            .name = name ? name : L"",
            .property = std::move(captured),
        };
        m_targets.push_back(std::move(entry));
        return true;
    }

    bool Apply(wuxm::Brush const& brush) {
        if (!brush) {
            return false;
        }
        PruneDeadTargets();
        bool ok = true;
        for (auto& entry : m_targets) {
            if (entry.property && entry.property->IsSupported()) {
                if (!entry.property->ApplyValue(brush)) {
                    ok = false;
                }
            }
        }
        return ok;
    }

    bool RestoreAll() {
        bool ok = true;
        for (auto it = m_targets.rbegin(); it != m_targets.rend(); ++it) {
            if (it->property && it->property->IsOwned()) {
                if (!it->property->Restore()) {
                    ok = false;
                }
            }
        }
        return ok;
    }

    size_t TargetCount() const { return m_targets.size(); }

    const std::vector<ForegroundTargetEntry>& Targets() const { return m_targets; }

   private:
    std::vector<ForegroundTargetEntry> m_targets;
};

inline void DiscoverForegroundTargets(
    DependencyObject const& root,
    ForegroundTargetRegistry& registry,
    int depth = 0) {
    if (!root || depth > 32) {
        return;
    }

    if (auto textBlock = root.try_as<wuxc::TextBlock>()) {
        registry.RegisterTarget(textBlock, wuxc::TextBlock::ForegroundProperty(), L"TextBlock.Foreground");
    } else if (auto control = root.try_as<wuxc::Control>()) {
        registry.RegisterTarget(control, wuxc::Control::ForegroundProperty(), L"Control.Foreground");
    } else if (auto icon = root.try_as<wuxc::IconElement>()) {
        registry.RegisterTarget(icon, wuxc::IconElement::ForegroundProperty(), L"IconElement.Foreground");
    } else if (auto presenter = root.try_as<wuxc::ContentPresenter>()) {
        registry.RegisterTarget(presenter, wuxc::ContentPresenter::ForegroundProperty(), L"ContentPresenter.Foreground");
    }

    int count = wuxm::VisualTreeHelper::GetChildrenCount(root);
    for (int i = 0; i < count; i++) {
        auto child = wuxm::VisualTreeHelper::GetChild(root, i);
        if (child) {
            DiscoverForegroundTargets(child, registry, depth + 1);
        }
    }
}

constexpr wchar_t kRuntimeTracePath[] =
    L"C:\\tmp\\adaptive-taskbar-morph-runtime.log";

std::mutex g_runtimeTraceMutex;
HANDLE g_runtimeTraceFile = INVALID_HANDLE_VALUE;
std::atomic<bool> g_runtimeTraceEnabled = false;

void ResetRuntimeTrace() {
    std::lock_guard lock(g_runtimeTraceMutex);
    if (g_runtimeTraceFile != INVALID_HANDLE_VALUE) {
        CloseHandle(g_runtimeTraceFile);
        g_runtimeTraceFile = INVALID_HANDLE_VALUE;
    }
    if (!g_runtimeTraceEnabled.load(std::memory_order_acquire)) {
        return;
    }
    g_runtimeTraceFile = CreateFileW(
        kRuntimeTracePath, FILE_APPEND_DATA,
        FILE_SHARE_READ | FILE_SHARE_WRITE, nullptr, OPEN_ALWAYS,
        FILE_ATTRIBUTE_NORMAL, nullptr);
}

void CloseRuntimeTrace() {
    std::lock_guard lock(g_runtimeTraceMutex);
    if (g_runtimeTraceFile != INVALID_HANDLE_VALUE) {
        CloseHandle(g_runtimeTraceFile);
        g_runtimeTraceFile = INVALID_HANDLE_VALUE;
    }
}

void RuntimeTrace(const wchar_t* format, ...) {
    if (!g_runtimeTraceEnabled.load(std::memory_order_acquire)) {
        return;
    }
    wchar_t message[1024];
    va_list args;
    va_start(args, format);
    _vsnwprintf_s(message, ARRAYSIZE(message), _TRUNCATE, format, args);
    va_end(args);

    SYSTEMTIME time{};
    GetLocalTime(&time);
    wchar_t line[1200];
    _snwprintf_s(
        line, ARRAYSIZE(line), _TRUNCATE,
        L"%02u:%02u:%02u.%03u [pid=%lu tid=%lu] %s\r\n", time.wHour,
        time.wMinute, time.wSecond, time.wMilliseconds, GetCurrentProcessId(),
        GetCurrentThreadId(), message);

    char utf8[4096];
    int bytesRequired = WideCharToMultiByte(
        CP_UTF8, 0, line, -1, utf8, ARRAYSIZE(utf8), nullptr, nullptr);
    if (bytesRequired > 1) {
        std::lock_guard lock(g_runtimeTraceMutex);
        if (g_runtimeTraceFile == INVALID_HANDLE_VALUE) {
            return;
        }
        DWORD written = 0;
        WriteFile(g_runtimeTraceFile, utf8,
                  static_cast<DWORD>(bytesRequired - 1), &written, nullptr);
    }
}

#if __cplusplus < 202302L
DECLARE_HANDLE(CO_MTA_USAGE_COOKIE);
WINOLEAPI CoIncrementMTAUsage(CO_MTA_USAGE_COOKIE* cookie);
WINOLEAPI CoDecrementMTAUsage(CO_MTA_USAGE_COOKIE cookie);
#endif

#ifndef EVENT_OBJECT_CLOAKED
#define EVENT_OBJECT_CLOAKED 0x8017
#define EVENT_OBJECT_UNCLOAKED 0x8018
#endif

constexpr DWORD EVENT_SYSTEM_PEEKSTART = 0x0021;
constexpr DWORD EVENT_SYSTEM_PEEKEND = 0x0022;

struct Settings {
    adaptive_taskbar_morph::Preset preset{adaptive_taskbar_morph::Preset::AdaptiveMorph};
    adaptive_taskbar_morph::SceneMode desktopMode{adaptive_taskbar_morph::SceneMode::UsePreset};
    adaptive_taskbar_morph::SceneMode windowedMode{adaptive_taskbar_morph::SceneMode::UsePreset};
    adaptive_taskbar_morph::SceneMode maximizedMode{adaptive_taskbar_morph::SceneMode::UsePreset};
    adaptive_taskbar_morph::AdaptiveProfile adaptiveProfile{adaptive_taskbar_morph::AdaptiveProfile::Balanced};
    adaptive_taskbar_morph::TopLineStyle topLineStyle{adaptive_taskbar_morph::TopLineStyle::Neutral};
    adaptive_taskbar_morph::SceneTopLineStyle desktopTopLineStyle{
        adaptive_taskbar_morph::DefaultTopLineStyleForScene(
            adaptive_taskbar_morph::Scene::Desktop)};
    adaptive_taskbar_morph::SceneTopLineStyle windowedTopLineStyle{
        adaptive_taskbar_morph::DefaultTopLineStyleForScene(
            adaptive_taskbar_morph::Scene::Windowed)};
    adaptive_taskbar_morph::SceneTopLineStyle maximizedTopLineStyle{adaptive_taskbar_morph::SceneTopLineStyle::UseGlobal};
    adaptive_taskbar_morph::AnimationPolicy animationPolicy{adaptive_taskbar_morph::AnimationPolicy::FollowWindows};
    bool enabledAnimation{true};
    int animationDurationMs{260};
    int captureGracePeriodMs{adaptive_taskbar_morph::kSamplingGracePeriodDefaultMs};
    int desktopTopInset{0};
    int desktopBottomInset{4};
    int desktopCornerRadius{10};
    int maximizedTopInset{0};
    int maximizedBottomInset{0};
    int maximizedCornerRadius{0};
    winrt::Windows::UI::Color desktopTintColor{0xFF, 0x30, 0x32, 0x38};
    double desktopTintOpacity{0.18};
    winrt::Windows::UI::Color maximizedTintColor{0xFF, 0x10, 0x12, 0x18};
    winrt::Windows::UI::Color fallbackColor{0xFF, 0x10, 0x12, 0x18};
    int blurAmount{20};
    bool adaptiveColor{true};
    double adaptiveStrength{0.65};
    adaptive_taskbar_morph::FullscreenBehavior fullscreenBehavior{adaptive_taskbar_morph::FullscreenBehavior::Ignore};
    bool treatFullscreenAsMaximized{false};
    std::unordered_set<std::wstring> excludedPrograms;
    adaptive_taskbar_morph::ForegroundDiagnosticOverride foregroundOverride{adaptive_taskbar_morph::ForegroundDiagnosticOverride::Automatic};
    bool debugLogging{false};
};

Settings g_settings{};
std::mutex g_settingsMutex;
std::atomic<bool> g_unloading = false;
std::atomic<bool> g_taskbarViewDllLoaded = false;

Settings GetSettingsSnapshot() {
    std::lock_guard lock(g_settingsMutex);
    return g_settings;
}

inline bool QueryWindowsAnimationsEnabled() {
    BOOL clientAnimations = TRUE;
    if (SystemParametersInfoW(SPI_GETCLIENTAREAANIMATION, 0, &clientAnimations, 0)) {
        return clientAnimations != FALSE;
    }
    return true;
}

inline bool IsAnimationAllowed(const Settings& settings) {
    bool winAnim = QueryWindowsAnimationsEnabled();
    return adaptive_taskbar_morph::ResolveAnimationsEnabled(
        settings.animationPolicy, winAnim);
}

inline int GetEffectiveAnimationDurationMs(const Settings& settings) {
    bool winAnim = QueryWindowsAnimationsEnabled();
    return adaptive_taskbar_morph::ResolveTransitionDurationMs(
        settings.animationPolicy, winAnim, settings.animationDurationMs);
}

bool IsDebugLoggingEnabled() {
    std::lock_guard lock(g_settingsMutex);
    return g_settings.debugLogging;
}

#define DebugLog(...)                \
    do {                             \
        if (IsDebugLoggingEnabled()) \
            Wh_Log(__VA_ARGS__);     \
    } while (0)

winrt::Windows::UI::Color ParseColor(PCWSTR text,
                                     winrt::Windows::UI::Color fallback) {
    if (!text || wcslen(text) != 7 || text[0] != L'#') {
        return fallback;
    }

    WCHAR* end = nullptr;
    unsigned long value = wcstoul(text + 1, &end, 16);
    if (!end || *end) {
        return fallback;
    }

    return {
        .A = 0xFF,
        .R = static_cast<uint8_t>((value >> 16) & 0xFF),
        .G = static_cast<uint8_t>((value >> 8) & 0xFF),
        .B = static_cast<uint8_t>(value & 0xFF),
    };
}

std::wstring Uppercase(std::wstring value) {
    if (!value.empty()) {
        LCMapStringEx(LOCALE_NAME_USER_DEFAULT, LCMAP_UPPERCASE, value.data(),
                      static_cast<int>(value.size()), value.data(),
                      static_cast<int>(value.size()), nullptr, nullptr, 0);
    }
    return value;
}

void LoadSettings() {
    std::lock_guard lock(g_settingsMutex);
    PCWSTR preset = Wh_GetStringSetting(L"preset");
    PCWSTR desktopMode = Wh_GetStringSetting(L"scenes.desktop");
    PCWSTR windowedMode = Wh_GetStringSetting(L"scenes.windowed");
    PCWSTR maximizedMode = Wh_GetStringSetting(L"scenes.maximized");
    g_settings.preset = adaptive_taskbar_morph::ParsePreset(preset);
    g_settings.desktopMode = adaptive_taskbar_morph::ParseSceneMode(desktopMode);
    g_settings.windowedMode = adaptive_taskbar_morph::ParseSceneMode(windowedMode);
    g_settings.maximizedMode = adaptive_taskbar_morph::ParseSceneMode(maximizedMode);
    Wh_FreeStringSetting(preset);
    Wh_FreeStringSetting(desktopMode);
    Wh_FreeStringSetting(windowedMode);
    Wh_FreeStringSetting(maximizedMode);

    PCWSTR adaptiveProfile = Wh_GetStringSetting(L"adaptiveProfile");
    int legacyStrength = Wh_GetIntSetting(L"fullBarAppearance.adaptiveStrength");
    bool hasLegacyStrength = (legacyStrength > 0);
    g_settings.adaptiveProfile = adaptive_taskbar_morph::ParseAdaptiveProfileWithLegacyFallback(
        adaptiveProfile, hasLegacyStrength, legacyStrength);
    Wh_FreeStringSetting(adaptiveProfile);

    PCWSTR topLine = Wh_GetStringSetting(L"topLine");
    g_settings.topLineStyle = adaptive_taskbar_morph::ParseTopLineStyle(topLine);
    Wh_FreeStringSetting(topLine);

    PCWSTR desktopTopLine = Wh_GetStringSetting(L"topLineOverrides.desktop");
    PCWSTR windowedTopLine = Wh_GetStringSetting(L"topLineOverrides.windowed");
    PCWSTR maximizedTopLine = Wh_GetStringSetting(L"topLineOverrides.maximized");
    g_settings.desktopTopLineStyle = adaptive_taskbar_morph::ParseSceneTopLineStyle(
        desktopTopLine,
        adaptive_taskbar_morph::DefaultTopLineStyleForScene(
            adaptive_taskbar_morph::Scene::Desktop));
    g_settings.windowedTopLineStyle = adaptive_taskbar_morph::ParseSceneTopLineStyle(
        windowedTopLine,
        adaptive_taskbar_morph::DefaultTopLineStyleForScene(
            adaptive_taskbar_morph::Scene::Windowed));
    g_settings.maximizedTopLineStyle = adaptive_taskbar_morph::ParseSceneTopLineStyle(
        maximizedTopLine,
        adaptive_taskbar_morph::DefaultTopLineStyleForScene(
            adaptive_taskbar_morph::Scene::Maximized));
    Wh_FreeStringSetting(desktopTopLine);
    Wh_FreeStringSetting(windowedTopLine);
    Wh_FreeStringSetting(maximizedTopLine);

    PCWSTR animationPolicy = Wh_GetStringSetting(L"animationPolicy");
    int legacyEnableAnimation = Wh_GetIntSetting(L"behavior.enableAnimation");
    bool hasLegacyEnableAnimation = (animationPolicy == nullptr || *animationPolicy == L'\0');
    g_settings.animationPolicy = adaptive_taskbar_morph::ParseAnimationPolicyWithLegacyFallback(
        animationPolicy, hasLegacyEnableAnimation, legacyEnableAnimation != 0);
    g_settings.enabledAnimation = IsAnimationAllowed(g_settings);
    Wh_FreeStringSetting(animationPolicy);

    int rawDuration = Wh_GetIntSetting(L"behavior.animationDurationMs");
    if (rawDuration <= 0) {
        rawDuration = Wh_GetIntSetting(L"behavior.animationDuration");
    }
    g_settings.animationDurationMs = adaptive_taskbar_morph::ClampTransitionDuration(rawDuration);

    int rawGrace = Wh_GetIntSetting(L"behavior.captureGracePeriodMs");
    if (rawGrace <= 0) {
        rawGrace = Wh_GetIntSetting(L"behavior.captureGracePeriod");
    }
    g_settings.captureGracePeriodMs = adaptive_taskbar_morph::ClampCaptureGracePeriod(rawGrace);

    g_settings.desktopTopInset = std::clamp(Wh_GetIntSetting(L"capsuleAppearance.topInset"), 0, 24);
    g_settings.desktopBottomInset = std::clamp(Wh_GetIntSetting(L"capsuleAppearance.bottomInset"), 0, 24);
    g_settings.desktopCornerRadius = std::clamp(Wh_GetIntSetting(L"capsuleAppearance.cornerRadius"), 0, 40);
    g_settings.maximizedTopInset = std::clamp(Wh_GetIntSetting(L"fullBarAppearance.topInset"), 0, 24);
    g_settings.maximizedBottomInset = std::clamp(Wh_GetIntSetting(L"fullBarAppearance.bottomInset"), 0, 24);
    g_settings.maximizedCornerRadius = std::clamp(Wh_GetIntSetting(L"fullBarAppearance.cornerRadius"), 0, 40);

    const winrt::Windows::UI::Color desktopTintFallback{0xFF, 0x30, 0x32, 0x38};
    const winrt::Windows::UI::Color neutralFallbackColor{0xFF, 0x10, 0x12, 0x18};

    PCWSTR desktopColor = Wh_GetStringSetting(L"capsuleAppearance.tintColor");
    PCWSTR fallbackColor = Wh_GetStringSetting(L"fullBarAppearance.fallbackColor");
    PCWSTR staticColor = Wh_GetStringSetting(L"fullBarAppearance.staticColor");

    int desktopTintOpacity = std::clamp(Wh_GetIntSetting(L"capsuleAppearance.tintOpacity"), 0, 100);
    g_settings.desktopTintColor = ParseColor(desktopColor, desktopTintFallback);

    g_settings.fallbackColor = ParseColor(fallbackColor, neutralFallbackColor);
    winrt::Windows::UI::Color staticColorFallback = (fallbackColor && *fallbackColor)
        ? g_settings.fallbackColor
        : neutralFallbackColor;
    g_settings.maximizedTintColor = ParseColor(staticColor, staticColorFallback);

    g_settings.desktopTintOpacity = desktopTintOpacity / 100.0;
    g_settings.blurAmount = std::clamp(Wh_GetIntSetting(L"capsuleAppearance.blurAmount"), 0, 100);

    Wh_FreeStringSetting(desktopColor);
    Wh_FreeStringSetting(fallbackColor);
    Wh_FreeStringSetting(staticColor);

    PCWSTR colorMode = Wh_GetStringSetting(L"fullBarAppearance.colorMode");
    g_settings.adaptiveColor = !colorMode || wcscmp(colorMode, L"static") != 0;
    Wh_FreeStringSetting(colorMode);

    g_settings.adaptiveStrength = 0.65;

    g_settings.debugLogging = Wh_GetIntSetting(L"advanced.debugLogging");
    g_runtimeTraceEnabled.store(g_settings.debugLogging, std::memory_order_release);

    PCWSTR fullscreenBehavior = Wh_GetStringSetting(L"behavior.fullscreen");
    g_settings.fullscreenBehavior = adaptive_taskbar_morph::ParseFullscreenBehavior(fullscreenBehavior);
    g_settings.treatFullscreenAsMaximized = (g_settings.fullscreenBehavior == adaptive_taskbar_morph::FullscreenBehavior::UseMaximized);
    Wh_FreeStringSetting(fullscreenBehavior);

    PCWSTR foregroundOverride = Wh_GetStringSetting(L"advanced.foregroundOverride");
    g_settings.foregroundOverride = adaptive_taskbar_morph::ParseForegroundDiagnosticOverride(foregroundOverride);
    Wh_FreeStringSetting(foregroundOverride);

    g_settings.excludedPrograms.clear();
    for (int i = 0;; i++) {
        PCWSTR value = Wh_GetStringSetting(L"behavior.excludedPrograms[%d]", i);
        bool hasValue = value && *value;
        if (hasValue) {
            g_settings.excludedPrograms.insert(Uppercase(value));
        }
        Wh_FreeStringSetting(value);
        if (!hasValue) {
            break;
        }
    }
}

template <>
inline constexpr winrt::guid
    winrt::impl::guid_v<winrt::impl::abi_t<wf::IPropertyValue>>{
        winrt::impl::guid_v<wf::IPropertyValue>};

typedef enum MORPH_GAUSSIANBLUR_OPTIMIZATION {
    MORPH_GAUSSIANBLUR_OPTIMIZATION_SPEED = 0,
    MORPH_GAUSSIANBLUR_OPTIMIZATION_BALANCED = 1,
    MORPH_GAUSSIANBLUR_OPTIMIZATION_QUALITY = 2,
    MORPH_GAUSSIANBLUR_OPTIMIZATION_FORCE_DWORD = 0xffffffff
} MORPH_GAUSSIANBLUR_OPTIMIZATION;

#ifndef BUILD_WINDOWS
namespace ABI {
#endif
namespace Windows {
namespace Graphics {
namespace Effects {

typedef interface IGraphicsEffectSource IGraphicsEffectSource;
typedef interface IGraphicsEffectD2D1Interop IGraphicsEffectD2D1Interop;

typedef enum GRAPHICS_EFFECT_PROPERTY_MAPPING {
    GRAPHICS_EFFECT_PROPERTY_MAPPING_UNKNOWN,
    GRAPHICS_EFFECT_PROPERTY_MAPPING_DIRECT,
    GRAPHICS_EFFECT_PROPERTY_MAPPING_VECTORX,
    GRAPHICS_EFFECT_PROPERTY_MAPPING_VECTORY,
    GRAPHICS_EFFECT_PROPERTY_MAPPING_VECTORZ,
    GRAPHICS_EFFECT_PROPERTY_MAPPING_VECTORW,
    GRAPHICS_EFFECT_PROPERTY_MAPPING_RECT_TO_VECTOR4,
    GRAPHICS_EFFECT_PROPERTY_MAPPING_RADIANS_TO_DEGREES,
    GRAPHICS_EFFECT_PROPERTY_MAPPING_COLORMATRIX_ALPHA_MODE,
    GRAPHICS_EFFECT_PROPERTY_MAPPING_COLOR_TO_VECTOR3,
    GRAPHICS_EFFECT_PROPERTY_MAPPING_COLOR_TO_VECTOR4
} GRAPHICS_EFFECT_PROPERTY_MAPPING;

#undef INTERFACE
#define INTERFACE IGraphicsEffectD2D1Interop
DECLARE_INTERFACE_IID_(IGraphicsEffectD2D1Interop,
                       IUnknown,
                       "2FC57384-A068-44D7-A331-30982FCF7177") {
    STDMETHOD(GetEffectId)(_Out_ GUID* id) PURE;
    STDMETHOD(GetNamedPropertyMapping)
    (LPCWSTR name,
     _Out_ UINT* index,
     _Out_ GRAPHICS_EFFECT_PROPERTY_MAPPING* mapping) PURE;
    STDMETHOD(GetPropertyCount)(_Out_ UINT* count) PURE;
    STDMETHOD(GetProperty)
    (UINT index, _Outptr_ winrt::impl::abi_t<wf::IPropertyValue>** value) PURE;
    STDMETHOD(GetSource)(UINT index,
                         _Outptr_ IGraphicsEffectSource** source) PURE;
    STDMETHOD(GetSourceCount)(_Out_ UINT* count) PURE;
};

}  // namespace Effects
}  // namespace Graphics
}  // namespace Windows
#ifndef BUILD_WINDOWS
}  // namespace ABI
#endif

template <>
inline constexpr winrt::guid
    winrt::impl::guid_v<awge::IGraphicsEffectD2D1Interop>{
        0x2FC57384,
        0xA068,
        0x44D7,
        {0xA3, 0x31, 0x30, 0x98, 0x2F, 0xCF, 0x71, 0x77}};

struct CompositeEffect
    : winrt::implements<CompositeEffect,
                        wge::IGraphicsEffect,
                        wge::IGraphicsEffectSource,
                        awge::IGraphicsEffectD2D1Interop> {
    HRESULT STDMETHODCALLTYPE GetEffectId(GUID* id) noexcept override {
        if (!id) {
            return E_INVALIDARG;
        }
        *id = CLSID_D2D1Composite;
        return S_OK;
    }

    HRESULT STDMETHODCALLTYPE GetNamedPropertyMapping(
        LPCWSTR name,
        UINT* index,
        awge::GRAPHICS_EFFECT_PROPERTY_MAPPING* mapping) noexcept override {
        if (!name || !index || !mapping) {
            return E_INVALIDARG;
        }
        if (std::wstring_view(name) == L"Mode") {
            *index = D2D1_COMPOSITE_PROP_MODE;
            *mapping = awge::GRAPHICS_EFFECT_PROPERTY_MAPPING_DIRECT;
            return S_OK;
        }
        return E_INVALIDARG;
    }

    HRESULT STDMETHODCALLTYPE GetPropertyCount(UINT* count) noexcept override {
        if (!count) {
            return E_INVALIDARG;
        }
        *count = 1;
        return S_OK;
    }

    HRESULT STDMETHODCALLTYPE GetProperty(
        UINT index,
        winrt::impl::abi_t<wf::IPropertyValue>** value) noexcept override try {
        if (!value) {
            return E_INVALIDARG;
        }
        if (index != D2D1_COMPOSITE_PROP_MODE) {
            return E_BOUNDS;
        }
        *value = wf::PropertyValue::CreateUInt32(static_cast<UINT32>(Mode))
                     .as<winrt::impl::abi_t<wf::IPropertyValue>>()
                     .detach();
        return S_OK;
    } catch (...) {
        return winrt::to_hresult();
    }

    HRESULT STDMETHODCALLTYPE GetSource(UINT index,
                                        awge::IGraphicsEffectSource** source)
        noexcept override try {
        if (!source) {
            return E_INVALIDARG;
        }
        winrt::copy_to_abi(Sources.at(index), *reinterpret_cast<void**>(source));
        return S_OK;
    } catch (...) {
        return winrt::to_hresult();
    }

    HRESULT STDMETHODCALLTYPE GetSourceCount(UINT* count) noexcept override {
        if (!count) {
            return E_INVALIDARG;
        }
        *count = static_cast<UINT>(Sources.size());
        return S_OK;
    }

    winrt::hstring Name() {
        return name;
    }

    void Name(winrt::hstring value) {
        name = value;
    }

    std::vector<wge::IGraphicsEffectSource> Sources;
    D2D1_COMPOSITE_MODE Mode = D2D1_COMPOSITE_MODE_SOURCE_OVER;

   private:
    winrt::hstring name = L"CompositeEffect";
};

struct FloodEffect
    : winrt::implements<FloodEffect,
                        wge::IGraphicsEffect,
                        wge::IGraphicsEffectSource,
                        awge::IGraphicsEffectD2D1Interop> {
    HRESULT STDMETHODCALLTYPE GetEffectId(GUID* id) noexcept override {
        if (!id) {
            return E_INVALIDARG;
        }
        *id = CLSID_D2D1Flood;
        return S_OK;
    }

    HRESULT STDMETHODCALLTYPE GetNamedPropertyMapping(
        LPCWSTR name,
        UINT* index,
        awge::GRAPHICS_EFFECT_PROPERTY_MAPPING* mapping) noexcept override {
        if (!name || !index || !mapping) {
            return E_INVALIDARG;
        }
        if (std::wstring_view(name) == L"Color") {
            *index = D2D1_FLOOD_PROP_COLOR;
            *mapping = awge::GRAPHICS_EFFECT_PROPERTY_MAPPING_DIRECT;
            return S_OK;
        }
        return E_INVALIDARG;
    }

    HRESULT STDMETHODCALLTYPE GetPropertyCount(UINT* count) noexcept override {
        if (!count) {
            return E_INVALIDARG;
        }
        *count = 1;
        return S_OK;
    }

    HRESULT STDMETHODCALLTYPE GetProperty(
        UINT index,
        winrt::impl::abi_t<wf::IPropertyValue>** value) noexcept override try {
        if (!value) {
            return E_INVALIDARG;
        }
        if (index != D2D1_FLOOD_PROP_COLOR) {
            return E_BOUNDS;
        }
        *value = wf::PropertyValue::CreateSingleArray({
                     Color.R / 255.0f,
                     Color.G / 255.0f,
                     Color.B / 255.0f,
                     Color.A / 255.0f,
                 })
                     .as<winrt::impl::abi_t<wf::IPropertyValue>>()
                     .detach();
        return S_OK;
    } catch (...) {
        return winrt::to_hresult();
    }

    HRESULT STDMETHODCALLTYPE GetSource(UINT,
                                        awge::IGraphicsEffectSource** source)
        noexcept override {
        if (!source) {
            return E_INVALIDARG;
        }
        return E_BOUNDS;
    }

    HRESULT STDMETHODCALLTYPE GetSourceCount(UINT* count) noexcept override {
        if (!count) {
            return E_INVALIDARG;
        }
        *count = 0;
        return S_OK;
    }

    winrt::hstring Name() {
        return name;
    }

    void Name(winrt::hstring value) {
        name = value;
    }

    winrt::Windows::UI::Color Color{};

   private:
    winrt::hstring name = L"FloodEffect";
};

struct GaussianBlurEffect
    : winrt::implements<GaussianBlurEffect,
                        wge::IGraphicsEffect,
                        wge::IGraphicsEffectSource,
                        awge::IGraphicsEffectD2D1Interop> {
    HRESULT STDMETHODCALLTYPE GetEffectId(GUID* id) noexcept override {
        if (!id) {
            return E_INVALIDARG;
        }
        *id = CLSID_D2D1GaussianBlur;
        return S_OK;
    }

    HRESULT STDMETHODCALLTYPE GetNamedPropertyMapping(
        LPCWSTR name,
        UINT* index,
        awge::GRAPHICS_EFFECT_PROPERTY_MAPPING* mapping) noexcept override {
        if (!name || !index || !mapping) {
            return E_INVALIDARG;
        }

        const std::wstring_view nameView(name);
        if (nameView == L"BlurAmount") {
            *index = D2D1_GAUSSIANBLUR_PROP_STANDARD_DEVIATION;
            *mapping = awge::GRAPHICS_EFFECT_PROPERTY_MAPPING_DIRECT;
            return S_OK;
        }
        if (nameView == L"Optimization") {
            *index = D2D1_GAUSSIANBLUR_PROP_OPTIMIZATION;
            *mapping = awge::GRAPHICS_EFFECT_PROPERTY_MAPPING_DIRECT;
            return S_OK;
        }
        if (nameView == L"BorderMode") {
            *index = D2D1_GAUSSIANBLUR_PROP_BORDER_MODE;
            *mapping = awge::GRAPHICS_EFFECT_PROPERTY_MAPPING_DIRECT;
            return S_OK;
        }

        return E_INVALIDARG;
    }

    HRESULT STDMETHODCALLTYPE GetPropertyCount(UINT* count) noexcept override {
        if (!count) {
            return E_INVALIDARG;
        }
        *count = 3;
        return S_OK;
    }

    HRESULT STDMETHODCALLTYPE GetProperty(
        UINT index,
        winrt::impl::abi_t<wf::IPropertyValue>** value) noexcept override try {
        if (!value) {
            return E_INVALIDARG;
        }

        switch (index) {
            case D2D1_GAUSSIANBLUR_PROP_STANDARD_DEVIATION:
                *value = wf::PropertyValue::CreateSingle(BlurAmount)
                             .as<winrt::impl::abi_t<wf::IPropertyValue>>()
                             .detach();
                break;
            case D2D1_GAUSSIANBLUR_PROP_OPTIMIZATION:
                *value =
                    wf::PropertyValue::CreateUInt32(
                        static_cast<UINT32>(Optimization))
                        .as<winrt::impl::abi_t<wf::IPropertyValue>>()
                        .detach();
                break;
            case D2D1_GAUSSIANBLUR_PROP_BORDER_MODE:
                *value = wf::PropertyValue::CreateUInt32(
                             static_cast<UINT32>(BorderMode))
                             .as<winrt::impl::abi_t<wf::IPropertyValue>>()
                             .detach();
                break;
            default:
                return E_BOUNDS;
        }

        return S_OK;
    } catch (...) {
        return winrt::to_hresult();
    }

    HRESULT STDMETHODCALLTYPE GetSource(UINT index,
                                        awge::IGraphicsEffectSource** source)
        noexcept override {
        if (!source) {
            return E_INVALIDARG;
        }
        if (index != 0) {
            return E_BOUNDS;
        }
        winrt::copy_to_abi(Source, *reinterpret_cast<void**>(source));
        return S_OK;
    }

    HRESULT STDMETHODCALLTYPE GetSourceCount(UINT* count) noexcept override {
        if (!count) {
            return E_INVALIDARG;
        }
        *count = 1;
        return S_OK;
    }

    winrt::hstring Name() {
        return name;
    }

    void Name(winrt::hstring value) {
        name = value;
    }

    wge::IGraphicsEffectSource Source{nullptr};
    float BlurAmount = 3.0f;
    MORPH_GAUSSIANBLUR_OPTIMIZATION Optimization =
        MORPH_GAUSSIANBLUR_OPTIMIZATION_BALANCED;
    D2D1_BORDER_MODE BorderMode = D2D1_BORDER_MODE_SOFT;

   private:
    winrt::hstring name = L"GaussianBlurEffect";
};

struct AdaptiveColorTriplet {
    winrt::Windows::UI::Color left{};
    winrt::Windows::UI::Color center{};
    winrt::Windows::UI::Color right{};
    uint64_t generation = 0;
    HWND sourceWindow = nullptr;
    HWND anchorWindow = nullptr;
    std::array<winrt::Windows::UI::Color, 5> samples{};
    winrt::Windows::UI::Color base{};
};

constexpr bool SameRgb(winrt::Windows::UI::Color first,
                       winrt::Windows::UI::Color second) {
    return first.R == second.R && first.G == second.G &&
           first.B == second.B;
}

constexpr double SmoothstepAdaptiveProgress(double linearProgress) {
    return adaptive_taskbar_morph::SmoothstepProgress(linearProgress);
}

constexpr winrt::Windows::UI::Color InterpolateAdaptiveColor(
    winrt::Windows::UI::Color from,
    winrt::Windows::UI::Color to,
    double easedProgress) {
    auto interpolated = adaptive_taskbar_morph::InterpolateColor(
        adaptive_taskbar_morph::RgbColor{from.R, from.G, from.B},
        adaptive_taskbar_morph::RgbColor{to.R, to.G, to.B},
        easedProgress);
    return {
        .A = 0xFF,
        .R = interpolated.r,
        .G = interpolated.g,
        .B = interpolated.b,
    };
}

constexpr auto kInterpolationFrom =
    winrt::Windows::UI::Color{0xFF, 0, 20, 40};
constexpr auto kInterpolationTo =
    winrt::Windows::UI::Color{0xFF, 100, 120, 140};
static_assert(SameRgb(
    InterpolateAdaptiveColor(kInterpolationFrom, kInterpolationTo,
                             SmoothstepAdaptiveProgress(0.0)),
    kInterpolationFrom));
static_assert(SameRgb(
    InterpolateAdaptiveColor(kInterpolationFrom, kInterpolationTo,
                             SmoothstepAdaptiveProgress(1.0)),
    kInterpolationTo));
static_assert(SameRgb(
    InterpolateAdaptiveColor(kInterpolationFrom, kInterpolationTo,
                             SmoothstepAdaptiveProgress(0.5)),
    winrt::Windows::UI::Color{0xFF, 50, 70, 90}));
constexpr auto kRetargetStart =
    InterpolateAdaptiveColor(kInterpolationFrom, kInterpolationTo,
                             SmoothstepAdaptiveProgress(0.5));
static_assert(SameRgb(
    InterpolateAdaptiveColor(
        kRetargetStart,
        winrt::Windows::UI::Color{0xFF, 20, 40, 60},
        SmoothstepAdaptiveProgress(0.0)),
    kRetargetStart));
static_assert(
    InterpolateAdaptiveColor(kInterpolationFrom, kInterpolationTo,
                             SmoothstepAdaptiveProgress(0.25))
        .B <
    InterpolateAdaptiveColor(kInterpolationFrom, kInterpolationTo,
                             SmoothstepAdaptiveProgress(0.75))
        .B);

bool ShouldApplyAdaptiveColors(
    const AdaptiveColorTriplet& previous,
    const AdaptiveColorTriplet& next,
    adaptive_taskbar_morph::AdaptiveProfile profile) {
    if (previous.sourceWindow != next.sourceWindow) {
        return true;
    }
    adaptive_taskbar_morph::SpatialPalette prevPalette{
        .left = {previous.left.R, previous.left.G, previous.left.B},
        .center = {previous.center.R, previous.center.G, previous.center.B},
        .right = {previous.right.R, previous.right.G, previous.right.B},
    };
    adaptive_taskbar_morph::SpatialPalette nextPalette{
        .left = {next.left.R, next.left.G, next.left.B},
        .center = {next.center.R, next.center.G, next.center.B},
        .right = {next.right.R, next.right.G, next.right.B},
    };
    return adaptive_taskbar_morph::ShouldAcceptPaletteChange(
        prevPalette, nextPalette, profile);
}

winrt::Windows::UI::Color WithAlpha(winrt::Windows::UI::Color color,
                                    double opacity) {
    color.A = static_cast<BYTE>(
        std::clamp(opacity, 0.0, 1.0) * 255.0 + 0.5);
    return color;
}

constexpr winrt::Windows::UI::Color OpaqueColor(
    winrt::Windows::UI::Color color) {
    color.A = 0xFF;
    return color;
}

class MorphingGlassBrush
    : public wuxm::XamlCompositionBrushBaseT<MorphingGlassBrush> {
   public:
    MorphingGlassBrush(UIElement const& element,
                       float blurAmount,
                       winrt::Windows::UI::Color tint,
                       bool adaptive = false,
                       winrt::Windows::UI::Color initialAdaptiveColor = {},
                       bool opaque = false)
        : compositor(
              wuxh::ElementCompositionPreview::GetElementVisual(element)
                  .Compositor()),
          blurAmount(blurAmount),
          tint(tint),
          adaptive(adaptive),
          opaque(opaque) {
        auto initial = OpaqueColor(initialAdaptiveColor);
        adaptiveColors = {
            .left = initial,
            .center = initial,
            .right = initial,
        };
        displayedColors = adaptiveColors;
    }

    void SetAdaptiveColors(const AdaptiveColorTriplet& colors) {
        if (!adaptive || colors.generation < adaptiveColors.generation) {
            return;
        }
        auto next = colors;
        next.left = OpaqueColor(next.left);
        next.center = OpaqueColor(next.center);
        next.right = OpaqueColor(next.right);
        if (!leftStop) {
            adaptiveColors = next;
            displayedColors = next;
            return;
        }

        auto now = std::chrono::steady_clock::now();
        if (adaptiveAnimationRunning) {
            AdvanceAdaptiveAnimation(now);
        }
        auto from = displayedColors;
        adaptiveColors = next;
        RuntimeTrace(
            L"Adaptive UI target foreground=%p anchor=%p "
            L"generation=%llu stops="
            L"%02X%02X%02X/%02X%02X%02X/%02X%02X%02X",
            next.sourceWindow,
            next.anchorWindow,
            static_cast<unsigned long long>(next.generation),
            next.left.R, next.left.G, next.left.B,
            next.center.R, next.center.G, next.center.B,
            next.right.R, next.right.G, next.right.B);
        if (SameRgb(from.left, next.left) &&
            SameRgb(from.center, next.center) &&
            SameRgb(from.right, next.right)) {
            ApplyDisplayedColors(next);
            LogAdaptiveSettled(next);
            return;
        }

        int durationMs = GetEffectiveAnimationDurationMs(GetSettingsSnapshot());
        if (durationMs <= 0) {
            ApplyDisplayedColors(next);
            adaptiveAnimationRunning = false;
            StopAdaptiveTimer(false);
            LogAdaptiveSettled(next);
            return;
        }

        animationDurationMs = static_cast<double>(durationMs);
        animationFrom = from;
        animationStarted = now;
        adaptiveAnimationRunning = true;
        EnsureAdaptiveTimer();
        ApplyAdaptiveAnimationFrame(0.0);
        adaptiveAnimationTimer.Start();
    }

    void OnConnected() {
        if (CompositionBrush()) {
            return;
        }

        try {
            CompositionBrush(CreateEffectBrush());
            displayedColors = adaptiveColors;
        } catch (winrt::hresult_error const& error) {
            RuntimeTrace(
                L"Composition brush connect fallback hr=%08X "
                L"adaptive=%d opaque=%d message=%s",
                static_cast<unsigned>(error.code().value), adaptive, opaque,
                error.message().c_str());
            CompositionBrush(
                compositor.CreateColorBrush(opaque ? OpaqueColor(tint) : tint));
        } catch (...) {
            RuntimeTrace(
                L"Composition brush connect fallback unknown "
                L"adaptive=%d opaque=%d",
                adaptive, opaque);
            CompositionBrush(
                compositor.CreateColorBrush(opaque ? OpaqueColor(tint) : tint));
        }
    }

    void OnDisconnected() {
        auto brush = CompositionBrush();
        bool gradientIsCompositionBrush =
            brush && gradientBrush &&
            winrt::get_abi(brush) == winrt::get_abi(gradientBrush);
        if (brush) {
            brush.Close();
            CompositionBrush(nullptr);
        }
        if (gradientBrush) {
            if (!gradientIsCompositionBrush) {
                gradientBrush.Close();
            }
            gradientBrush = nullptr;
        }
        leftStop = nullptr;
        centerStop = nullptr;
        rightStop = nullptr;
        StopAdaptiveTimer(true);
        displayedColors = adaptiveColors;
        adaptiveAnimationRunning = false;
    }

   private:
    void EnsureAdaptiveTimer() {
        if (adaptiveAnimationTimer) {
            return;
        }
        adaptiveAnimationTimer = DispatcherTimer();
        adaptiveAnimationTimer.Interval(std::chrono::milliseconds(16));
        auto weak = get_weak();
        adaptiveAnimationTimerToken = adaptiveAnimationTimer.Tick(
            [weak](auto const&, auto const&) {
                if (auto self = weak.get()) {
                    self->AdvanceAdaptiveAnimation(
                        std::chrono::steady_clock::now());
                }
            });
        adaptiveAnimationTimerRegistered = true;
    }

    void StopAdaptiveTimer(bool release) {
        if (adaptiveAnimationTimer) {
            adaptiveAnimationTimer.Stop();
            if (release && adaptiveAnimationTimerRegistered) {
                adaptiveAnimationTimer.Tick(adaptiveAnimationTimerToken);
                adaptiveAnimationTimerRegistered = false;
            }
            if (release) {
                adaptiveAnimationTimer = nullptr;
            }
        }
    }

    void ApplyDisplayedColors(const AdaptiveColorTriplet& colors) {
        displayedColors = colors;
        if (!leftStop || !centerStop || !rightStop) {
            return;
        }
        leftStop.Color(colors.left);
        centerStop.Color(colors.center);
        rightStop.Color(colors.right);
    }

    void ApplyAdaptiveAnimationFrame(double easedProgress) {
        auto current = adaptiveColors;
        current.left = InterpolateAdaptiveColor(
            animationFrom.left, adaptiveColors.left, easedProgress);
        current.center = InterpolateAdaptiveColor(
            animationFrom.center, adaptiveColors.center, easedProgress);
        current.right = InterpolateAdaptiveColor(
            animationFrom.right, adaptiveColors.right, easedProgress);
        ApplyDisplayedColors(current);
    }

    void AdvanceAdaptiveAnimation(
        std::chrono::steady_clock::time_point now) {
        if (!adaptiveAnimationRunning) {
            StopAdaptiveTimer(false);
            return;
        }
        double duration = animationDurationMs > 0.0 ? animationDurationMs : 260.0;
        double elapsedMilliseconds =
            std::chrono::duration<double, std::milli>(
                now - animationStarted)
                .count();
        double linearProgress =
            std::clamp(elapsedMilliseconds / duration, 0.0, 1.0);
        ApplyAdaptiveAnimationFrame(
            SmoothstepAdaptiveProgress(linearProgress));
        if (linearProgress >= 1.0) {
            ApplyDisplayedColors(adaptiveColors);
            adaptiveAnimationRunning = false;
            StopAdaptiveTimer(false);
            LogAdaptiveSettled(adaptiveColors);
        }
    }

    void LogAdaptiveSettled(const AdaptiveColorTriplet& colors) {
        RuntimeTrace(
            L"Adaptive UI settled foreground=%p anchor=%p "
            L"generation=%llu stops="
            L"%02X%02X%02X/%02X%02X%02X/%02X%02X%02X",
            colors.sourceWindow,
            colors.anchorWindow,
            static_cast<unsigned long long>(colors.generation),
            colors.left.R, colors.left.G, colors.left.B,
            colors.center.R, colors.center.G, colors.center.B,
            colors.right.R, colors.right.G, colors.right.B);
    }

    wuc::CompositionBrush CreateEffectBrush() {
        if (opaque) {
            if (!adaptive) {
                return compositor.CreateColorBrush(OpaqueColor(tint));
            }
            gradientBrush = compositor.CreateLinearGradientBrush();
            gradientBrush.StartPoint({0.0f, 0.5f});
            gradientBrush.EndPoint({1.0f, 0.5f});
            leftStop =
                compositor.CreateColorGradientStop(0.0f, adaptiveColors.left);
            centerStop = compositor.CreateColorGradientStop(
                0.5f, adaptiveColors.center);
            rightStop =
                compositor.CreateColorGradientStop(1.0f, adaptiveColors.right);
            gradientBrush.ColorStops().Append(leftStop);
            gradientBrush.ColorStops().Append(centerStop);
            gradientBrush.ColorStops().Append(rightStop);
            return gradientBrush;
        }

        auto backdropBrush = compositor.CreateBackdropBrush();

        auto blurEffect = winrt::make_self<GaussianBlurEffect>();
        blurEffect->Source = wuc::CompositionEffectSourceParameter(L"backdrop");
        blurEffect->BlurAmount = blurAmount;
        blurEffect->Name(L"BlurEffect");

        auto floodEffect = winrt::make_self<FloodEffect>();
        floodEffect->Color = tint;
        floodEffect->Name(L"FloodEffect");

        auto compositeEffect = winrt::make_self<CompositeEffect>();
        compositeEffect->Mode = D2D1_COMPOSITE_MODE_SOURCE_OVER;
        compositeEffect->Sources.push_back(*blurEffect);

        if (adaptive) {
            gradientBrush = compositor.CreateLinearGradientBrush();
            gradientBrush.StartPoint({0.0f, 0.5f});
            gradientBrush.EndPoint({1.0f, 0.5f});
            leftStop =
                compositor.CreateColorGradientStop(0.0f, adaptiveColors.left);
            centerStop = compositor.CreateColorGradientStop(
                0.5f, adaptiveColors.center);
            rightStop =
                compositor.CreateColorGradientStop(1.0f, adaptiveColors.right);
            gradientBrush.ColorStops().Append(leftStop);
            gradientBrush.ColorStops().Append(centerStop);
            gradientBrush.ColorStops().Append(rightStop);
            compositeEffect->Sources.push_back(
                wuc::CompositionEffectSourceParameter(L"adaptiveGradient"));
        }

        compositeEffect->Sources.push_back(*floodEffect);

        auto factory = compositor.CreateEffectFactory(*compositeEffect);
        auto brush = factory.CreateBrush();
        brush.SetSourceParameter(L"backdrop", backdropBrush);
        if (adaptive) {
            brush.SetSourceParameter(L"adaptiveGradient", gradientBrush);
        }
        return brush;
    }

    wuc::Compositor compositor{nullptr};
    float blurAmount = 18.0f;
    winrt::Windows::UI::Color tint{};
    bool adaptive = false;
    bool opaque = false;
    AdaptiveColorTriplet adaptiveColors{};
    AdaptiveColorTriplet displayedColors{};
    AdaptiveColorTriplet animationFrom{};
    std::chrono::steady_clock::time_point animationStarted{};
    double animationDurationMs{260.0};
    bool adaptiveAnimationRunning = false;
    DispatcherTimer adaptiveAnimationTimer{nullptr};
    winrt::event_token adaptiveAnimationTimerToken{};
    bool adaptiveAnimationTimerRegistered = false;
    wuc::CompositionLinearGradientBrush gradientBrush{nullptr};
    wuc::CompositionColorGradientStop leftStop{nullptr};
    wuc::CompositionColorGradientStop centerStop{nullptr};
    wuc::CompositionColorGradientStop rightStop{nullptr};
};

struct CompositionGlassBrush {
    wuxm::Brush brush{nullptr};
    winrt::com_ptr<MorphingGlassBrush> controller;
};

CompositionGlassBrush MakeCompositionGlassBrush(
    UIElement const& element,
    winrt::Windows::UI::Color veilColor,
    double veilOpacity,
    int blurAmount,
    bool adaptive,
    winrt::Windows::UI::Color initialAdaptiveColor,
    bool opaque = false) {
    auto tint = opaque ? OpaqueColor(veilColor)
                       : WithAlpha(veilColor, veilOpacity);
    try {
        auto controller = winrt::make_self<MorphingGlassBrush>(
            element, static_cast<float>(blurAmount), tint, adaptive,
            initialAdaptiveColor, opaque);
        return {
            .brush = controller.as<wuxm::Brush>(),
            .controller = std::move(controller),
        };
    } catch (winrt::hresult_error const& error) {
        RuntimeTrace(
            L"Composition brush fallback hr=%08X adaptive=%d opaque=%d "
            L"message=%s",
            static_cast<unsigned>(error.code().value), adaptive, opaque,
            error.message().c_str());
        wuxm::SolidColorBrush fallback;
        fallback.Color(tint);
        return {.brush = fallback, .controller = nullptr};
    } catch (...) {
        RuntimeTrace(
            L"Composition brush fallback unknown adaptive=%d opaque=%d",
            adaptive, opaque);
        wuxm::SolidColorBrush fallback;
        fallback.Color(tint);
        return {.brush = fallback, .controller = nullptr};
    }
}

class FullBarGradientController
    : public std::enable_shared_from_this<FullBarGradientController> {
   public:
    FullBarGradientController(wuxm::GradientStop const& leftStop,
                              wuxm::GradientStop const& centerStop,
                              wuxm::GradientStop const& rightStop,
                              winrt::Windows::UI::Color initialColor)
        : leftStop(leftStop),
          centerStop(centerStop),
          rightStop(rightStop) {
        auto initial = OpaqueColor(initialColor);
        adaptiveColors = {
            .left = initial,
            .center = initial,
            .right = initial,
        };
        displayedColors = adaptiveColors;
    }

    void SetAdaptiveColors(const AdaptiveColorTriplet& colors) {
        if (colors.generation < adaptiveColors.generation) {
            return;
        }

        auto next = colors;
        next.left = OpaqueColor(next.left);
        next.center = OpaqueColor(next.center);
        next.right = OpaqueColor(next.right);

        auto now = std::chrono::steady_clock::now();
        if (adaptiveAnimationRunning) {
            AdvanceAdaptiveAnimation(now);
        }
        auto from = displayedColors;
        adaptiveColors = next;
        RuntimeTrace(
            L"Adaptive UI target foreground=%p anchor=%p "
            L"generation=%llu stops="
            L"%02X%02X%02X/%02X%02X%02X/%02X%02X%02X",
            next.sourceWindow,
            next.anchorWindow,
            static_cast<unsigned long long>(next.generation),
            next.left.R, next.left.G, next.left.B,
            next.center.R, next.center.G, next.center.B,
            next.right.R, next.right.G, next.right.B);
        if (SameRgb(from.left, next.left) &&
            SameRgb(from.center, next.center) &&
            SameRgb(from.right, next.right)) {
            ApplyDisplayedColors(next);
            LogAdaptiveSettled(next);
            return;
        }

        int durationMs = GetEffectiveAnimationDurationMs(GetSettingsSnapshot());
        if (durationMs <= 0) {
            ApplyDisplayedColors(next);
            adaptiveAnimationRunning = false;
            StopAdaptiveTimer();
            LogAdaptiveSettled(next);
            return;
        }

        animationDurationMs = static_cast<double>(durationMs);
        animationFrom = from;
        animationStarted = now;
        adaptiveAnimationRunning = true;
        EnsureAdaptiveTimer();
        ApplyAdaptiveAnimationFrame(0.0);
        adaptiveAnimationTimer.Start();
    }

    void SetOnFrameUpdated(
        std::function<void(const AdaptiveColorTriplet&)> callback) {
        onFrameUpdated = std::move(callback);
    }

   private:
    void EnsureAdaptiveTimer() {
        if (adaptiveAnimationTimer) {
            return;
        }

        adaptiveAnimationTimer = DispatcherTimer();
        adaptiveAnimationTimer.Interval(std::chrono::milliseconds(16));
        std::weak_ptr<FullBarGradientController> weak = shared_from_this();
        adaptiveAnimationTimerToken = adaptiveAnimationTimer.Tick(
            [weak](auto const&, auto const&) {
                if (auto self = weak.lock()) {
                    self->AdvanceAdaptiveAnimation(
                        std::chrono::steady_clock::now());
                }
            });
        adaptiveAnimationTimerRegistered = true;
    }

    void StopAdaptiveTimer() {
        if (adaptiveAnimationTimer) {
            adaptiveAnimationTimer.Stop();
        }
    }

    void ApplyDisplayedColors(const AdaptiveColorTriplet& colors) {
        displayedColors = colors;
        leftStop.Color(colors.left);
        centerStop.Color(colors.center);
        rightStop.Color(colors.right);
        if (onFrameUpdated) {
            onFrameUpdated(colors);
        }
    }

    void ApplyAdaptiveAnimationFrame(double easedProgress) {
        auto current = adaptiveColors;
        current.left = InterpolateAdaptiveColor(
            animationFrom.left, adaptiveColors.left, easedProgress);
        current.center = InterpolateAdaptiveColor(
            animationFrom.center, adaptiveColors.center, easedProgress);
        current.right = InterpolateAdaptiveColor(
            animationFrom.right, adaptiveColors.right, easedProgress);
        ApplyDisplayedColors(current);
    }

    void AdvanceAdaptiveAnimation(
        std::chrono::steady_clock::time_point now) {
        if (!adaptiveAnimationRunning) {
            StopAdaptiveTimer();
            return;
        }

        double duration = animationDurationMs > 0.0 ? animationDurationMs : 260.0;
        double elapsedMilliseconds =
            std::chrono::duration<double, std::milli>(
                now - animationStarted)
                .count();
        double linearProgress =
            std::clamp(elapsedMilliseconds / duration, 0.0, 1.0);
        ApplyAdaptiveAnimationFrame(
            SmoothstepAdaptiveProgress(linearProgress));
        if (linearProgress >= 1.0) {
            ApplyDisplayedColors(adaptiveColors);
            adaptiveAnimationRunning = false;
            StopAdaptiveTimer();
            LogAdaptiveSettled(adaptiveColors);
        }
    }

    void LogAdaptiveSettled(const AdaptiveColorTriplet& colors) {
        RuntimeTrace(
            L"Adaptive UI settled foreground=%p anchor=%p "
            L"generation=%llu stops="
            L"%02X%02X%02X/%02X%02X%02X/%02X%02X%02X",
            colors.sourceWindow,
            colors.anchorWindow,
            static_cast<unsigned long long>(colors.generation),
            colors.left.R, colors.left.G, colors.left.B,
            colors.center.R, colors.center.G, colors.center.B,
            colors.right.R, colors.right.G, colors.right.B);
    }

    wuxm::GradientStop leftStop{nullptr};
    wuxm::GradientStop centerStop{nullptr};
    wuxm::GradientStop rightStop{nullptr};
    AdaptiveColorTriplet adaptiveColors{};
    AdaptiveColorTriplet displayedColors{};
    AdaptiveColorTriplet animationFrom{};
    std::chrono::steady_clock::time_point animationStarted{};
    double animationDurationMs{260.0};
    bool adaptiveAnimationRunning = false;
    std::function<void(const AdaptiveColorTriplet&)> onFrameUpdated{nullptr};
    DispatcherTimer adaptiveAnimationTimer{nullptr};
    winrt::event_token adaptiveAnimationTimerToken{};
    bool adaptiveAnimationTimerRegistered = false;
};

struct FullBarBrush {
    wuxm::Brush brush{nullptr};
    std::shared_ptr<FullBarGradientController> controller;
};

FullBarBrush MakeFullBarBrush(winrt::Windows::UI::Color fallbackColor,
                             bool adaptive) {
    auto opaqueFallback = OpaqueColor(fallbackColor);
    if (!adaptive) {
        wuxm::SolidColorBrush brush;
        brush.Color(opaqueFallback);
        return {.brush = brush, .controller = nullptr};
    }

    wuxm::LinearGradientBrush brush;
    brush.StartPoint({0.0, 0.5});
    brush.EndPoint({1.0, 0.5});

    wuxm::GradientStop left;
    left.Color(opaqueFallback);
    left.Offset(0.0);
    brush.GradientStops().Append(left);

    wuxm::GradientStop center;
    center.Color(opaqueFallback);
    center.Offset(0.5);
    brush.GradientStops().Append(center);

    wuxm::GradientStop right;
    right.Color(opaqueFallback);
    right.Offset(1.0);
    brush.GradientStops().Append(right);

    auto controller = std::make_shared<FullBarGradientController>(
        left, center, right, opaqueFallback);
    return {.brush = brush, .controller = std::move(controller)};
}

bool IsWindowCloaked(HWND hWnd) {
    BOOL cloaked = FALSE;
    return SUCCEEDED(DwmGetWindowAttribute(hWnd, DWMWA_CLOAKED, &cloaked,
                                           sizeof(cloaked))) &&
           cloaked;
}

std::atomic<HWND> g_primaryTaskbarWindow = nullptr;
std::atomic<DWORD> g_primaryTaskbarThreadId = 0;

bool IsPrimaryTaskbar(HWND hWnd) {
    if (!hWnd || !IsWindow(hWnd)) {
        return false;
    }
    DWORD processId = 0;
    WCHAR className[32];
    return GetWindowThreadProcessId(hWnd, &processId) &&
           processId == GetCurrentProcessId() &&
           GetClassName(hWnd, className, ARRAYSIZE(className)) &&
           _wcsicmp(className, L"Shell_TrayWnd") == 0;
}

HWND FindPrimaryTaskbar() {
    HWND cached =
        g_primaryTaskbarWindow.load(std::memory_order_acquire);
    if (IsPrimaryTaskbar(cached)) {
        return cached;
    }

    HWND result = nullptr;
    EnumWindows(
        [](HWND hWnd, LPARAM param) -> BOOL {
            DWORD processId = 0;
            WCHAR className[32];
            if (GetWindowThreadProcessId(hWnd, &processId) &&
                processId == GetCurrentProcessId() &&
                GetClassName(hWnd, className, ARRAYSIZE(className)) &&
                _wcsicmp(className, L"Shell_TrayWnd") == 0) {
                *reinterpret_cast<HWND*>(param) = hWnd;
                return FALSE;
            }
            return TRUE;
        },
        reinterpret_cast<LPARAM>(&result));
    g_primaryTaskbarThreadId.store(
        result ? GetWindowThreadProcessId(result, nullptr) : 0,
        std::memory_order_release);
    g_primaryTaskbarWindow.store(result, std::memory_order_release);
    return result;
}

bool IsTaskbarWindow(HWND hWnd) {
    WCHAR className[64]{};
    return GetClassName(hWnd, className, ARRAYSIZE(className)) &&
           adaptive_taskbar_morph::IsAllowedTaskbarClassName(className);
}

bool IsAllowedTaskbarWindow(HWND hWnd) {
    if (!hWnd || !IsWindow(hWnd)) {
        return false;
    }

    DWORD processId = 0;
    WCHAR className[64]{};
    return GetWindowThreadProcessId(hWnd, &processId) &&
           processId == GetCurrentProcessId() &&
           GetClassName(hWnd, className, ARRAYSIZE(className)) &&
           adaptive_taskbar_morph::IsAllowedTaskbarClassName(className);
}

std::wstring GetWindowProcessName(HWND hWnd) {
    DWORD processId = 0;
    if (!GetWindowThreadProcessId(hWnd, &processId) || !processId) {
        return {};
    }

    HANDLE process =
        OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, FALSE, processId);
    if (!process) {
        return {};
    }

    WCHAR path[1024]{};
    DWORD pathLength = ARRAYSIZE(path);
    std::wstring processName;
    if (QueryFullProcessImageName(process, 0, path, &pathLength)) {
        const WCHAR* fileName = wcsrchr(path, L'\\');
        processName = fileName ? fileName + 1 : path;
    }
    CloseHandle(process);
    return processName;
}

bool ValidateWindowOperation(const wchar_t* operation,
                             HWND hWnd,
                             const wchar_t* value,
                             const wchar_t* caller,
                             const void* visual = nullptr) {
    DWORD processId = 0;
    GetWindowThreadProcessId(hWnd, &processId);
    WCHAR className[64]{};
    GetClassName(hWnd, className, ARRAYSIZE(className));
    WCHAR title[256]{};
    GetWindowText(hWnd, title, ARRAYSIZE(title));
    std::wstring processName = GetWindowProcessName(hWnd);
    bool primary =
        adaptive_taskbar_morph::TaskbarClassNameEquals(
            className, L"Shell_TrayWnd");
    bool secondary =
        adaptive_taskbar_morph::TaskbarClassNameEquals(
            className, L"Shell_SecondaryTrayWnd");
    bool expectedTaskbar = IsAllowedTaskbarWindow(hWnd);
    LONG_PTR style = hWnd ? GetWindowLongPtr(hWnd, GWL_STYLE) : 0;
    LONG_PTR extendedStyle =
        hWnd ? GetWindowLongPtr(hWnd, GWL_EXSTYLE) : 0;

    RuntimeTrace(
        L"[TaskbarMorph] Operation=%s HWND=%p PID=%lu Process=%s "
        L"Class=%s Title=%s IsZoomed=%d Style=0x%llX "
        L"ExtendedStyle=0x%llX Shell_TrayWnd=%d "
        L"Shell_SecondaryTrayWnd=%d ExpectedTaskbar=%d Visual=%p "
        L"Value=%s Caller=%s",
        operation ? operation : L"", hWnd, processId,
        processName.empty() ? L"" : processName.c_str(), className, title,
        hWnd ? IsZoomed(hWnd) : FALSE,
        static_cast<unsigned long long>(style),
        static_cast<unsigned long long>(extendedStyle), primary, secondary,
        expectedTaskbar, visual, value ? value : L"",
        caller ? caller : L"");

    if (!expectedTaskbar) {
        Wh_Log(
            L"[TaskbarMorph] BLOCKED Operation=%s HWND=%p PID=%lu "
            L"Process=%s Class=%s ExpectedTaskbar=false Caller=%s",
            operation ? operation : L"", hWnd, processId,
            processName.empty() ? L"" : processName.c_str(), className,
            caller ? caller : L"");
    }
    return expectedTaskbar;
}

HWND GetTaskbarForMonitor(HMONITOR monitor) {
    HWND primary = FindPrimaryTaskbar();
    if (!primary) {
        return nullptr;
    }

    if (reinterpret_cast<HMONITOR>(GetProp(primary, L"TaskbarMonitor")) ==
        monitor) {
        return primary;
    }

    struct Params {
        HMONITOR monitor;
        HWND result;
    } params{monitor, nullptr};

    DWORD threadId = GetWindowThreadProcessId(primary, nullptr);
    EnumThreadWindows(
        threadId,
        [](HWND hWnd, LPARAM param) -> BOOL {
            auto* params = reinterpret_cast<Params*>(param);
            WCHAR className[32];
            if (GetClassName(hWnd, className, ARRAYSIZE(className)) &&
                _wcsicmp(className, L"Shell_SecondaryTrayWnd") == 0 &&
                reinterpret_cast<HMONITOR>(
                    GetProp(hWnd, L"TaskbarMonitor")) == params->monitor) {
                params->result = hWnd;
                return FALSE;
            }
            return TRUE;
        },
        reinterpret_cast<LPARAM>(&params));
    return params.result;
}

std::wstring GetWindowAppId(HWND hWnd) {
    constexpr winrt::guid CLSID_StartMenuCacheAndAppResolver{
        0x660b90c8,
        0x73a9,
        0x4b58,
        {0x8c, 0xae, 0x35, 0x5b, 0x7f, 0x55, 0x34, 0x1b}};
    constexpr winrt::guid IID_IAppResolver_8{
        0xde25675a,
        0x72de,
        0x44b4,
        {0x93, 0x73, 0x05, 0x17, 0x04, 0x50, 0xc1, 0x40}};

    struct IAppResolver_8 : IUnknown {
        virtual HRESULT STDMETHODCALLTYPE GetAppIDForShortcut() = 0;
        virtual HRESULT STDMETHODCALLTYPE GetAppIDForShortcutObject() = 0;
        virtual HRESULT STDMETHODCALLTYPE GetAppIDForWindow(
            HWND, WCHAR**, void*, void*, void*) = 0;
        virtual HRESULT STDMETHODCALLTYPE GetAppIDForProcess(
            DWORD, WCHAR**, void*, void*, void*) = 0;
    };

    CO_MTA_USAGE_COOKIE cookie;
    bool mtaUsage = SUCCEEDED(CoIncrementMTAUsage(&cookie));
    std::wstring result;
    winrt::com_ptr<IAppResolver_8> resolver;
    if (SUCCEEDED(CoCreateInstance(
            CLSID_StartMenuCacheAndAppResolver, nullptr,
            CLSCTX_INPROC_SERVER | CLSCTX_INPROC_HANDLER, IID_IAppResolver_8,
            resolver.put_void()))) {
        WCHAR* appId = nullptr;
        if (SUCCEEDED(resolver->GetAppIDForWindow(hWnd, &appId, nullptr,
                                                  nullptr, nullptr)) &&
            appId) {
            result = appId;
            CoTaskMemFree(appId);
        }
    }
    resolver = nullptr;
    if (mtaUsage) {
        CoDecrementMTAUsage(cookie);
    }
    return result;
}

bool IsWindowExcluded(HWND hWnd, const Settings& settings) {
    if (settings.excludedPrograms.empty()) {
        return false;
    }

    DWORD processId = 0;
    GetWindowThreadProcessId(hWnd, &processId);
    HANDLE process =
        OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, FALSE, processId);
    std::wstring path;
    if (process) {
        WCHAR buffer[MAX_PATH];
        DWORD size = ARRAYSIZE(buffer);
        if (QueryFullProcessImageName(process, 0, buffer, &size)) {
            path.assign(buffer, size);
        }
        CloseHandle(process);
    }

    path = Uppercase(std::move(path));
    if (!path.empty() && settings.excludedPrograms.contains(path)) {
        return true;
    }
    size_t slash = path.find_last_of(L'\\');
    if (slash != std::wstring::npos &&
        settings.excludedPrograms.contains(path.substr(slash + 1))) {
        return true;
    }

    std::wstring appId = Uppercase(GetWindowAppId(hWnd));
    return !appId.empty() && settings.excludedPrograms.contains(appId);
}

bool IsWindowExcluded(HWND hWnd) {
    return IsWindowExcluded(hWnd, GetSettingsSnapshot());
}

bool IsWindowCandidate(HWND hWnd, const Settings& settings) {
    HWND primaryTaskbar = FindPrimaryTaskbar();
    DWORD taskbarThread = primaryTaskbar
                              ? g_primaryTaskbarThreadId.load(
                                    std::memory_order_acquire)
                              : 0;
    if (primaryTaskbar && !taskbarThread) {
        taskbarThread = GetWindowThreadProcessId(primaryTaskbar, nullptr);
        g_primaryTaskbarThreadId.store(
            taskbarThread, std::memory_order_release);
    }
    DWORD processId = 0;
    DWORD threadId = GetWindowThreadProcessId(hWnd, &processId);
    if (threadId == taskbarThread ||
        !IsWindowVisible(hWnd) || IsWindowCloaked(hWnd) || IsIconic(hWnd) ||
        hWnd == GetShellWindow() || GetProp(hWnd, L"DesktopWindow")) {
        return false;
    }

    LONG_PTR exStyle = GetWindowLongPtrW(hWnd, GWL_EXSTYLE);
    if ((exStyle & WS_EX_NOACTIVATE) || (exStyle & WS_EX_TOOLWINDOW)) {
        return false;
    }

    DWORD taskbarProcessId = 0;
    if (primaryTaskbar) {
        GetWindowThreadProcessId(primaryTaskbar, &taskbarProcessId);
    }
    WCHAR className[64]{};
    if (GetClassNameW(hWnd, className, ARRAYSIZE(className))) {
        if (taskbarProcessId && processId == taskbarProcessId) {
            // Windows belonging to the explorer.exe process are shell UI (taskbars,
            // thumbnail popups, flyouts, jump lists), EXCEPT real file manager folder windows.
            if (_wcsicmp(className, L"CabinetWClass") != 0 &&
                _wcsicmp(className, L"ExploreWClass") != 0) {
                return false;
            }
        }
        if (_wcsicmp(className, L"LivePreview") == 0 ||
            _wcsicmp(className, L"TaskListThumbnailWnd") == 0 ||
            _wcsicmp(className, L"TaskListOverlayWnd") == 0) {
            return false;
        }
    }

    HWND parent = GetAncestor(hWnd, GA_PARENT);
    if (parent && parent != GetDesktopWindow()) {
        return false;
    }

    return !IsWindowExcluded(hWnd, settings);
}

bool IsWindowCandidate(HWND hWnd) {
    return IsWindowCandidate(hWnd, GetSettingsSnapshot());
}

bool IsWindowFullscreen(HWND hWnd, HMONITOR monitor) {
    if (!monitor) {
        return false;
    }
    MONITORINFO monitorInfo{};
    monitorInfo.cbSize = sizeof(monitorInfo);
    RECT bounds{};
    return GetMonitorInfo(monitor, &monitorInfo) &&
           SUCCEEDED(DwmGetWindowAttribute(hWnd, DWMWA_EXTENDED_FRAME_BOUNDS,
                                           &bounds, sizeof(bounds))) &&
           EqualRect(&bounds, &monitorInfo.rcMonitor);
}

std::optional<bool> GetWindowTrackingState(
    HWND hWnd,
    HMONITOR monitor,
    const Settings& settings) {
    if (!monitor || !IsWindowCandidate(hWnd, settings)) {
        return std::nullopt;
    }
    WINDOWPLACEMENT placement{};
    placement.length = sizeof(placement);
    if (GetWindowPlacement(hWnd, &placement) &&
        placement.showCmd == SW_SHOWMAXIMIZED) {
        return true;
    }
    if (!IsWindowFullscreen(hWnd, monitor)) {
        return false;
    }
    return settings.treatFullscreenAsMaximized
               ? std::optional<bool>(true)
               : std::nullopt;
}

bool IsWindowMaximized(HWND hWnd,
                       HMONITOR monitor,
                       const Settings& settings) {
    auto trackingState = GetWindowTrackingState(hWnd, monitor, settings);
    return trackingState && *trackingState;
}

bool IsWindowMaximized(HWND hWnd, HMONITOR monitor) {
    return IsWindowMaximized(hWnd, monitor, GetSettingsSnapshot());
}

class MonitorState {
   public:
    struct Change {
        HMONITOR monitor;
        adaptive_taskbar_morph::Scene scene;
    };

    struct SampleTarget {
        HMONITOR monitor;
        HWND window;
        HWND anchorWindow;
    };

    std::vector<Change> Update(HWND hWnd,
                               bool tracked,
                               bool maximized,
                               HMONITOR monitor) {
        std::lock_guard lock(m_mutex);
        std::unordered_set<HMONITOR> affected;
        std::unordered_map<HMONITOR, adaptive_taskbar_morph::Scene> before;
        auto remember = [&](HMONITOR affectedMonitor) {
            if (affectedMonitor && affected.insert(affectedMonitor).second) {
                before[affectedMonitor] = SceneLocked(affectedMonitor);
            }
        };

        auto oldIt = m_windows.find(hWnd);
        if (oldIt != m_windows.end()) {
            remember(oldIt->second.monitor);
            RemoveWindowLocked(hWnd, oldIt->second);
            m_windows.erase(oldIt);
        }

        if (tracked && monitor) {
            remember(monitor);
            WindowRecord record{monitor, maximized};
            m_windows[hWnd] = record;
            auto& monitorWindows = m_perMonitor[monitor];
            monitorWindows.all.insert(hWnd);
            if (maximized) {
                monitorWindows.maximized.insert(hWnd);
            }
            if (GetForegroundWindow() == hWnd) {
                m_recentWindow[monitor] = hWnd;
            }
        }

        std::vector<Change> changes;
        changes.reserve(affected.size());
        for (HMONITOR affectedMonitor : affected) {
            auto after = SceneLocked(affectedMonitor);
            if (before[affectedMonitor] != after) {
                changes.push_back({affectedMonitor, after});
            }
        }
        return changes;
    }

    std::vector<Change> Remove(HWND hWnd) {
        return Update(hWnd, false, false, nullptr);
    }

    bool HasMaximized(HMONITOR monitor) {
        std::lock_guard lock(m_mutex);
        auto it = m_perMonitor.find(monitor);
        return it != m_perMonitor.end() && !it->second.maximized.empty();
    }

    adaptive_taskbar_morph::Scene GetScene(HMONITOR monitor) {
        std::lock_guard lock(m_mutex);
        return SceneLocked(monitor);
    }

    bool IsTracked(HWND hWnd) {
        std::lock_guard lock(m_mutex);
        return m_windows.contains(hWnd);
    }

    void MarkForeground(HWND hWnd) {
        std::lock_guard lock(m_mutex);
        auto it = m_windows.find(hWnd);
        if (it != m_windows.end()) {
            m_recentWindow[it->second.monitor] = hWnd;
        }
    }

    std::optional<SampleTarget> GetSampleTarget(
        HWND foregroundWindow,
        HMONITOR monitor,
        adaptive_taskbar_morph::Scene scene = adaptive_taskbar_morph::Scene::Windowed) {
        std::lock_guard lock(m_mutex);
        auto it = m_perMonitor.find(monitor);
        if (it == m_perMonitor.end() || it->second.all.empty()) {
            return std::nullopt;
        }

        const auto& candidateSet =
            (scene == adaptive_taskbar_morph::Scene::Maximized &&
             !it->second.maximized.empty())
                ? it->second.maximized
                : it->second.all;
        if (candidateSet.empty()) {
            return std::nullopt;
        }

        HWND anchorWindow = nullptr;
        auto recentIt = m_recentWindow.find(monitor);
        if (recentIt != m_recentWindow.end() &&
            candidateSet.contains(recentIt->second) &&
            IsWindow(recentIt->second)) {
            anchorWindow = recentIt->second;
        }

        if (!anchorWindow) {
            for (HWND zOrderWindow = GetTopWindow(nullptr); zOrderWindow;
                 zOrderWindow = GetWindow(zOrderWindow, GW_HWNDNEXT)) {
                if (candidateSet.contains(zOrderWindow)) {
                    anchorWindow = zOrderWindow;
                    break;
                }
            }
        }
        if (!anchorWindow) {
            anchorWindow = *candidateSet.begin();
        }
        if (anchorWindow) {
            m_recentWindow[monitor] = anchorWindow;
        }

        HWND targetWindow =
            (foregroundWindow && candidateSet.contains(foregroundWindow))
                ? foregroundWindow
                : anchorWindow;
        if (targetWindow == foregroundWindow) {
            m_recentWindow[monitor] = foregroundWindow;
        }
        return SampleTarget{monitor, targetWindow, anchorWindow};
    }

    bool HasVisibleTrackedWindow() {
        std::lock_guard lock(m_mutex);
        for (const auto& [window, record] : m_windows) {
            (void)record;
            if (IsWindow(window) && IsWindowVisible(window) &&
                !IsIconic(window) && !IsWindowCloaked(window)) {
                return true;
            }
        }
        return false;
    }

    void Clear() {
        std::lock_guard lock(m_mutex);
        m_windows.clear();
        m_perMonitor.clear();
        m_recentWindow.clear();
    }

   private:
    struct WindowRecord {
        HMONITOR monitor;
        bool maximized;
    };

    struct MonitorWindows {
        std::unordered_set<HWND> all;
        std::unordered_set<HWND> maximized;
    };

    adaptive_taskbar_morph::Scene SceneLocked(HMONITOR monitor) const {
        auto it = m_perMonitor.find(monitor);
        bool hasWindowed =
            it != m_perMonitor.end() && !it->second.all.empty();
        bool hasMaximized =
            it != m_perMonitor.end() && !it->second.maximized.empty();
        return adaptive_taskbar_morph::ResolveScene(
            hasWindowed, hasMaximized, false);
    }

    void RemoveWindowLocked(HWND hWnd, const WindowRecord& record) {
        auto monitorIt = m_perMonitor.find(record.monitor);
        if (monitorIt != m_perMonitor.end()) {
            monitorIt->second.all.erase(hWnd);
            monitorIt->second.maximized.erase(hWnd);
            if (monitorIt->second.all.empty()) {
                m_perMonitor.erase(monitorIt);
            }
        }
        if (m_recentWindow[record.monitor] == hWnd) {
            ChooseFallbackLocked(record.monitor);
        }
    }

    void ChooseFallbackLocked(HMONITOR monitor) {
        auto it = m_perMonitor.find(monitor);
        if (it == m_perMonitor.end() || it->second.all.empty()) {
            m_recentWindow.erase(monitor);
        } else {
            m_recentWindow[monitor] = *it->second.all.begin();
        }
    }

    std::mutex m_mutex;
    std::unordered_map<HWND, WindowRecord> m_windows;
    std::unordered_map<HMONITOR, MonitorWindows> m_perMonitor;
    std::unordered_map<HMONITOR, HWND> m_recentWindow;
};

MonitorState g_monitorState;
constexpr unsigned kSpecialViewMultitasking = 1u << 0;
constexpr unsigned kSpecialViewPeek = 1u << 1;
constexpr unsigned kSpecialViewDesktop = 1u << 2;
std::atomic<unsigned> g_specialViewReasons = 0;

bool IsSpecialViewActive() {
    return g_specialViewReasons.load(std::memory_order_acquire) != 0;
}

adaptive_taskbar_morph::SceneMode GetSceneModeSetting(
    const Settings& settings,
    adaptive_taskbar_morph::Scene scene) {
    using adaptive_taskbar_morph::Scene;
    switch (scene) {
        case Scene::Desktop:
            return settings.desktopMode;
        case Scene::Windowed:
            return settings.windowedMode;
        case Scene::Maximized:
            return settings.maximizedMode;
    }
    return adaptive_taskbar_morph::SceneMode::UsePreset;
}

adaptive_taskbar_morph::Scene GetEffectiveScene(HMONITOR monitor) {
    if (IsSpecialViewActive()) {
        return adaptive_taskbar_morph::Scene::Desktop;
    }
    return g_monitorState.GetScene(monitor);
}

adaptive_taskbar_morph::VisualMode GetVisualMode(
    HMONITOR monitor,
    const Settings& settings) {
    auto scene = GetEffectiveScene(monitor);
    return adaptive_taskbar_morph::ResolveVisualMode(
        settings.preset, scene, GetSceneModeSetting(settings, scene));
}

bool UsesAdaptiveFullBar(HMONITOR monitor, const Settings& settings) {
    return settings.adaptiveColor &&
           GetVisualMode(monitor, settings) ==
               adaptive_taskbar_morph::VisualMode::FullBar;
}

struct TaskbarVisualState {
    HMONITOR monitor = nullptr;
    HWND taskbarWnd = nullptr;
    winrt::weak_ref<wuxc::Grid> rootGrid;
    winrt::weak_ref<wuxc::Panel> trayGrid;
    winrt::weak_ref<FrameworkElement> taskbarRepeater;
    winrt::weak_ref<wuxc::Border> desktopPill;
    winrt::weak_ref<wuxc::Canvas> trayPillLayer;
    winrt::weak_ref<wuxc::Border> trayPill;
    winrt::weak_ref<wuxc::Control> fullBackgroundControl;
    winrt::weak_ref<wuxs::Rectangle> fullBackground;
    wuxs::Rectangle customFullBackground{nullptr};
    winrt::weak_ref<wuxc::Grid> fullBackgroundParent;
    winrt::weak_ref<wuxs::Rectangle> fullBackgroundStroke;
    CapturedDependencyProperty rootBackgroundProperty;
    CapturedDependencyProperty rootBorderBrushProperty;
    CapturedDependencyProperty rootBorderThicknessProperty;
    CapturedDependencyProperty rootMarginProperty;
    CapturedDependencyProperty rootCornerRadiusProperty;
    CapturedDependencyProperty trayBackgroundProperty;
    CapturedDependencyProperty trayBorderBrushProperty;
    CapturedDependencyProperty trayBorderThicknessProperty;
    CapturedDependencyProperty trayMarginProperty;
    CapturedDependencyProperty trayCornerRadiusProperty;
    CapturedDependencyProperty fullControlMarginProperty;
    CapturedDependencyProperty fullControlCornerRadiusProperty;
    CapturedDependencyProperty fullOpacityProperty;
    CapturedDependencyProperty fullMarginProperty;
    CapturedDependencyProperty fullRadiusXProperty;
    CapturedDependencyProperty fullRadiusYProperty;
    CapturedDependencyProperty fullParentBackgroundProperty;
    CapturedDependencyProperty fullParentMarginProperty;
    CapturedDependencyProperty fullStrokeOpacityProperty;
    std::vector<CapturedDependencyProperty*> capturedProperties;
    double originalFullOpacity = 1;
    wuxm::Brush rootBrush{nullptr};
    wuxm::Brush rootBorderBrush{nullptr};
    wuxm::Brush trayBrush{nullptr};
    wuxm::Brush trayBorderBrush{nullptr};
    wuxm::Brush fullBrush{nullptr};
    winrt::com_ptr<MorphingGlassBrush> rootBrushController;
    winrt::com_ptr<MorphingGlassBrush> trayBrushController;
    std::shared_ptr<FullBarGradientController> fullBrushController;
    std::optional<bool> configuredFullBrushAdaptive;
    wuxa::Storyboard storyboard{nullptr};
    wuxa::Storyboard desktopGeometryStoryboard{nullptr};
    wuxm::TranslateTransform desktopPillTransform{nullptr};
    winrt::event_token desktopLayoutUpdatedToken{};
    winrt::event_token desktopElementPreparedToken{};
    winrt::event_token desktopElementClearingToken{};
    winrt::event_token trayLayoutUpdatedToken{};
    std::unordered_map<void*, winrt::weak_ref<FrameworkElement>>
        desktopActiveElements;
    double desktopPillLeft = 0;
    double desktopPillWidth = 0;
    int desktopVisibleItemCount = -1;
    bool desktopLayoutUpdatedRegistered = false;
    bool desktopElementPreparedRegistered = false;
    bool desktopElementClearingRegistered = false;
    bool desktopGeometryUpdatePending = false;
    bool desktopPillGeometryValid = false;
    double trayPillLeft = 0;
    double trayPillWidth = 0;
    double trayPillHeight = 0;
    bool trayLayoutUpdatedRegistered = false;
    bool trayGeometryUpdatePending = false;
    bool trayPillGeometryValid = false;
    bool nativeFallbackActive = false;
    adaptive_taskbar_morph::VisualMode appliedMode =
        adaptive_taskbar_morph::VisualMode::Capsules;
    ForegroundTargetRegistry foregroundRegistry;
    adaptive_taskbar_morph::ContrastController contrastController;
    wuxm::SolidColorBrush lightForegroundBrush{nullptr};
    wuxm::SolidColorBrush darkForegroundBrush{nullptr};
    std::optional<adaptive_taskbar_morph::SpatialPalette> lastAdaptivePalette;
    wuxs::Rectangle customTopLine{nullptr};
    wuxs::Rectangle customTopGlow{nullptr};
    wuxm::LinearGradientBrush topLineBrush{nullptr};
    wuxm::LinearGradientBrush topGlowBrush{nullptr};
    wuxm::SolidColorBrush topNeutralBrush{nullptr};
};

bool RestoreCapturedProperties(
    const std::shared_ptr<TaskbarVisualState>& state) {
    bool restored = true;
    if (!state->foregroundRegistry.RestoreAll()) {
        restored = false;
        RuntimeTrace(L"Foreground property restore failed");
    }
    state->contrastController.Reset();
    for (auto it = state->capturedProperties.rbegin();
         it != state->capturedProperties.rend(); ++it) {
        bool wasOwned = (*it)->IsOwned();
        if (!(*it)->Restore()) {
            restored = false;
            RuntimeTrace(L"Property restore failed property=%s", (*it)->Name());
        } else if (wasOwned) {
            RuntimeTrace(L"Property restore verified property=%s",
                         (*it)->Name());
        }
    }
    return restored;
}

inline void ApplyContrastDecision(
    const std::shared_ptr<TaskbarVisualState>& state,
    const adaptive_taskbar_morph::ForegroundDecision& decision) {
    if (!state) return;
    if (decision.ownership == adaptive_taskbar_morph::ForegroundOwnership::DoNotOwn) {
        state->foregroundRegistry.RestoreAll();
        RuntimeTrace(L"Foreground decision: DoNotOwn (restored)");
    } else if (decision.ownership == adaptive_taskbar_morph::ForegroundOwnership::OwnLight) {
        if (!state->lightForegroundBrush) {
            state->lightForegroundBrush = wuxm::SolidColorBrush(
                winrt::Windows::UI::Color{255, 255, 255, 255});
        }
        state->foregroundRegistry.Apply(state->lightForegroundBrush);
        RuntimeTrace(L"Foreground decision: OwnLight contrast=%.2f targets=%zu",
                     decision.worstStopContrast, state->foregroundRegistry.TargetCount());
    } else if (decision.ownership == adaptive_taskbar_morph::ForegroundOwnership::OwnDark) {
        if (!state->darkForegroundBrush) {
            state->darkForegroundBrush = wuxm::SolidColorBrush(
                winrt::Windows::UI::Color{255, 16, 18, 24});
        }
        state->foregroundRegistry.Apply(state->darkForegroundBrush);
        RuntimeTrace(L"Foreground decision: OwnDark contrast=%.2f targets=%zu",
                     decision.worstStopContrast, state->foregroundRegistry.TargetCount());
    }
}

bool CaptureTaskbarProperty(
    const std::shared_ptr<TaskbarVisualState>& state,
    CapturedDependencyProperty& captured,
    DependencyObject const& target,
    DependencyProperty const& property,
    const wchar_t* propertyName) {
    if (!captured.Capture(target, property, propertyName)) {
        RuntimeTrace(L"Property capture unsupported property=%s", propertyName);
        return false;
    }
    state->capturedProperties.push_back(&captured);
    RuntimeTrace(L"Property captured property=%s local=%d", propertyName,
                 captured.HadLocalValue());
    return true;
}

bool CaptureTaskbarProperties(
    const std::shared_ptr<TaskbarVisualState>& state,
    wuxc::Grid const& root,
    wuxc::Panel const& tray,
    wuxc::Control const& fullControl,
    wuxs::Rectangle const& full,
    wuxc::Grid const& fullParent,
    wuxs::Rectangle const& fullStroke) {
    auto capture = [&](CapturedDependencyProperty& captured,
                       DependencyObject const& target,
                       DependencyProperty const& property,
                       const wchar_t* name) {
        return CaptureTaskbarProperty(state, captured, target, property, name);
    };

    DependencyProperty trayBorderBrushProperty{nullptr};
    DependencyProperty trayBorderThicknessProperty{nullptr};
    DependencyProperty trayCornerRadiusProperty{nullptr};
    if (tray.try_as<wuxc::Grid>()) {
        trayBorderBrushProperty = wuxc::Grid::BorderBrushProperty();
        trayBorderThicknessProperty = wuxc::Grid::BorderThicknessProperty();
        trayCornerRadiusProperty = wuxc::Grid::CornerRadiusProperty();
    } else if (tray.try_as<wuxc::StackPanel>()) {
        trayBorderBrushProperty = wuxc::StackPanel::BorderBrushProperty();
        trayBorderThicknessProperty = wuxc::StackPanel::BorderThicknessProperty();
        trayCornerRadiusProperty = wuxc::StackPanel::CornerRadiusProperty();
    }

    if (!trayBorderBrushProperty || !trayBorderThicknessProperty ||
        !trayCornerRadiusProperty) {
        RuntimeTrace(
            L"CaptureTaskbarProperties failed: unsupported tray container type");
        state->capturedProperties.clear();
        return false;
    }

    if (!capture(state->rootBackgroundProperty, root,
                 wuxc::Panel::BackgroundProperty(), L"RootGrid.Background") ||
        !capture(state->rootBorderBrushProperty, root,
                 wuxc::Grid::BorderBrushProperty(), L"RootGrid.BorderBrush") ||
        !capture(state->rootBorderThicknessProperty, root,
                 wuxc::Grid::BorderThicknessProperty(),
                 L"RootGrid.BorderThickness") ||
        !capture(state->rootMarginProperty, root,
                 FrameworkElement::MarginProperty(),
                 L"RootGrid.Margin") ||
        !capture(state->rootCornerRadiusProperty, root,
                 wuxc::Grid::CornerRadiusProperty(),
                 L"RootGrid.CornerRadius") ||
        !capture(state->trayBackgroundProperty, tray,
                 wuxc::Panel::BackgroundProperty(),
                 L"SystemTrayFrameGrid.Background") ||
        !capture(state->trayBorderBrushProperty, tray,
                 trayBorderBrushProperty,
                 L"SystemTrayFrameGrid.BorderBrush") ||
        !capture(state->trayBorderThicknessProperty, tray,
                 trayBorderThicknessProperty,
                 L"SystemTrayFrameGrid.BorderThickness") ||
        !capture(state->trayMarginProperty, tray,
                 FrameworkElement::MarginProperty(),
                 L"SystemTrayFrameGrid.Margin") ||
        !capture(state->trayCornerRadiusProperty, tray,
                 trayCornerRadiusProperty,
                 L"SystemTrayFrameGrid.CornerRadius")) {
        state->capturedProperties.clear();
        return false;
    }

    if (fullControl &&
        (!capture(state->fullControlMarginProperty, fullControl,
                  FrameworkElement::MarginProperty(),
                  L"BackgroundControl.Margin") ||
         !capture(state->fullControlCornerRadiusProperty, fullControl,
                  wuxc::Control::CornerRadiusProperty(),
                  L"BackgroundControl.CornerRadius"))) {
        state->capturedProperties.clear();
        return false;
    }

    if (full &&
        (!capture(state->fullOpacityProperty, full, UIElement::OpacityProperty(),
                  L"BackgroundFill.Opacity") ||
         !capture(state->fullMarginProperty, full,
                  FrameworkElement::MarginProperty(),
                  L"BackgroundFill.Margin") ||
         !capture(state->fullRadiusXProperty, full,
                  wuxs::Rectangle::RadiusXProperty(),
                  L"BackgroundFill.RadiusX") ||
         !capture(state->fullRadiusYProperty, full,
                  wuxs::Rectangle::RadiusYProperty(),
                  L"BackgroundFill.RadiusY"))) {
        state->capturedProperties.clear();
        return false;
    }

    if (fullParent &&
        (!capture(state->fullParentBackgroundProperty, fullParent,
                  wuxc::Panel::BackgroundProperty(),
                  L"BackgroundFill.Parent.Background") ||
         !capture(state->fullParentMarginProperty, fullParent,
                  FrameworkElement::MarginProperty(),
                  L"BackgroundFill.Parent.Margin"))) {
        state->capturedProperties.clear();
        return false;
    }

    if (fullStroke &&
        !capture(state->fullStrokeOpacityProperty, fullStroke,
                 UIElement::OpacityProperty(), L"BackgroundStroke.Opacity")) {
        state->capturedProperties.clear();
        return false;
    }

    return true;
}

bool ApplyCapturedValue(const std::shared_ptr<TaskbarVisualState>& state,
                        CapturedDependencyProperty& captured,
                        wf::IInspectable const& value) {
    if (captured.ApplyValue(value)) {
        return true;
    }
    RuntimeTrace(L"Property apply failed property=%s; rolling back",
                 captured.Name());
    RestoreCapturedProperties(state);
    return false;
}

template <typename T>
bool ApplyCapturedBoxed(const std::shared_ptr<TaskbarVisualState>& state,
                        CapturedDependencyProperty& captured,
                        T const& value) {
    if (captured.ApplyBoxed(value)) {
        return true;
    }
    RuntimeTrace(L"Property apply failed property=%s; rolling back",
                 captured.Name());
    RestoreCapturedProperties(state);
    return false;
}

bool ClearCapturedValue(const std::shared_ptr<TaskbarVisualState>& state,
                        CapturedDependencyProperty& captured) {
    if (captured.ApplyClear()) {
        return true;
    }
    RuntimeTrace(L"Property clear failed property=%s; rolling back",
                 captured.Name());
    RestoreCapturedProperties(state);
    return false;
}

std::mutex g_visualsMutex;
std::vector<std::shared_ptr<TaskbarVisualState>> g_visuals;

bool EnsureAllowedTaskbarTarget(
    const std::shared_ptr<TaskbarVisualState>& state,
    const wchar_t* operation,
    const wchar_t* value,
    const wchar_t* caller,
    const void* visual = nullptr) {
    if (!state) {
        return false;
    }
    if (!IsAllowedTaskbarWindow(state->taskbarWnd)) {
        HWND refreshed = GetTaskbarForMonitor(state->monitor);
        if (IsAllowedTaskbarWindow(refreshed)) {
            RuntimeTrace(
                L"[TaskbarMorph] RefreshedTaskbarHWND Old=%p New=%p "
                L"Monitor=%p Caller=%s",
                state->taskbarWnd, refreshed, state->monitor,
                caller ? caller : L"");
            state->taskbarWnd = refreshed;
        }
    }
    return ValidateWindowOperation(operation, state->taskbarWnd, value,
                                   caller, visual);
}

struct CompositionCaptureBuffer {
    HDC memoryDc = CreateCompatibleDC(nullptr);
    HBITMAP bitmap = nullptr;
    HGDIOBJ originalBitmap = nullptr;
    void* bits = nullptr;
    int width = 0;
    int height = 0;

    bool Ensure(int requestedWidth, int requestedHeight) {
        if (bitmap && width == requestedWidth &&
            height == requestedHeight) {
            return true;
        }
        if (bitmap) {
            SelectObject(memoryDc, originalBitmap);
            DeleteObject(bitmap);
            bitmap = nullptr;
            bits = nullptr;
        }
        if (!memoryDc) {
            return false;
        }
        BITMAPINFO bitmapInfo{};
        bitmapInfo.bmiHeader.biSize = sizeof(bitmapInfo.bmiHeader);
        bitmapInfo.bmiHeader.biWidth = requestedWidth;
        bitmapInfo.bmiHeader.biHeight = -requestedHeight;
        bitmapInfo.bmiHeader.biPlanes = 1;
        bitmapInfo.bmiHeader.biBitCount = 32;
        bitmapInfo.bmiHeader.biCompression = BI_RGB;
        bitmap = CreateDIBSection(nullptr, &bitmapInfo, DIB_RGB_COLORS,
                                  &bits, nullptr, 0);
        if (!bitmap || !bits) {
            if (bitmap) DeleteObject(bitmap);
            bitmap = nullptr;
            bits = nullptr;
            return false;
        }
        HGDIOBJ previous = SelectObject(memoryDc, bitmap);
        if (!originalBitmap) {
            originalBitmap = previous;
        }
        width = requestedWidth;
        height = requestedHeight;
        return true;
    }

    ~CompositionCaptureBuffer() {
        if (bitmap) {
            SelectObject(memoryDc, originalBitmap);
            DeleteObject(bitmap);
        }
        if (memoryDc) {
            DeleteDC(memoryDc);
        }
    }
};

std::optional<std::array<winrt::Windows::UI::Color,
                         adaptive_taskbar_morph::kSpatialCaptureSampleCount>>
CaptureCompositionSamples(
    const RECT& sourceRect,
    adaptive_taskbar_morph::TaskbarEdge edge =
        adaptive_taskbar_morph::TaskbarEdge::Bottom) {
    int width = sourceRect.right - sourceRect.left;
    int height = sourceRect.bottom - sourceRect.top;
    if (width <= 0 || height <= 0) {
        return std::nullopt;
    }
    int patchWidth = std::min(49, width);

    HDC screenDc = GetDC(nullptr);
    if (!screenDc) {
        return std::nullopt;
    }
    thread_local CompositionCaptureBuffer captureBuffer;
    bool bufferReady = captureBuffer.Ensure(width, height);
    bool captured =
        bufferReady &&
        BitBlt(captureBuffer.memoryDc, 0, 0, width, height, screenDc,
               sourceRect.left, sourceRect.top, SRCCOPY | CAPTUREBLT);

    std::array<winrt::Windows::UI::Color,
               adaptive_taskbar_morph::kSpatialCaptureSampleCount>
        samples{};
    if (captured) {
        auto pixels =
            static_cast<const uint32_t*>(captureBuffer.bits);
        int stepY = std::max(1, height / 72);
        for (size_t index = 0; index < samples.size(); index++) {
            int centerX =
                width * (static_cast<int>(index) * 2 + 1) /
                static_cast<int>(samples.size() * 2);
            int sourceX = std::clamp(
                centerX - patchWidth / 2, 0, width - patchWidth);
            uint64_t red = 0;
            uint64_t green = 0;
            uint64_t blue = 0;
            uint64_t totalWeight = 0;
            for (int y = 0; y < height; y += stepY) {
                for (int x = 0; x < patchWidth; x++) {
                    uint64_t pixelWeight =
                        adaptive_taskbar_morph::CalculateCapturePixelWeight(
                            sourceX + x, y, width, height, edge);
                    uint32_t pixel =
                        pixels[y * width + sourceX + x];
                    blue += (pixel & 0xFF) * pixelWeight;
                    green += ((pixel >> 8) & 0xFF) * pixelWeight;
                    red += ((pixel >> 16) & 0xFF) * pixelWeight;
                    totalWeight += pixelWeight;
                }
            }
            if (totalWeight > 0) {
                samples[index] = {
                    .A = 0xFF,
                    .R = static_cast<BYTE>(red / totalWeight),
                    .G = static_cast<BYTE>(green / totalWeight),
                    .B = static_cast<BYTE>(blue / totalWeight),
                };
            }
        }
    }

    ReleaseDC(nullptr, screenDc);
    return captured ? std::optional(samples) : std::nullopt;
}

adaptive_taskbar_morph::TaskbarEdge GetTaskbarEdge(
    const RECT& monitorRect,
    const RECT& taskbarRect) {
    int monWidth = monitorRect.right - monitorRect.left;
    int monHeight = monitorRect.bottom - monitorRect.top;
    int tbWidth = taskbarRect.right - taskbarRect.left;
    int tbHeight = taskbarRect.bottom - taskbarRect.top;

    if (tbWidth >= tbHeight) {
        if (taskbarRect.top <= monitorRect.top + (monHeight / 4)) {
            return adaptive_taskbar_morph::TaskbarEdge::Top;
        }
        return adaptive_taskbar_morph::TaskbarEdge::Bottom;
    } else {
        if (taskbarRect.left <= monitorRect.left + (monWidth / 4)) {
            return adaptive_taskbar_morph::TaskbarEdge::Left;
        }
        return adaptive_taskbar_morph::TaskbarEdge::Right;
    }
}

bool IsTaskbarAutoHide(HWND taskbarWnd,
                       const RECT& monitorRect,
                       const RECT& taskbarRect) {
    (void)monitorRect;
    if (!taskbarWnd) {
        return false;
    }
    int width = taskbarRect.right - taskbarRect.left;
    int height = taskbarRect.bottom - taskbarRect.top;
    if (width <= adaptive_taskbar_morph::kCaptureSafetyGap ||
        height <= adaptive_taskbar_morph::kCaptureSafetyGap) {
        return true;
    }
    if (!IsWindowVisible(taskbarWnd) || IsIconic(taskbarWnd)) {
        return true;
    }
    return false;
}

bool IsAllBlack(const std::array<winrt::Windows::UI::Color,
                                 adaptive_taskbar_morph::kSpatialCaptureSampleCount>& samples) {
    for (const auto& sample : samples) {
        if (sample.R != 0 || sample.G != 0 || sample.B != 0) {
            return false;
        }
    }
    return true;
}

std::mutex g_fallbackProbeMutex;
std::unordered_map<HMONITOR, adaptive_taskbar_morph::FallbackProbeState>
    g_fallbackProbeStates;

std::mutex g_samplingLifecycleMutex;
std::unordered_map<HMONITOR, adaptive_taskbar_morph::SamplingLifecycleState>
    g_samplingLifecycleStates;

std::optional<AdaptiveColorTriplet> SampleAdaptiveColors(
    const adaptive_taskbar_morph::AdaptiveSampleRequest& request,
    const Settings& settings,
    adaptive_taskbar_morph::FallbackProbeState* probeStateOverride = nullptr,
    uint64_t currentTickOverride = 0) {
    if (request.requiresForegroundValidation && request.window) {
        if (GetForegroundWindow() != request.window ||
            !IsWindow(request.window) ||
            !IsWindowCandidate(request.window, settings) ||
            MonitorFromWindow(request.window, MONITOR_DEFAULTTONEAREST) !=
                request.monitor) {
            return std::nullopt;
        }
    } else if (request.window) {
        if (!IsWindow(request.window) ||
            !IsWindowCandidate(request.window, settings) ||
            MonitorFromWindow(request.window, MONITOR_DEFAULTTONEAREST) !=
                request.monitor) {
            return std::nullopt;
        }
    }

    auto primarySamples =
        CaptureCompositionSamples(request.primaryRect, request.edge);
    bool isPrimaryBlack = !primarySamples.has_value() || IsAllBlack(*primarySamples);

    std::optional<std::array<winrt::Windows::UI::Color,
                             adaptive_taskbar_morph::kSpatialCaptureSampleCount>>
        samples = primarySamples;

    adaptive_taskbar_morph::FallbackProbeState probeCopy;
    bool usingOverride = (probeStateOverride != nullptr);
    if (usingOverride) {
        probeCopy = *probeStateOverride;
    } else {
        std::lock_guard lock(g_fallbackProbeMutex);
        probeCopy = g_fallbackProbeStates[request.monitor];
    }

    uint64_t nowTicks = currentTickOverride ? currentTickOverride : GetTickCount64();
    bool shouldProbe = adaptive_taskbar_morph::ShouldProbeFallback(
        probeCopy, request, isPrimaryBlack, nowTicks);

    if (shouldProbe && request.fallbackRect.has_value()) {
        auto fallbackSamples =
            CaptureCompositionSamples(*request.fallbackRect, request.edge);
        bool isFallbackBlack =
            !fallbackSamples.has_value() || IsAllBlack(*fallbackSamples);

        if (!usingOverride && settings.debugLogging) {
            RuntimeTrace(
                L"Adaptive fallback probe monitor=%p primaryCapture=%d "
                L"primaryBlack=%d fallbackCapture=%d fallbackBlack=%d",
                request.monitor,
                primarySamples.has_value(),
                isPrimaryBlack,
                fallbackSamples.has_value(),
                isFallbackBlack);
        }

        if (primarySamples.has_value() && fallbackSamples.has_value()) {
            adaptive_taskbar_morph::RecordProbeResult(
                probeCopy, request, isPrimaryBlack, isFallbackBlack,
                nowTicks);
        } else {
            // A capture failure is not evidence of legitimate stable black.
            // Keep probing so recovery can use the broader source immediately.
            probeCopy.Invalidate();
        }

        samples = adaptive_taskbar_morph::SelectAdaptiveSamples(
            primarySamples, isPrimaryBlack, fallbackSamples, isFallbackBlack);
    }

    if (usingOverride) {
        *probeStateOverride = probeCopy;
    } else {
        std::lock_guard lock(g_fallbackProbeMutex);
        g_fallbackProbeStates[request.monitor] = probeCopy;
    }

    if (!samples) {
        return std::nullopt;
    }

    std::array<adaptive_taskbar_morph::RgbColor,
               adaptive_taskbar_morph::kSpatialCaptureSampleCount>
        orderedSamples{};
    std::transform(
        samples->begin(), samples->end(), orderedSamples.begin(),
        [](winrt::Windows::UI::Color color) {
            return adaptive_taskbar_morph::RgbColor{
                color.R, color.G, color.B};
        });
    auto sampleSet =
        adaptive_taskbar_morph::PartitionSpatialSamples(orderedSamples);

    auto palette = adaptive_taskbar_morph::BuildSpatialPalette(
        sampleSet, settings.adaptiveProfile);
    palette = adaptive_taskbar_morph::BlendSpatialPalette(
        palette,
        adaptive_taskbar_morph::RgbColor{
            settings.maximizedTintColor.R,
            settings.maximizedTintColor.G,
            settings.maximizedTintColor.B,
        },
        settings.adaptiveStrength);

    AdaptiveColorTriplet colors{};
    colors.left = {0xFF, palette.left.r, palette.left.g, palette.left.b};
    colors.center = {0xFF, palette.center.r, palette.center.g, palette.center.b};
    colors.right = {0xFF, palette.right.r, palette.right.g, palette.right.b};
    colors.base = colors.center;
    colors.samples = {
        (*samples)[0],
        (*samples)[2],
        (*samples)[4],
        (*samples)[6],
        (*samples)[8],
    };
    colors.sourceWindow = request.window;
    colors.anchorWindow = request.anchorWindow;
    return colors;
}

std::mutex g_adaptiveColorsMutex;
std::unordered_map<HMONITOR, AdaptiveColorTriplet> g_latestAdaptiveColors;

std::optional<AdaptiveColorTriplet> GetLatestAdaptiveColors(
    HMONITOR monitor) {
    std::lock_guard lock(g_adaptiveColorsMutex);
    auto it = g_latestAdaptiveColors.find(monitor);
    return it == g_latestAdaptiveColors.end()
               ? std::nullopt
               : std::optional<AdaptiveColorTriplet>(it->second);
}

void UpdateLineBrushStops(
    const std::shared_ptr<TaskbarVisualState>& state,
    const adaptive_taskbar_morph::SpatialPalette& palette) {
    auto writeLease = g_conflictStateMachine.TryAcquireVisualWriteLease();
    if (!writeLease) {
        return;
    }
    if (!state || !state->topLineBrush || state->topLineBrush.GradientStops().Size() < 3) {
        return;
    }
    auto stops = state->topLineBrush.GradientStops();
    stops.GetAt(0).Color(winrt::Windows::UI::Color{
        255, palette.left.r, palette.left.g, palette.left.b});
    stops.GetAt(1).Color(winrt::Windows::UI::Color{
        255, palette.center.r, palette.center.g, palette.center.b});
    stops.GetAt(2).Color(winrt::Windows::UI::Color{
        255, palette.right.r, palette.right.g, palette.right.b});
}

void UpdateGlowBrushStops(
    const std::shared_ptr<TaskbarVisualState>& state,
    const adaptive_taskbar_morph::SpatialPalette& palette) {
    auto writeLease = g_conflictStateMachine.TryAcquireVisualWriteLease();
    if (!writeLease) {
        return;
    }
    if (!state || !state->topGlowBrush || state->topGlowBrush.GradientStops().Size() < 2) {
        return;
    }
    auto stops = state->topGlowBrush.GradientStops();
    stops.GetAt(0).Color(winrt::Windows::UI::Color{
        adaptive_taskbar_morph::kAdaptiveGlowTopAlpha,
        palette.center.r, palette.center.g, palette.center.b});
    stops.GetAt(1).Color(winrt::Windows::UI::Color{
        adaptive_taskbar_morph::kAdaptiveGlowBottomAlpha,
        palette.center.r, palette.center.g, palette.center.b});
}

void PostAdaptiveColors(HMONITOR monitor,
                        const AdaptiveColorTriplet& colors) {
    if (!g_conflictStateMachine.AreVisualWritesAllowed()) {
        return;
    }
    {
        std::lock_guard lock(g_adaptiveColorsMutex);
        g_latestAdaptiveColors[monitor] = colors;
    }
    std::vector<std::shared_ptr<TaskbarVisualState>> visuals;
    {
        std::lock_guard lock(g_visualsMutex);
        visuals = g_visuals;
    }
    for (auto& state : visuals) {
        if (state->monitor != monitor) {
            continue;
        }
        RuntimeTrace(
            L"Adaptive UI queue monitor=%p controller=%d generation=%llu",
            monitor, !!state->fullBrushController,
            static_cast<unsigned long long>(colors.generation));
        if (auto root = state->rootGrid.get()) {
            std::weak_ptr<TaskbarVisualState> weak = state;
            root.Dispatcher().RunAsync(
                winrt::Windows::UI::Core::CoreDispatcherPriority::Low,
                [weak, colors]() {
                    auto state = weak.lock();
                    RuntimeTrace(
                        L"Adaptive UI dispatch state=%d unloading=%d "
                        L"controller=%d generation=%llu",
                        !!state, g_unloading.load(),
                        !!(state && state->fullBrushController),
                        static_cast<unsigned long long>(colors.generation));
                    auto writeLease =
                        g_conflictStateMachine.TryAcquireVisualWriteLease();
                    if (state && !g_unloading && writeLease) {
                        adaptive_taskbar_morph::SpatialPalette palette{
                            .left = adaptive_taskbar_morph::RgbColor{
                                colors.left.R, colors.left.G, colors.left.B},
                            .center = adaptive_taskbar_morph::RgbColor{
                                colors.center.R, colors.center.G, colors.center.B},
                            .right = adaptive_taskbar_morph::RgbColor{
                                colors.right.R, colors.right.G, colors.right.B},
                        };
                        state->lastAdaptivePalette = palette;
                        auto settings = GetSettingsSnapshot();
                        auto decision = state->contrastController.Update(
                            palette, state->appliedMode,
                            settings.foregroundOverride);
                        ApplyContrastDecision(state, decision);

                        auto effectivePalette = palette;
                        if (decision.worstStopContrast <
                                adaptive_taskbar_morph::kMinTextContrastRatio ||
                            decision.correctedPalette.left.r != palette.left.r ||
                            decision.correctedPalette.left.g != palette.left.g ||
                            decision.correctedPalette.left.b != palette.left.b ||
                            decision.correctedPalette.center.r != palette.center.r ||
                            decision.correctedPalette.center.g != palette.center.g ||
                            decision.correctedPalette.center.b != palette.center.b ||
                            decision.correctedPalette.right.r != palette.right.r ||
                            decision.correctedPalette.right.g != palette.right.g ||
                            decision.correctedPalette.right.b != palette.right.b) {
                            effectivePalette = decision.correctedPalette;
                        }

                        if (state->fullBrushController) {
                            AdaptiveColorTriplet effectiveColors = colors;
                            effectiveColors.left = winrt::Windows::UI::Color{
                                255, effectivePalette.left.r,
                                effectivePalette.left.g,
                                effectivePalette.left.b};
                            effectiveColors.center = winrt::Windows::UI::Color{
                                255, effectivePalette.center.r,
                                effectivePalette.center.g,
                                effectivePalette.center.b};
                            effectiveColors.right = winrt::Windows::UI::Color{
                                255, effectivePalette.right.r,
                                effectivePalette.right.g,
                                effectivePalette.right.b};
                            state->fullBrushController->SetAdaptiveColors(effectiveColors);
                        } else {
                            if (state->topLineBrush) {
                                UpdateLineBrushStops(state, effectivePalette);
                            }
                            if (state->topGlowBrush) {
                                UpdateGlowBrushStops(state, effectivePalette);
                            }
                        }
                        if (state->topNeutralBrush && decision.tone.has_value()) {
                            auto neutralColor = adaptive_taskbar_morph::ResolveNeutralLineColor(*decision.tone);
                            state->topNeutralBrush.Color(winrt::Windows::UI::Color{
                                neutralColor.a, neutralColor.r, neutralColor.g, neutralColor.b});
                        }
                    }
                });
        } else {
            RuntimeTrace(
                L"Adaptive UI queue skipped: root missing generation=%llu",
                static_cast<unsigned long long>(colors.generation));
        }
    }
}

std::atomic<HANDLE> g_snapshotThread = nullptr;
HANDLE g_snapshotStopEvent = nullptr;
HANDLE g_snapshotRequestEvent = nullptr;
enum AdaptiveSnapshotReason : unsigned {
    kSnapshotReasonForeground = 1 << 0,
    kSnapshotReasonRestore = 1 << 1,
    kSnapshotReasonTitle = 1 << 2,
    kSnapshotReasonContentChange = 1 << 3,
    kSnapshotReasonSettings = 1 << 4,
    kSnapshotReasonRegister = 1 << 5,
};
std::atomic<unsigned> g_snapshotReasons = 0;
std::atomic<uint64_t> g_snapshotRequestGeneration = 0;
std::atomic<uint64_t> g_snapshotSettleDueTick = 0;
std::atomic<HWND> g_lastForegroundWindow = nullptr;
std::atomic<uint64_t> g_snapshotChecks = 0;
std::atomic<uint64_t> g_snapshotApplications = 0;
std::atomic<uint64_t> g_snapshotTotalMicroseconds = 0;
std::atomic<uint64_t> g_snapshotMaximumMicroseconds = 0;

const wchar_t* AdaptiveReasonName(unsigned reasons) {
    if (reasons & kSnapshotReasonForeground) return L"foreground";
    if (reasons & kSnapshotReasonRestore) return L"restore";
    if (reasons & kSnapshotReasonTitle) return L"title";
    if (reasons & kSnapshotReasonContentChange) return L"content-change";
    if (reasons & kSnapshotReasonSettings) return L"settings";
    return L"register";
}

void RequestAdaptiveSnapshot(
    unsigned reason = kSnapshotReasonContentChange) {
    if (!g_conflictStateMachine.ShouldWorkersRun()) {
        return;
    }
    g_snapshotReasons.fetch_or(reason, std::memory_order_release);
    g_snapshotRequestGeneration.fetch_add(1, std::memory_order_acq_rel);
    g_snapshotSettleDueTick.store(
        GetTickCount64() + 700, std::memory_order_release);
    if (g_snapshotRequestEvent) {
        SetEvent(g_snapshotRequestEvent);
    }
}

adaptive_taskbar_morph::SceneTopLineStyle GetSceneTopLineStyle(
    const Settings& settings,
    adaptive_taskbar_morph::Scene scene) {
    switch (scene) {
        case adaptive_taskbar_morph::Scene::Desktop:
            return settings.desktopTopLineStyle;
        case adaptive_taskbar_morph::Scene::Windowed:
            return settings.windowedTopLineStyle;
        case adaptive_taskbar_morph::Scene::Maximized:
            return settings.maximizedTopLineStyle;
    }
    return adaptive_taskbar_morph::SceneTopLineStyle::UseGlobal;
}

adaptive_taskbar_morph::TopLineStyle GetEffectiveTopLineStyle(
    HMONITOR monitor,
    const Settings& settings) {
    auto scene = GetEffectiveScene(monitor);
    return adaptive_taskbar_morph::ResolveTopLineStyle(
        settings.topLineStyle, GetSceneTopLineStyle(settings, scene));
}

bool IsMonitorAdaptiveConsumer(HMONITOR monitor, const Settings& settings) {
    if (!settings.adaptiveColor) {
        return false;
    }
    auto scene = GetEffectiveScene(monitor);
    auto mode = adaptive_taskbar_morph::ResolveVisualMode(
        settings.preset, scene, GetSceneModeSetting(settings, scene));
    auto lineStyle = adaptive_taskbar_morph::ResolveTopLineStyle(
        settings.topLineStyle, GetSceneTopLineStyle(settings, scene));
    bool isAutoForeground =
        settings.foregroundOverride ==
        adaptive_taskbar_morph::ForegroundDiagnosticOverride::Automatic;
    return adaptive_taskbar_morph::UsesAdaptiveInput(
        mode, lineStyle, isAutoForeground, settings.adaptiveColor);
}

std::optional<adaptive_taskbar_morph::AdaptiveSampleRequest>
GetAdaptiveSampleRequest(
    HMONITOR monitor,
    const Settings& settings,
    unsigned reason = 0) {
    if (!monitor || !settings.adaptiveColor || !IsMonitorAdaptiveConsumer(monitor, settings)) {
        return std::nullopt;
    }

    auto mode = GetVisualMode(monitor, settings);

    MONITORINFO monitorInfo{};
    monitorInfo.cbSize = sizeof(monitorInfo);
    if (!GetMonitorInfo(monitor, &monitorInfo) ||
        monitorInfo.rcMonitor.right <= monitorInfo.rcMonitor.left ||
        monitorInfo.rcMonitor.bottom <= monitorInfo.rcMonitor.top) {
        return std::nullopt;
    }

    HWND taskbarWnd = GetTaskbarForMonitor(monitor);
    RECT taskbarRect{};
    bool hasTaskbarRect = taskbarWnd && GetWindowRect(taskbarWnd, &taskbarRect);
    if (!hasTaskbarRect) {
        taskbarRect = {
            monitorInfo.rcMonitor.left,
            monitorInfo.rcMonitor.bottom - 48,
            monitorInfo.rcMonitor.right,
            monitorInfo.rcMonitor.bottom,
        };
    }

    auto edge = GetTaskbarEdge(monitorInfo.rcMonitor, taskbarRect);
    bool autoHide = IsTaskbarAutoHide(taskbarWnd, monitorInfo.rcMonitor, taskbarRect);
    auto scene = GetEffectiveScene(monitor);

    auto regions = adaptive_taskbar_morph::CalculateCaptureRegions(
        monitorInfo.rcMonitor, taskbarRect, edge, scene, autoHide);

    adaptive_taskbar_morph::AdaptiveSampleRequest request{};
    request.monitor = monitor;
    request.scene = scene;
    request.mode = mode;
    request.edge = edge;
    request.primaryRect = regions.primary;
    request.fallbackRect = regions.fallback;
    request.generation = g_snapshotRequestGeneration.load(std::memory_order_acquire);
    request.reason = reason;

    HWND foreground = GetForegroundWindow();
    HMONITOR foregroundMonitor = foreground
        ? MonitorFromWindow(foreground, MONITOR_DEFAULTTONEAREST)
        : nullptr;

    auto target = (scene == adaptive_taskbar_morph::Scene::Maximized ||
                   scene == adaptive_taskbar_morph::Scene::Windowed)
        ? g_monitorState.GetSampleTarget(foreground, monitor, scene)
        : std::nullopt;

    HWND trackedTarget = target ? target->window : nullptr;
    HWND trackedAnchor = target ? target->anchorWindow : nullptr;

    auto identity = adaptive_taskbar_morph::ResolveSampleTargetIdentity(
        scene, monitor, foreground, foregroundMonitor, trackedTarget, trackedAnchor);

    request.window = identity.window;
    request.anchorWindow = identity.anchorWindow;
    request.requiresForegroundValidation = identity.requiresForegroundValidation;

    return request;
}

bool HasActiveAdaptiveConsumer(const Settings& settings) {
    if (!settings.adaptiveColor) {
        return false;
    }
    std::lock_guard lock(g_visualsMutex);
    if (!g_visuals.empty()) {
        for (const auto& visual : g_visuals) {
            if (visual && visual->monitor &&
                IsMonitorAdaptiveConsumer(visual->monitor, settings)) {
                return true;
            }
        }
    } else {
        HWND primary = FindPrimaryTaskbar();
        HMONITOR mon = primary
            ? MonitorFromWindow(primary, MONITOR_DEFAULTTOPRIMARY)
            : nullptr;
        if (mon && IsMonitorAdaptiveConsumer(mon, settings)) {
            return true;
        }
    }
    return false;
}

void RequestSceneReconcile(const wchar_t* eventName,
                           unsigned reason,
                           HWND eventWindow,
                           HWND previousForeground = nullptr) {
    HWND currentForeground = GetForegroundWindow();
    if (!previousForeground) {
        previousForeground =
            g_lastForegroundWindow.load(std::memory_order_acquire);
    }
    RequestAdaptiveSnapshot(reason);
    uint64_t generation =
        g_snapshotRequestGeneration.load(std::memory_order_acquire);
    auto settings = GetSettingsSnapshot();
    HMONITOR fgMon = currentForeground
        ? MonitorFromWindow(currentForeground, MONITOR_DEFAULTTONEAREST)
        : nullptr;
    auto request = fgMon
        ? GetAdaptiveSampleRequest(fgMon, settings, reason)
        : std::nullopt;
    RuntimeTrace(
        L"Scene event name=%s eventWindow=%p oldForeground=%p "
        L"newForeground=%p anchor=%p monitor=%p generation=%llu",
        eventName, eventWindow, previousForeground, currentForeground,
        request ? request->anchorWindow : nullptr,
        request ? request->monitor : nullptr,
        static_cast<unsigned long long>(generation));
}

void UpdateMaximumSampleTime(uint64_t elapsedMicroseconds) {
    uint64_t previous =
        g_snapshotMaximumMicroseconds.load(std::memory_order_relaxed);
    while (previous < elapsedMicroseconds &&
           !g_snapshotMaximumMicroseconds.compare_exchange_weak(
               previous, elapsedMicroseconds, std::memory_order_relaxed)) {
    }
}

void LogAdaptivePerformance(const wchar_t* phase) {
    RuntimeTrace(
        L"Adaptive perf phase=%s checks=%llu applies=%llu totalUs=%llu "
        L"maxUs=%llu",
        phase,
        static_cast<unsigned long long>(
            g_snapshotChecks.load(std::memory_order_relaxed)),
        static_cast<unsigned long long>(
            g_snapshotApplications.load(std::memory_order_relaxed)),
        static_cast<unsigned long long>(
            g_snapshotTotalMicroseconds.load(std::memory_order_relaxed)),
        static_cast<unsigned long long>(
            g_snapshotMaximumMicroseconds.load(std::memory_order_relaxed)));
}

DWORD WINAPI AdaptiveSnapshotThreadProc(void*) {
    uint64_t generation = 0;
    HANDLE events[] = {g_snapshotStopEvent, g_snapshotRequestEvent};

    while (!g_unloading) {
        auto settings = GetSettingsSnapshot();
        bool polling = HasActiveAdaptiveConsumer(settings);
        DWORD waitMilliseconds = polling
            ? static_cast<DWORD>(adaptive_taskbar_morph::kSamplingPeriodicIntervalMs)
            : INFINITE;
        uint64_t settleDueTick =
            g_snapshotSettleDueTick.load(std::memory_order_acquire);
        if (settleDueTick) {
            uint64_t now = GetTickCount64();
            DWORD settleWait = settleDueTick <= now
                ? 0
                : static_cast<DWORD>(std::min<uint64_t>(
                      settleDueTick - now, MAXDWORD));
            waitMilliseconds =
                waitMilliseconds == INFINITE
                    ? settleWait
                    : std::min(waitMilliseconds, settleWait);
        }
        DWORD waitResult = WaitForMultipleObjects(
            ARRAYSIZE(events), events, FALSE, waitMilliseconds);
        if (waitResult == WAIT_OBJECT_0 || g_unloading) {
            break;
        }
        settleDueTick =
            g_snapshotSettleDueTick.load(std::memory_order_acquire);
        bool followupCheck =
            waitResult == WAIT_TIMEOUT && settleDueTick &&
            GetTickCount64() >= settleDueTick;
        bool periodicCheck =
            waitResult == WAIT_TIMEOUT && !followupCheck;
        if (!periodicCheck && waitResult != WAIT_OBJECT_0 + 1) {
            if (!followupCheck) {
                continue;
            }
        }

        unsigned reasons = kSnapshotReasonContentChange;
        if (!periodicCheck && !followupCheck) {
            // Coalesce foreground, restore and title bursts into one capture.
            ResetEvent(g_snapshotRequestEvent);
            if (WaitForSingleObject(g_snapshotStopEvent, 180) ==
                    WAIT_OBJECT_0 ||
                g_unloading) {
                break;
            }
            ResetEvent(g_snapshotRequestEvent);
            reasons = g_snapshotReasons.exchange(
                0, std::memory_order_acq_rel);
            if (!reasons) {
                reasons = kSnapshotReasonContentChange;
            }
        } else if (followupCheck) {
            reasons = kSnapshotReasonRestore;
        }

        uint64_t requestGeneration =
            g_snapshotRequestGeneration.load(std::memory_order_acquire);
        auto finishFollowupIfCurrent = [&]() {
            if (followupCheck &&
                g_snapshotRequestGeneration.load(
                    std::memory_order_acquire) == requestGeneration) {
                g_snapshotSettleDueTick.compare_exchange_strong(
                    settleDueTick, 0, std::memory_order_acq_rel);
            }
        };
        if (!periodicCheck) {
            settings = GetSettingsSnapshot();
        }
        if (!settings.adaptiveColor || IsSpecialViewActive()) {
            finishFollowupIfCurrent();
            continue;
        }

        std::vector<HMONITOR> monitors;
        {
            std::lock_guard lock(g_visualsMutex);
            for (const auto& visual : g_visuals) {
                if (visual && visual->monitor) {
                    if (std::find(monitors.begin(), monitors.end(),
                                  visual->monitor) == monitors.end()) {
                        monitors.push_back(visual->monitor);
                    }
                }
            }
        }
        if (monitors.empty()) {
            HWND primaryTaskbar = FindPrimaryTaskbar();
            HMONITOR primaryMon = primaryTaskbar
                ? MonitorFromWindow(primaryTaskbar, MONITOR_DEFAULTTOPRIMARY)
                : nullptr;
            if (primaryMon) {
                monitors.push_back(primaryMon);
            }
        }

        if (!periodicCheck) {
            RuntimeTrace(
                L"Scene reconcile phase=%s monitors=%zu generation=%llu",
                followupCheck ? L"settle" : L"debounced",
                monitors.size(),
                static_cast<unsigned long long>(requestGeneration));
        }

        if (followupCheck) {
            if (g_snapshotSettleDueTick.load(
                    std::memory_order_acquire) != settleDueTick) {
                continue;
            }
        }

        for (HMONITOR monitor : monitors) {
            if (!IsMonitorAdaptiveConsumer(monitor, settings)) {
                continue;
            }
            auto request = GetAdaptiveSampleRequest(monitor, settings, reasons);
            if (!request) {
                continue;
            }

            auto sampleStarted = std::chrono::steady_clock::now();
            auto sampled = SampleAdaptiveColors(*request, settings);
            uint64_t elapsedMicroseconds =
                std::chrono::duration_cast<std::chrono::microseconds>(
                    std::chrono::steady_clock::now() - sampleStarted)
                    .count();
            uint64_t checks =
                g_snapshotChecks.fetch_add(1, std::memory_order_relaxed) + 1;
            g_snapshotTotalMicroseconds.fetch_add(
                elapsedMicroseconds, std::memory_order_relaxed);
            UpdateMaximumSampleTime(elapsedMicroseconds);
            if (checks % 60 == 0) {
                LogAdaptivePerformance(L"periodic");
            }

            uint64_t currentGen =
                g_snapshotRequestGeneration.load(std::memory_order_acquire);
            bool stale =
                currentGen != requestGeneration ||
                !IsMonitorAdaptiveConsumer(monitor, settings) ||
                IsSpecialViewActive();
            if (request->requiresForegroundValidation && request->window) {
                if (GetForegroundWindow() != request->window) {
                    stale = true;
                }
            }
            if (stale) {
                continue;
            }

            uint64_t nowTicks = GetTickCount64();
            adaptive_taskbar_morph::SamplingResult sampResult{};
            sampResult.durationUs = elapsedMicroseconds;
            sampResult.generation = requestGeneration;
            if (sampled.has_value()) {
                sampResult.success = true;
                sampResult.palette = adaptive_taskbar_morph::SpatialPalette{
                    adaptive_taskbar_morph::RgbColor{sampled->left.R, sampled->left.G, sampled->left.B},
                    adaptive_taskbar_morph::RgbColor{sampled->center.R, sampled->center.G, sampled->center.B},
                    adaptive_taskbar_morph::RgbColor{sampled->right.R, sampled->right.G, sampled->right.B}
                };
            } else {
                sampResult.success = false;
                sampResult.failureReason =
                    adaptive_taskbar_morph::SamplingFailureReason::CaptureFailed;
            }

            adaptive_taskbar_morph::SpatialPalette fallbackPalette{
                adaptive_taskbar_morph::RgbColor{settings.fallbackColor.R, settings.fallbackColor.G, settings.fallbackColor.B},
                adaptive_taskbar_morph::RgbColor{settings.fallbackColor.R, settings.fallbackColor.G, settings.fallbackColor.B},
                adaptive_taskbar_morph::RgbColor{settings.fallbackColor.R, settings.fallbackColor.G, settings.fallbackColor.B}
            };

            adaptive_taskbar_morph::SamplingDecision decision;
            {
                std::lock_guard lock(g_samplingLifecycleMutex);
                auto& lifeState = g_samplingLifecycleStates[monitor];
                decision = adaptive_taskbar_morph::EvaluateSamplingLifecycle(
                    lifeState, sampResult, nowTicks, settings.captureGracePeriodMs,
                    fallbackPalette, currentGen);
            }

            if (decision.action == adaptive_taskbar_morph::SamplingActionType::HoldCurrent) {
                RuntimeTrace(
                    L"Adaptive sampling hold grace monitor=%p elapsedUs=%llu",
                    monitor, static_cast<unsigned long long>(elapsedMicroseconds));
                continue;
            }

            if (decision.action == adaptive_taskbar_morph::SamplingActionType::TransitionToFallback) {
                AdaptiveColorTriplet fallbackColors{};
                fallbackColors.left = settings.fallbackColor;
                fallbackColors.center = settings.fallbackColor;
                fallbackColors.right = settings.fallbackColor;
                fallbackColors.base = settings.fallbackColor;
                fallbackColors.generation = ++generation;
                g_snapshotApplications.fetch_add(1, std::memory_order_relaxed);
                RuntimeTrace(
                    L"Adaptive fallback transition applied monitor=%p reason=%d",
                    monitor, static_cast<int>(decision.reason));
                PostAdaptiveColors(monitor, fallbackColors);
                continue;
            }

            if (decision.action != adaptive_taskbar_morph::SamplingActionType::ApplyPalette || !sampled) {
                continue;
            }

            auto previous = GetLatestAdaptiveColors(monitor);
            if (previous &&
                !ShouldApplyAdaptiveColors(
                    *previous, *sampled, settings.adaptiveProfile)) {
                continue;
            }

            if (periodicCheck) {
                RuntimeTrace(
                    L"Scene reconcile phase=periodic-change monitor=%p "
                    L"scene=%d generation=%llu result=apply",
                    monitor, static_cast<int>(request->scene),
                    static_cast<unsigned long long>(requestGeneration));
            }
            sampled->generation = ++generation;
            g_snapshotApplications.fetch_add(1, std::memory_order_relaxed);
            RuntimeTrace(
                L"Adaptive apply reason=%s monitor=%p scene=%d "
                L"samples=%02X%02X%02X/%02X%02X%02X/%02X%02X%02X/"
                L"%02X%02X%02X/%02X%02X%02X base=%02X%02X%02X "
                L"stops=%02X%02X%02X/%02X%02X%02X/%02X%02X%02X "
                L"durationUs=%llu",
                AdaptiveReasonName(reasons), monitor,
                static_cast<int>(request->scene),
                sampled->samples[0].R, sampled->samples[0].G,
                sampled->samples[0].B, sampled->samples[1].R,
                sampled->samples[1].G, sampled->samples[1].B,
                sampled->samples[2].R, sampled->samples[2].G,
                sampled->samples[2].B, sampled->samples[3].R,
                sampled->samples[3].G, sampled->samples[3].B,
                sampled->samples[4].R, sampled->samples[4].G,
                sampled->samples[4].B, sampled->base.R,
                sampled->base.G, sampled->base.B, sampled->left.R,
                sampled->left.G, sampled->left.B, sampled->center.R,
                sampled->center.G, sampled->center.B, sampled->right.R,
                sampled->right.B,
                static_cast<unsigned long long>(elapsedMicroseconds));
            PostAdaptiveColors(monitor, *sampled);
        }

        finishFollowupIfCurrent();
    }

    return 0;
}

bool StartAdaptiveSnapshotWorker() {
    if (!g_conflictStateMachine.ShouldWorkersRun()) {
        return false;
    }
    g_snapshotStopEvent = CreateEvent(nullptr, TRUE, FALSE, nullptr);
    g_snapshotRequestEvent = CreateEvent(nullptr, TRUE, FALSE, nullptr);
    if (!g_snapshotStopEvent || !g_snapshotRequestEvent) {
        if (g_snapshotStopEvent) CloseHandle(g_snapshotStopEvent);
        if (g_snapshotRequestEvent) CloseHandle(g_snapshotRequestEvent);
        g_snapshotStopEvent = nullptr;
        g_snapshotRequestEvent = nullptr;
        return false;
    }
    HANDLE thread = CreateThread(nullptr, 0, AdaptiveSnapshotThreadProc,
                                 nullptr, 0, nullptr);
    if (!thread) {
        CloseHandle(g_snapshotStopEvent);
        CloseHandle(g_snapshotRequestEvent);
        g_snapshotStopEvent = nullptr;
        g_snapshotRequestEvent = nullptr;
        return false;
    }
    g_snapshotThread = thread;
    return true;
}

void StopAdaptiveSnapshotWorker() {
    HANDLE thread = g_snapshotThread.exchange(nullptr);
    if (g_snapshotStopEvent) {
        SetEvent(g_snapshotStopEvent);
    }
    if (thread) {
        WaitForSingleObject(thread, INFINITE);
        CloseHandle(thread);
    }
    if (g_snapshotStopEvent) {
        CloseHandle(g_snapshotStopEvent);
        g_snapshotStopEvent = nullptr;
    }
    if (g_snapshotRequestEvent) {
        CloseHandle(g_snapshotRequestEvent);
        g_snapshotRequestEvent = nullptr;
    }
    LogAdaptivePerformance(L"unload");
}

wuxm::Brush MakeBorderBrush() {
    wuxm::LinearGradientBrush brush;
    brush.StartPoint({0, 0});
    brush.EndPoint({0, 1});

    wuxm::GradientStop top;
    top.Color({0x50, 0x80, 0x80, 0x80});
    top.Offset(0);
    brush.GradientStops().Append(top);

    wuxm::GradientStop middle;
    middle.Color({0x50, 0x40, 0x40, 0x40});
    middle.Offset(0.25);
    brush.GradientStops().Append(middle);

    wuxm::GradientStop bottom;
    bottom.Color({0x50, 0x80, 0x80, 0x80});
    bottom.Offset(1);
    brush.GradientStops().Append(bottom);

    return brush;
}

FrameworkElement FindDescendant(
    DependencyObject const& parent,
    const std::function<bool(FrameworkElement const&)>& predicate,
    int depth = 0) {
    if (!parent || depth > 32) {
        return nullptr;
    }
    int count = wuxm::VisualTreeHelper::GetChildrenCount(parent);
    for (int i = 0; i < count; i++) {
        auto child =
            wuxm::VisualTreeHelper::GetChild(parent, i).try_as<FrameworkElement>();
        if (!child) {
            continue;
        }
        if (predicate(child)) {
            return child;
        }
        auto result = FindDescendant(child, predicate, depth + 1);
        if (result) {
            return result;
        }
    }
    return nullptr;
}

std::optional<wf::Rect> GetBoundsRelativeTo(
    FrameworkElement const& element,
    FrameworkElement const& relativeTo) {
    if (!element || !relativeTo || element.Visibility() != Visibility::Visible ||
        element.ActualWidth() <= 0 || element.ActualHeight() <= 0) {
        return std::nullopt;
    }

    try {
        auto transform = element.TransformToVisual(relativeTo);
        return transform.TransformBounds(
            {0, 0, static_cast<float>(element.ActualWidth()),
             static_cast<float>(element.ActualHeight())});
    } catch (...) {
        return std::nullopt;
    }
}

HMONITOR MonitorFromElement(FrameworkElement const& element) {
    try {
        auto peer = wuxap::FrameworkElementAutomationPeer::CreatePeerForElement(
            element);
        if (peer) {
            auto rect = peer.GetBoundingRectangle();
            POINT point{static_cast<LONG>(rect.X + rect.Width / 2),
                        static_cast<LONG>(rect.Y + rect.Height / 2)};
            return MonitorFromPoint(point, MONITOR_DEFAULTTONEAREST);
        }
    } catch (...) {
    }
    return nullptr;
}

void ApplyNativeBackdrop(HWND hWnd, bool visible);
void ApplyTaskbarCornerPreference(HWND hWnd, bool maximized);
bool EnforceFullBackgroundGeometry(
    const std::shared_ptr<TaskbarVisualState>& state);
void RestoreVisualOnUiThread(
    const std::shared_ptr<TaskbarVisualState>& state);

void AddOpacityAnimation(wuxa::Storyboard const& storyboard,
                         DependencyObject const& target,
                         double from,
                         double to,
                         int durationMs) {
    wuxa::DoubleAnimation animation;
    animation.From(from);
    animation.To(to);
    animation.Duration(DurationHelper::FromTimeSpan(std::chrono::milliseconds(durationMs)));
    wuxa::CubicEase easing;
    easing.EasingMode(wuxa::EasingMode::EaseOut);
    animation.EasingFunction(easing);
    wuxa::Storyboard::SetTarget(animation, target);
    wuxa::Storyboard::SetTargetProperty(animation, L"Opacity");
    storyboard.Children().Append(animation);
}

void RestoreOriginalVisualProperties(
    const std::shared_ptr<TaskbarVisualState>& state) {
    RestoreCapturedProperties(state);
}

bool ApplyCustomVisualProperties(
    const std::shared_ptr<TaskbarVisualState>& state,
    bool enforceFullGeometry) {
    auto root = state->rootGrid.get();
    auto tray = state->trayGrid.get();
    if (!root || !tray) {
        return false;
    }

    if (state->desktopPill.get()) {
        if (!ClearCapturedValue(state, state->rootBackgroundProperty) ||
            !ApplyCapturedValue(state, state->rootBorderBrushProperty,
                                nullptr) ||
            !ApplyCapturedBoxed(state, state->rootBorderThicknessProperty,
                                Thickness{0, 0, 0, 0})) {
            return false;
        }
    } else {
        if (!ApplyCapturedValue(state, state->rootBackgroundProperty,
                                state->rootBrush) ||
            !ApplyCapturedValue(state, state->rootBorderBrushProperty,
                                state->rootBorderBrush) ||
            !ApplyCapturedBoxed(state, state->rootBorderThicknessProperty,
                                Thickness{1, 1, 1, 1})) {
            return false;
        }
    }
    if (state->trayPill.get()) {
        if (!ClearCapturedValue(state, state->trayBackgroundProperty) ||
            !ApplyCapturedValue(state, state->trayBorderBrushProperty,
                                nullptr) ||
            !ApplyCapturedBoxed(state, state->trayBorderThicknessProperty,
                                Thickness{0, 0, 0, 0})) {
            return false;
        }
    } else {
        if (!ApplyCapturedValue(state, state->trayBackgroundProperty,
                                state->trayBrush) ||
            !ApplyCapturedValue(state, state->trayBorderBrushProperty,
                                state->trayBorderBrush) ||
            !ApplyCapturedBoxed(state, state->trayBorderThicknessProperty,
                                Thickness{1, 1, 1, 1})) {
            return false;
        }
    }

    if (auto full = state->customFullBackground) {
        if (enforceFullGeometry && !EnforceFullBackgroundGeometry(state)) {
            return false;
        }
        full.Fill(state->fullBrush);
        full.Visibility(Visibility::Visible);
    }
    return true;
}

void ApplyTopLineState(
    const std::shared_ptr<TaskbarVisualState>& state,
    adaptive_taskbar_morph::VisualMode mode,
    const Settings& settings) {
    using adaptive_taskbar_morph::TopLineStyle;
    using adaptive_taskbar_morph::VisualMode;
    auto line = state->customTopLine;
    auto glow = state->customTopGlow;
    if (!line) {
        return;
    }

    if (mode == VisualMode::WindowsDefault) {
        line.Visibility(Visibility::Collapsed);
        if (glow) {
            glow.Visibility(Visibility::Collapsed);
        }
        return;
    }

    auto effectiveLineStyle = adaptive_taskbar_morph::ResolveEffectiveTopLineStyle(
        mode, settings.topLineStyle,
        GetSceneTopLineStyle(settings, GetEffectiveScene(state->monitor)));

    switch (effectiveLineStyle) {
        case TopLineStyle::None: {
            line.Visibility(Visibility::Collapsed);
            if (glow) {
                glow.Visibility(Visibility::Collapsed);
            }
            break;
        }
        case TopLineStyle::Neutral: {
            auto tone = state->contrastController.CurrentTone().value_or(
                adaptive_taskbar_morph::ForegroundTone::Light);
            auto neutralColor = adaptive_taskbar_morph::ResolveNeutralLineColor(tone);
            if (!state->topNeutralBrush) {
                state->topNeutralBrush = wuxm::SolidColorBrush(
                    winrt::Windows::UI::Color{
                        neutralColor.a, neutralColor.r, neutralColor.g, neutralColor.b});
            } else {
                state->topNeutralBrush.Color(
                    winrt::Windows::UI::Color{
                        neutralColor.a, neutralColor.r, neutralColor.g, neutralColor.b});
            }
            line.Fill(state->topNeutralBrush);
            line.Visibility(Visibility::Visible);
            if (glow) {
                glow.Visibility(Visibility::Collapsed);
            }
            break;
        }
        case TopLineStyle::Adaptive: {
            if (!state->topLineBrush) {
                state->topLineBrush = wuxm::LinearGradientBrush();
                state->topLineBrush.StartPoint({0.0, 0.5});
                state->topLineBrush.EndPoint({1.0, 0.5});
                wuxm::GradientStop left; left.Offset(0.0);
                wuxm::GradientStop center; center.Offset(0.5);
                wuxm::GradientStop right; right.Offset(1.0);
                state->topLineBrush.GradientStops().Append(left);
                state->topLineBrush.GradientStops().Append(center);
                state->topLineBrush.GradientStops().Append(right);
            }
            adaptive_taskbar_morph::SpatialPalette palette = state->lastAdaptivePalette.value_or(
                adaptive_taskbar_morph::SpatialPalette{
                    .left = {16, 18, 24},
                    .center = {16, 18, 24},
                    .right = {16, 18, 24},
                });
            UpdateLineBrushStops(state, palette);
            line.Fill(state->topLineBrush);
            line.Visibility(Visibility::Visible);
            if (glow) {
                glow.Visibility(Visibility::Collapsed);
            }
            break;
        }
        case TopLineStyle::AdaptiveGlow: {
            if (!state->topLineBrush) {
                state->topLineBrush = wuxm::LinearGradientBrush();
                state->topLineBrush.StartPoint({0.0, 0.5});
                state->topLineBrush.EndPoint({1.0, 0.5});
                wuxm::GradientStop left; left.Offset(0.0);
                wuxm::GradientStop center; center.Offset(0.5);
                wuxm::GradientStop right; right.Offset(1.0);
                state->topLineBrush.GradientStops().Append(left);
                state->topLineBrush.GradientStops().Append(center);
                state->topLineBrush.GradientStops().Append(right);
            }
            adaptive_taskbar_morph::SpatialPalette palette = state->lastAdaptivePalette.value_or(
                adaptive_taskbar_morph::SpatialPalette{
                    .left = {16, 18, 24},
                    .center = {16, 18, 24},
                    .right = {16, 18, 24},
                });
            UpdateLineBrushStops(state, palette);
            line.Fill(state->topLineBrush);
            line.Visibility(Visibility::Visible);

            if (glow) {
                if (!state->topGlowBrush) {
                    state->topGlowBrush = wuxm::LinearGradientBrush();
                    state->topGlowBrush.StartPoint({0.0, 0.0});
                    state->topGlowBrush.EndPoint({0.0, 1.0});
                    wuxm::GradientStop top; top.Offset(0.0);
                    wuxm::GradientStop bottom; bottom.Offset(1.0);
                    state->topGlowBrush.GradientStops().Append(top);
                    state->topGlowBrush.GradientStops().Append(bottom);
                }
                UpdateGlowBrushStops(state, palette);
                glow.Fill(state->topGlowBrush);
                glow.Visibility(Visibility::Visible);
            }
            break;
        }
    }
}

void CheckVisualPropertyDivergence(
    const std::shared_ptr<TaskbarVisualState>& state) {
    if (!state || !g_conflictStateMachine.AreVisualWritesAllowed()) {
        return;
    }
    if (auto pill = state->desktopPill.get()) {
        auto bg = pill.Background();
        if (state->rootBrush && bg && bg != state->rootBrush) {
            TriggerRuntimePropertyDivergence(
                L"AdaptiveTaskbarDesktopPill.Background", L"ExternalBrush",
                L"MorphGlassBrush");
            return;
        }
        auto border = pill.BorderBrush();
        if (state->rootBorderBrush && border &&
            border != state->rootBorderBrush) {
            TriggerRuntimePropertyDivergence(
                L"AdaptiveTaskbarDesktopPill.BorderBrush", L"ExternalBrush",
                L"MorphBorderBrush");
            return;
        }
    }
    if (auto trayPill = state->trayPill.get()) {
        auto bg = trayPill.Background();
        if (state->trayBrush && bg && bg != state->trayBrush) {
            TriggerRuntimePropertyDivergence(
                L"AdaptiveTaskbarTrayPill.Background", L"ExternalBrush",
                L"MorphGlassBrush");
            return;
        }
        auto border = trayPill.BorderBrush();
        if (state->trayBorderBrush && border &&
            border != state->trayBorderBrush) {
            TriggerRuntimePropertyDivergence(
                L"AdaptiveTaskbarTrayPill.BorderBrush", L"ExternalBrush",
                L"MorphBorderBrush");
            return;
        }
    }
    if (auto full = state->customFullBackground) {
        auto fill = full.Fill();
        if (state->fullBrush && fill && fill != state->fullBrush) {
            TriggerRuntimePropertyDivergence(
                L"AdaptiveTaskbarFullBar.Fill", L"ExternalBrush",
                L"MorphFullBarBrush");
            return;
        }
    }
}

bool ConfigureFullSurfaceBrushOnUiThread(
    const std::shared_ptr<TaskbarVisualState>& state,
    const Settings& settings, bool adaptiveFullSurface) {
    auto previousController = std::move(state->fullBrushController);
    if (auto full = state->customFullBackground) {
        auto adaptiveBrush = MakeFullBarBrush(
            settings.maximizedTintColor, adaptiveFullSurface);
        state->fullBrush = adaptiveBrush.brush;
        state->fullBrushController = std::move(adaptiveBrush.controller);
        if (state->fullBrushController) {
            std::weak_ptr<TaskbarVisualState> weakVisual = state;
            state->fullBrushController->SetOnFrameUpdated(
                [weakVisual](const AdaptiveColorTriplet& current) {
                    if (auto s = weakVisual.lock()) {
                        adaptive_taskbar_morph::SpatialPalette framePalette{
                            .left = {current.left.R, current.left.G, current.left.B},
                            .center = {current.center.R, current.center.G, current.center.B},
                            .right = {current.right.R, current.right.G, current.right.B},
                        };
                        if (s->topLineBrush) {
                            UpdateLineBrushStops(s, framePalette);
                        }
                        if (s->topGlowBrush) {
                            UpdateGlowBrushStops(s, framePalette);
                        }
                    }
                });
        }
        RuntimeTrace(
            L"Full bar XAML brush adaptive=%d controller=%d monitor=%p",
            adaptiveFullSurface, !!state->fullBrushController,
            state->monitor);
        if (adaptiveFullSurface) {
            if (auto latest = GetLatestAdaptiveColors(state->monitor);
                latest && state->fullBrushController) {
                state->fullBrushController->SetAdaptiveColors(*latest);
            }
        }
        full.Fill(state->fullBrush);
        full.Visibility(Visibility::Visible);
    } else {
        state->fullBrush = nullptr;
        state->fullBrushController = nullptr;
    }

    return true;
}

bool ApplyVisualStateOnUiThread(
    const std::shared_ptr<TaskbarVisualState>& state,
    adaptive_taskbar_morph::VisualMode mode,
    bool animate) {
    using adaptive_taskbar_morph::VisualMode;
    CheckVisualPropertyDivergence(state);
    auto writeLease = g_conflictStateMachine.TryAcquireVisualWriteLease();
    if (!writeLease) {
        return false;
    }
    auto root = state->rootGrid.get();
    auto tray = state->trayGrid.get();
    if (!root || !tray || g_unloading ||
        !g_conflictStateMachine.AreVisualWritesAllowed()) {
        return false;
    }

    auto stockFull = state->fullBackground.get();
    auto full = state->customFullBackground;
    auto settings = GetSettingsSnapshot();
    auto presentation =
        adaptive_taskbar_morph::ResolveVisualPresentation(mode);
    double localTarget = presentation.showCapsules ? 1.0 : 0.0;
    bool windowsDefault = mode == VisualMode::WindowsDefault;
    bool fullBar = presentation.showFullSurface;
    wchar_t visualValue[160];
    _snwprintf_s(
        visualValue, ARRAYSIZE(visualValue), _TRUNCATE,
        L"mode=%d localOpacity=%.3f fullOpacity=%.3f animate=%d",
        static_cast<int>(mode), localTarget, fullBar ? 1.0 : 0.0, animate);
    if (!EnsureAllowedTaskbarTarget(
            state, L"XamlVisualMutation", visualValue,
            L"ApplyVisualStateOnUiThread.RootGrid", winrt::get_abi(root)) ||
        !EnsureAllowedTaskbarTarget(
            state, L"XamlVisualMutation", visualValue,
            L"ApplyVisualStateOnUiThread.SystemTrayFrameGrid",
            winrt::get_abi(tray))) {
        return false;
    }
    if (full &&
        !EnsureAllowedTaskbarTarget(
            state, L"XamlVisualMutation", visualValue,
            L"ApplyVisualStateOnUiThread.AdaptiveTaskbarFullBar",
            winrt::get_abi(full))) {
        return false;
    }
    if (auto line = state->customTopLine) {
        if (!EnsureAllowedTaskbarTarget(
                state, L"XamlVisualMutation", visualValue,
                L"ApplyVisualStateOnUiThread.AdaptiveTaskbarTopLine",
                winrt::get_abi(line))) {
            return false;
        }
    }
    if (auto glow = state->customTopGlow) {
        if (!EnsureAllowedTaskbarTarget(
                state, L"XamlVisualMutation", visualValue,
                L"ApplyVisualStateOnUiThread.AdaptiveTaskbarTopGlow",
                winrt::get_abi(glow))) {
            return false;
        }
    }
    RuntimeTrace(
        L"Visual apply monitor=%p scene=%d mode=%d animate=%d",
        state->monitor, static_cast<int>(GetEffectiveScene(state->monitor)),
        static_cast<int>(mode), animate);
    double fullTarget = fullBar ? 1.0 : 0.0;
    double stockFullTarget =
        windowsDefault ? state->originalFullOpacity : 0.0;
    ApplyTaskbarCornerPreference(
        state->taskbarWnd, mode == VisualMode::FullBar);

    if (state->storyboard) {
        double rootOpacity = state->rootBrush.Opacity();
        double rootBorderOpacity = state->rootBorderBrush.Opacity();
        double trayOpacity = state->trayBrush.Opacity();
        double trayBorderOpacity = state->trayBorderBrush.Opacity();
        double fullOpacity = full ? full.Opacity() : 0;
        double stockFullOpacity =
            stockFull ? stockFull.Opacity() : 0;
        state->storyboard.Stop();
        state->storyboard = nullptr;
        state->rootBrush.Opacity(rootOpacity);
        state->rootBorderBrush.Opacity(rootBorderOpacity);
        state->trayBrush.Opacity(trayOpacity);
        state->trayBorderBrush.Opacity(trayBorderOpacity);
        if (full) {
            full.Opacity(fullOpacity);
        }
        if (stockFull &&
            !ApplyCapturedBoxed(state, state->fullOpacityProperty,
                                stockFullOpacity)) {
            return false;
        }
    }

    if (windowsDefault) {
        RestoreOriginalVisualProperties(state);
        state->rootBrush.Opacity(0);
        state->rootBorderBrush.Opacity(0);
        state->trayBrush.Opacity(0);
        state->trayBorderBrush.Opacity(0);
        if (full) {
            full.Opacity(0);
        }
        if (auto line = state->customTopLine) {
            line.Visibility(Visibility::Collapsed);
        }
        if (auto glow = state->customTopGlow) {
            glow.Visibility(Visibility::Collapsed);
        }
        if (state->nativeFallbackActive) {
            ApplyNativeBackdrop(state->taskbarWnd, false);
            state->nativeFallbackActive = false;
        }
        state->appliedMode = mode;
        return true;
    } else {
        if (!presentation.ownsCustomGeometry) {
            if (!RestoreCapturedProperties(state)) {
                return false;
            }
        } else {
            if (!ApplyCustomVisualProperties(
                    state, mode == VisualMode::FullBar)) {
                return false;
            }
            double radius = fullBar ? settings.maximizedCornerRadius
                                    : settings.desktopCornerRadius;
            if (!ApplyCapturedBoxed(state, state->rootCornerRadiusProperty,
                                    CornerRadius{radius, radius, radius, radius})) {
                return false;
            }
            if (auto trayPill = state->trayPill.get()) {
                trayPill.CornerRadius({radius, radius, radius, radius});
            }
            if (!ApplyCapturedBoxed(state, state->trayCornerRadiusProperty,
                                    CornerRadius{radius, radius, radius, radius})) {
                return false;
            }
            double top = fullBar ? settings.maximizedTopInset
                                 : settings.desktopTopInset;
            double bottom = fullBar ? settings.maximizedBottomInset
                                    : settings.desktopBottomInset;
            if (!ApplyCapturedBoxed(state, state->rootMarginProperty,
                                    Thickness{0, top, 0, bottom}) ||
                !ApplyCapturedBoxed(state, state->trayMarginProperty,
                                    Thickness{12, top, 12, bottom})) {
                return false;
            }
            if (auto customFull = state->customFullBackground) {
                customFull.Margin(
                    {0, static_cast<double>(settings.maximizedTopInset), 0,
                     static_cast<double>(settings.maximizedBottomInset)});
                customFull.RadiusX(settings.maximizedCornerRadius);
                customFull.RadiusY(settings.maximizedCornerRadius);
            }
            RuntimeTrace(
                L"Root geometry mode=%d radius=%.1f margin=%.1f,%.1f",
                static_cast<int>(mode), root.CornerRadius().TopLeft,
                root.Margin().Top, root.Margin().Bottom);
        }
    }

    if (!adaptive_taskbar_morph::SynchronizeFullSurfaceBrush(
            mode, settings.adaptiveColor, state->configuredFullBrushAdaptive,
            [&](bool adaptive) {
                return ConfigureFullSurfaceBrushOnUiThread(state, settings, adaptive);
            })) {
        return false;
    }
    if (adaptive_taskbar_morph::HideNativeTaskbarStroke(mode) &&
        state->fullBackgroundStroke.get() &&
        !ApplyCapturedBoxed(state, state->fullStrokeOpacityProperty, 0.0)) {
        return false;
    }

    state->appliedMode = mode;
    if (!state->lastAdaptivePalette.has_value()) {
        auto latest = GetLatestAdaptiveColors(state->monitor);
        if (latest) {
            state->lastAdaptivePalette = adaptive_taskbar_morph::SpatialPalette{
                .left = adaptive_taskbar_morph::RgbColor{latest->left.R, latest->left.G, latest->left.B},
                .center = adaptive_taskbar_morph::RgbColor{latest->center.R, latest->center.G, latest->center.B},
                .right = adaptive_taskbar_morph::RgbColor{latest->right.R, latest->right.G, latest->right.B},
            };
        }
    }
    if (state->lastAdaptivePalette.has_value()) {
        auto decision = state->contrastController.Update(
            *state->lastAdaptivePalette, mode, settings.foregroundOverride);
        ApplyContrastDecision(state, decision);
    }

    ApplyTopLineState(state, mode, settings);

    int effectiveDuration = GetEffectiveAnimationDurationMs(settings);
    bool doAnimation = animate && effectiveDuration > 0;
    if (!doAnimation) {
        state->rootBrush.Opacity(localTarget);
        state->rootBorderBrush.Opacity(localTarget);
        state->trayBrush.Opacity(localTarget);
        state->trayBorderBrush.Opacity(localTarget);
        if (full) {
            full.Opacity(fullTarget);
        } else {
            ApplyNativeBackdrop(state->taskbarWnd, fullBar);
            state->nativeFallbackActive = fullBar;
        }
        if (stockFull &&
            !ApplyCapturedBoxed(state, state->fullOpacityProperty,
                                stockFullTarget)) {
            return false;
        }
        state->appliedMode = mode;
        return true;
    }

    wuxa::Storyboard storyboard;
    AddOpacityAnimation(storyboard, state->rootBrush,
                        state->rootBrush.Opacity(), localTarget, effectiveDuration);
    AddOpacityAnimation(storyboard, state->rootBorderBrush,
                        state->rootBorderBrush.Opacity(), localTarget, effectiveDuration);
    AddOpacityAnimation(storyboard, state->trayBrush,
                        state->trayBrush.Opacity(), localTarget, effectiveDuration);
    AddOpacityAnimation(storyboard, state->trayBorderBrush,
                        state->trayBorderBrush.Opacity(), localTarget, effectiveDuration);
    if (full) {
        AddOpacityAnimation(storyboard, full, full.Opacity(), fullTarget, effectiveDuration);
    } else {
        ApplyNativeBackdrop(state->taskbarWnd, fullBar);
        state->nativeFallbackActive = fullBar;
    }
    if (stockFull) {
        if (!ApplyCapturedBoxed(state, state->fullOpacityProperty,
                                stockFull.Opacity())) {
            return false;
        }
        AddOpacityAnimation(
            storyboard, stockFull, stockFull.Opacity(), stockFullTarget, effectiveDuration);
    }
    state->storyboard = storyboard;
    state->appliedMode = mode;
    storyboard.Begin();
    return true;
}

void ScheduleVisualState(const std::shared_ptr<TaskbarVisualState>& state,
                         adaptive_taskbar_morph::VisualMode mode,
                         bool animate) {
    if (!g_conflictStateMachine.AreVisualWritesAllowed()) {
        return;
    }
    auto root = state->rootGrid.get();
    if (!root) {
        return;
    }
    auto dispatcher = root.Dispatcher();
    if (dispatcher.HasThreadAccess()) {
        ApplyVisualStateOnUiThread(state, mode, animate);
        return;
    }
    std::weak_ptr<TaskbarVisualState> weakState = state;
    dispatcher.RunAsync(
        winrt::Windows::UI::Core::CoreDispatcherPriority::Normal,
        [weakState, mode, animate]() {
            if (auto state = weakState.lock()) {
                ApplyVisualStateOnUiThread(state, mode, animate);
            }
        });
}

void UpdateVisualsForMonitor(HMONITOR monitor, bool animate) {
    auto mode = GetVisualMode(monitor, GetSettingsSnapshot());
    std::vector<std::shared_ptr<TaskbarVisualState>> visuals;
    {
        std::lock_guard lock(g_visualsMutex);
        visuals = g_visuals;
    }
    for (auto& state : visuals) {
        if (state->monitor == monitor) {
            ScheduleVisualState(state, mode, animate);
        }
    }
}

void UpdateAllVisuals(bool animate) {
    std::vector<std::shared_ptr<TaskbarVisualState>> visuals;
    {
        std::lock_guard lock(g_visualsMutex);
        visuals = g_visuals;
    }
    auto settings = GetSettingsSnapshot();
    for (auto& state : visuals) {
        ScheduleVisualState(
            state, GetVisualMode(state->monitor, settings), animate);
    }
}

bool EnforceFullBackgroundGeometry(
    const std::shared_ptr<TaskbarVisualState>& state) {
    if (auto control = state->fullBackgroundControl.get()) {
        if (!ApplyCapturedBoxed(state, state->fullControlMarginProperty,
                                Thickness{0, 0, 0, 0}) ||
            !ApplyCapturedBoxed(
                state, state->fullControlCornerRadiusProperty,
                CornerRadius{0, 0, 0, 0})) {
            return false;
        }
    }
    if (state->fullBackgroundParent.get() &&
        (!ClearCapturedValue(state, state->fullParentBackgroundProperty) ||
         !ApplyCapturedBoxed(state, state->fullParentMarginProperty,
                             Thickness{0, 0, 0, 0}))) {
        return false;
    }
    if (state->fullBackgroundStroke.get() &&
        !ApplyCapturedBoxed(state, state->fullStrokeOpacityProperty, 0.0)) {
        return false;
    }
    if (state->fullBackground.get() &&
        (!ApplyCapturedBoxed(state, state->fullMarginProperty,
                             Thickness{0, 0, 0, 0}) ||
         !ApplyCapturedBoxed(state, state->fullRadiusXProperty, 0.0) ||
         !ApplyCapturedBoxed(state, state->fullRadiusYProperty, 0.0))) {
        return false;
    }
    return true;
}

void UpdateDesktopPillGeometry(
    const std::shared_ptr<TaskbarVisualState>& state) {
    auto writeLease = g_conflictStateMachine.TryAcquireVisualWriteLease();
    if (!writeLease) {
        return;
    }
    auto root = state->rootGrid.get();
    auto pill = state->desktopPill.get();
    if (!root || !pill) {
        return;
    }

    double left = root.ActualWidth();
    double right = 0;
    int visibleChildren = 0;
    for (auto it = state->desktopActiveElements.begin();
         it != state->desktopActiveElements.end();) {
        auto child = it->second.get();
        if (!child) {
            it = state->desktopActiveElements.erase(it);
            continue;
        }
        ++it;

        if (!child || child.Visibility() != Visibility::Visible ||
            child.Opacity() <= 0.01 || child.ActualWidth() <= 0.5 ||
            child.ActualHeight() <= 0.5) {
            continue;
        }

        std::optional<wf::Rect> bounds;
        try {
            auto transform = child.TransformToVisual(root);
            bounds = transform.TransformBounds(
                {0, 0, static_cast<float>(child.ActualWidth()),
                 static_cast<float>(child.ActualHeight())});
        } catch (...) {
        }
        if (!bounds) {
            continue;
        }

        double childLeft =
            std::max(0.0, static_cast<double>(bounds->X));
        double childRight =
            std::min(root.ActualWidth(),
                     static_cast<double>(bounds->X + bounds->Width));
        if (childRight <= childLeft) {
            continue;
        }

        left = std::min(left, childLeft);
        right = std::max(right, childRight);
        visibleChildren++;
    }

    bool membershipChanged =
        state->desktopVisibleItemCount != visibleChildren;
    if (membershipChanged) {
        RuntimeTrace(
            L"Desktop repeater lifecycle active=%zu visible=%d left=%.1f "
            L"right=%.1f",
            state->desktopActiveElements.size(), visibleChildren,
            visibleChildren ? left : 0,
            visibleChildren ? right : 0);
        state->desktopVisibleItemCount = visibleChildren;
    }

    if (visibleChildren && right > left) {
        constexpr double horizontalPadding = 10;
        double pillLeft = std::max(0.0, left - horizontalPadding);
        double pillRight =
            std::min(root.ActualWidth(), right + horizontalPadding);
        double pillWidth = pillRight - pillLeft;
        bool hadValidGeometry = state->desktopPillGeometryValid;
        bool changed =
            !state->desktopPillGeometryValid ||
            std::abs(state->desktopPillLeft - pillLeft) > 0.5 ||
            std::abs(state->desktopPillWidth - pillWidth) > 0.5;
        if (!changed) {
            return;
        }

        auto settings = GetSettingsSnapshot();
        bool animate =
            settings.enabledAnimation && state->desktopPillGeometryValid &&
            pill.Visibility() == Visibility::Visible;
        double previousLeft = state->desktopPillLeft;
        double previousWidth = state->desktopPillWidth;
        if (state->desktopGeometryStoryboard) {
            state->desktopGeometryStoryboard.Stop();
            state->desktopGeometryStoryboard = nullptr;
        }

        pill.HorizontalAlignment(HorizontalAlignment::Left);
        pill.Width(pillWidth);
        pill.Margin({pillLeft, 0, 0, 0});
        pill.Visibility(Visibility::Visible);
        if (animate && state->desktopPillTransform) {
            state->desktopPillTransform.X(0);
            wuxa::Storyboard storyboard;
            auto duration = DurationHelper::FromTimeSpan(
                std::chrono::milliseconds(160));
            wuxa::CubicEase easing;
            easing.EasingMode(wuxa::EasingMode::EaseOut);

            wuxa::DoubleAnimation widthAnimation;
            widthAnimation.From(previousWidth);
            widthAnimation.To(pillWidth);
            widthAnimation.Duration(duration);
            widthAnimation.EnableDependentAnimation(true);
            widthAnimation.EasingFunction(easing);
            wuxa::Storyboard::SetTarget(widthAnimation, pill);
            wuxa::Storyboard::SetTargetProperty(widthAnimation, L"Width");
            storyboard.Children().Append(widthAnimation);

            wuxa::DoubleAnimation positionAnimation;
            positionAnimation.From(previousLeft - pillLeft);
            positionAnimation.To(0.0);
            positionAnimation.Duration(duration);
            positionAnimation.EasingFunction(easing);
            wuxa::Storyboard::SetTarget(positionAnimation,
                                        state->desktopPillTransform);
            wuxa::Storyboard::SetTargetProperty(positionAnimation, L"X");
            storyboard.Children().Append(positionAnimation);
            state->desktopGeometryStoryboard = storyboard;
            storyboard.Begin();
        }

        state->desktopPillLeft = pillLeft;
        state->desktopPillWidth = pillWidth;
        state->desktopPillGeometryValid = true;
        if (membershipChanged || !hadValidGeometry) {
            RuntimeTrace(
                L"Desktop pill bounds children=%d left=%.1f right=%.1f "
                L"width=%.1f",
                visibleChildren, left, right, pillWidth);
        }
    } else if (!state->desktopPillGeometryValid) {
        pill.Visibility(Visibility::Collapsed);
    }
}

void ScheduleDesktopPillGeometryUpdate(
    const std::shared_ptr<TaskbarVisualState>& state) {
    if (state->desktopGeometryUpdatePending || g_unloading) {
        return;
    }
    auto root = state->rootGrid.get();
    if (!root) {
        return;
    }
    state->desktopGeometryUpdatePending = true;
    std::weak_ptr<TaskbarVisualState> weakState = state;
    try {
        root.Dispatcher().RunAsync(
            winrt::Windows::UI::Core::CoreDispatcherPriority::Low,
            [weakState]() {
                if (auto state = weakState.lock()) {
                    state->desktopGeometryUpdatePending = false;
                    if (!g_unloading) {
                        UpdateDesktopPillGeometry(state);
                    }
                }
            });
    } catch (...) {
        state->desktopGeometryUpdatePending = false;
    }
}

void RegisterDesktopRepeaterElement(
    const std::shared_ptr<TaskbarVisualState>& state,
    FrameworkElement const& element,
    bool scheduleUpdate) {
    auto writeLease = g_conflictStateMachine.TryAcquireVisualWriteLease();
    if (!writeLease) {
        return;
    }
    if (!element) {
        return;
    }
    state->desktopActiveElements[winrt::get_abi(element)] =
        winrt::make_weak(element);
    DiscoverForegroundTargets(element, state->foregroundRegistry);
    auto ownership = state->contrastController.CurrentOwnership();
    if (ownership == adaptive_taskbar_morph::ForegroundOwnership::OwnLight) {
        if (!state->lightForegroundBrush) {
            state->lightForegroundBrush = wuxm::SolidColorBrush(
                winrt::Windows::UI::Color{255, 255, 255, 255});
        }
        state->foregroundRegistry.Apply(state->lightForegroundBrush);
    } else if (ownership == adaptive_taskbar_morph::ForegroundOwnership::OwnDark) {
        if (!state->darkForegroundBrush) {
            state->darkForegroundBrush = wuxm::SolidColorBrush(
                winrt::Windows::UI::Color{255, 16, 18, 24});
        }
        state->foregroundRegistry.Apply(state->darkForegroundBrush);
    }
    RuntimeTrace(L"Desktop element prepared active=%zu targets=%zu",
                 state->desktopActiveElements.size(),
                 state->foregroundRegistry.TargetCount());
    if (scheduleUpdate) {
        ScheduleDesktopPillGeometryUpdate(state);
    }
}

void ClearDesktopRepeaterElement(
    const std::shared_ptr<TaskbarVisualState>& state,
    FrameworkElement const& element) {
    auto writeLease = g_conflictStateMachine.TryAcquireVisualWriteLease();
    if (!writeLease) {
        return;
    }
    if (!element) {
        return;
    }
    state->desktopActiveElements.erase(winrt::get_abi(element));
    RuntimeTrace(L"Desktop element clearing active=%zu",
                 state->desktopActiveElements.size());
    ScheduleDesktopPillGeometryUpdate(state);
}

void UpdateTrayPillGeometryCore(
    const std::shared_ptr<TaskbarVisualState>& state) {
    auto writeLease = g_conflictStateMachine.TryAcquireVisualWriteLease();
    if (!writeLease) {
        return;
    }
    auto tray = state->trayGrid.get();
    auto layer = state->trayPillLayer.get();
    auto pill = state->trayPill.get();
    if (!tray || !layer || !pill || tray.ActualWidth() <= 0 ||
        tray.ActualHeight() <= 0) {
        return;
    }

    double left = tray.ActualWidth();
    double right = 0;
    int visibleChildren = 0;
    FrameworkElement notificationCenterButton{nullptr};
    FrameworkElement showDesktopStack{nullptr};
    for (auto childObject : tray.Children()) {
        auto child = childObject.try_as<FrameworkElement>();
        if (!child || winrt::get_abi(child) == winrt::get_abi(layer)) {
            continue;
        }
        if (child.Name() == L"ShowDesktopStack") {
            showDesktopStack = child;
            continue;
        }
        if (child.Name() == L"NotificationCenterButton") {
            notificationCenterButton = child;
        }
        if (
            child.Visibility() != Visibility::Visible ||
            child.ActualWidth() <= 0 || child.ActualHeight() <= 0) {
            continue;
        }
        auto bounds = GetBoundsRelativeTo(child, tray);
        if (!bounds) {
            continue;
        }
        double childLeft =
            std::max(0.0, static_cast<double>(bounds->X));
        double childRight =
            std::min(tray.ActualWidth(),
                     static_cast<double>(bounds->X + bounds->Width));
        if (childRight <= childLeft) {
            continue;
        }
        left = std::min(left, childLeft);
        right = std::max(right, childRight);
        visibleChildren++;
    }

    if (!visibleChildren || right <= left) {
        state->trayPillGeometryValid = false;
        pill.Visibility(Visibility::Collapsed);
        return;
    }

    const wchar_t* rightAnchor = L"child-union";
    if (notificationCenterButton) {
        auto hoverBorder = FindDescendant(
            notificationCenterButton, [](FrameworkElement const& element) {
                return element.Name() == L"BackgroundBorder";
            });
        auto hoverBounds = GetBoundsRelativeTo(hoverBorder, tray);
        if (hoverBounds) {
            double hoverRight =
                std::clamp(static_cast<double>(hoverBounds->X +
                                               hoverBounds->Width),
                           0.0, tray.ActualWidth());
            if (hoverRight > left) {
                right = hoverRight;
                rightAnchor = L"clock-background";
            }
        } else {
            auto contentPresenter = FindDescendant(
                notificationCenterButton,
                [](FrameworkElement const& element) {
                    return element.Name() == L"ContentPresenter";
                });
            auto contentBounds =
                GetBoundsRelativeTo(contentPresenter, tray);
            if (contentBounds) {
                double contentRight =
                    std::clamp(static_cast<double>(contentBounds->X +
                                                   contentBounds->Width),
                               0.0, tray.ActualWidth());
                if (contentRight > left) {
                    right = contentRight;
                    rightAnchor = L"clock-content";
                }
            }
        }
    }

    auto showDesktopBounds = GetBoundsRelativeTo(showDesktopStack, tray);
    if (showDesktopBounds) {
        double showDesktopLeft =
            std::clamp(static_cast<double>(showDesktopBounds->X), 0.0,
                       tray.ActualWidth());
        if (showDesktopLeft > left && showDesktopLeft < right) {
            right = showDesktopLeft;
            rightAnchor = L"show-desktop-cap";
        }
    }

    if (right <= left) {
        state->trayPillGeometryValid = false;
        pill.Visibility(Visibility::Collapsed);
        return;
    }

    constexpr double horizontalPadding = 8;
    double pillLeft = left - horizontalPadding;
    double pillWidth = right - left + horizontalPadding * 2;
    double pillHeight = tray.ActualHeight();
    bool changed =
        !state->trayPillGeometryValid ||
        pill.Visibility() != Visibility::Visible ||
        std::abs(state->trayPillLeft - pillLeft) > 0.5 ||
        std::abs(state->trayPillWidth - pillWidth) > 0.5 ||
        std::abs(state->trayPillHeight - pillHeight) > 0.5;
    if (!changed) {
        return;
    }

    wuxc::Canvas::SetLeft(pill, pillLeft);
    wuxc::Canvas::SetTop(pill, 0);
    pill.Width(pillWidth);
    pill.Height(pillHeight);
    pill.Visibility(Visibility::Visible);
    state->trayPillLeft = pillLeft;
    state->trayPillWidth = pillWidth;
    state->trayPillHeight = pillHeight;
    state->trayPillGeometryValid = true;
    RuntimeTrace(
        L"Tray pill bounds children=%d left=%.1f right=%.1f width=%.1f "
        L"anchor=%s",
        visibleChildren, left, right, pillWidth, rightAnchor);
}

void UpdateTrayPillGeometry(
    const std::shared_ptr<TaskbarVisualState>& state) {
    try {
        UpdateTrayPillGeometryCore(state);
    } catch (...) {
        RuntimeTrace(L"Tray pill geometry failed: %08X",
                     winrt::to_hresult());
    }
}

void ScheduleTrayPillGeometryUpdate(
    const std::shared_ptr<TaskbarVisualState>& state) {
    if (state->trayGeometryUpdatePending || g_unloading) {
        return;
    }
    auto tray = state->trayGrid.get();
    if (!tray) {
        return;
    }
    state->trayGeometryUpdatePending = true;
    std::weak_ptr<TaskbarVisualState> weakState = state;
    try {
        tray.Dispatcher().RunAsync(
            winrt::Windows::UI::Core::CoreDispatcherPriority::Low,
            [weakState]() {
                if (auto state = weakState.lock()) {
                    if (!g_unloading) {
                        UpdateTrayPillGeometry(state);
                    }
                    state->trayGeometryUpdatePending = false;
                }
            });
    } catch (...) {
        state->trayGeometryUpdatePending = false;
    }
}

bool ConfigureVisualStateOnUiThread(
    const std::shared_ptr<TaskbarVisualState>& state) {
    auto writeLease = g_conflictStateMachine.TryAcquireVisualWriteLease();
    if (!writeLease) {
        return false;
    }
    RuntimeTrace(L"ConfigureVisualState begin monitor=%p", state->monitor);
    auto root = state->rootGrid.get();
    auto tray = state->trayGrid.get();
    if (!root || !tray || !g_conflictStateMachine.AreVisualWritesAllowed()) {
        RuntimeTrace(
            L"ConfigureVisualState aborted: root=%d tray=%d writesAllowed=%d",
            !!root, !!tray, g_conflictStateMachine.AreVisualWritesAllowed());
        return false;
    }
    auto settings = GetSettingsSnapshot();
    auto mode = GetVisualMode(state->monitor, settings);
    wchar_t visualValue[192];
    _snwprintf_s(
        visualValue, ARRAYSIZE(visualValue), _TRUNCATE,
        L"background=#%02X%02X%02X opacity=%.3f blur=%.1f",
        settings.desktopTintColor.R, settings.desktopTintColor.G,
        settings.desktopTintColor.B, settings.desktopTintOpacity,
        static_cast<double>(settings.blurAmount));
    if (!EnsureAllowedTaskbarTarget(
            state, L"XamlCompositionBrush", visualValue,
            L"ConfigureVisualStateOnUiThread.RootGrid",
            winrt::get_abi(root)) ||
        !EnsureAllowedTaskbarTarget(
            state, L"XamlCompositionBrush", visualValue,
            L"ConfigureVisualStateOnUiThread.SystemTrayFrameGrid",
            winrt::get_abi(tray))) {
        return false;
    }
    auto previousRootBrushController =
        std::move(state->rootBrushController);
    auto previousTrayBrushController =
        std::move(state->trayBrushController);

    UIElement rootBrushHost = root;
    if (auto pill = state->desktopPill.get()) {
        rootBrushHost = pill;
    }
    auto rootGlass = MakeCompositionGlassBrush(
        rootBrushHost, settings.desktopTintColor,
        settings.desktopTintOpacity, settings.blurAmount, false,
        settings.desktopTintColor);
    state->rootBrush = rootGlass.brush;
    state->rootBrushController = std::move(rootGlass.controller);

    UIElement trayBrushHost = tray;
    if (auto trayPill = state->trayPill.get()) {
        trayBrushHost = trayPill;
    }
    auto trayGlass = MakeCompositionGlassBrush(
        trayBrushHost, settings.desktopTintColor,
        settings.desktopTintOpacity, settings.blurAmount, false,
        settings.desktopTintColor);
    state->trayBrush = trayGlass.brush;
    state->trayBrushController = std::move(trayGlass.controller);
    state->rootBorderBrush = MakeBorderBrush();
    state->trayBorderBrush = MakeBorderBrush();

    if (auto pill = state->desktopPill.get()) {
        pill.Background(state->rootBrush);
        pill.BorderBrush(state->rootBorderBrush);
        pill.BorderThickness({1, 1, 1, 1});
        double radius = settings.desktopCornerRadius;
        pill.CornerRadius({radius, radius, radius, radius});
        UpdateDesktopPillGeometry(state);
    }
    double radius = settings.desktopCornerRadius;

    if (auto trayPill = state->trayPill.get()) {
        trayPill.Background(state->trayBrush);
        trayPill.BorderBrush(state->trayBorderBrush);
        trayPill.BorderThickness({1, 1, 1, 1});
        trayPill.CornerRadius({radius, radius, radius, radius});
        UpdateTrayPillGeometry(state);
    }

    state->configuredFullBrushAdaptive.reset();

    if (!ApplyVisualStateOnUiThread(
            state, mode, false)) {
        return false;
    }
    (void)previousRootBrushController;
    (void)previousTrayBrushController;
    RuntimeTrace(L"ConfigureVisualState complete full=%d",
                 !!state->fullBackground.get());
    return true;
}

void RegisterTaskbarVisuals(FrameworkElement const& trigger) {
    RuntimeTrace(L"RegisterTaskbarVisuals begin trigger=%d", !!trigger);
    if (g_unloading || !trigger || !trigger.XamlRoot()) {
        RuntimeTrace(L"Register aborted: unloading=%d xamlRoot=%d",
                     g_unloading.load(), trigger && !!trigger.XamlRoot());
        return;
    }
    auto writeLease = g_conflictStateMachine.TryAcquireVisualWriteLease();
    if (!writeLease) {
        RuntimeTrace(L"Register aborted: fail-safe active or pending");
        return;
    }
    HMONITOR monitor = MonitorFromElement(trigger);
    if (!monitor) {
        RuntimeTrace(L"Register aborted: monitor not resolved");
        DebugLog(L"Could not resolve monitor from taskbar element");
        return;
    }

    auto xamlContent =
        trigger.XamlRoot().Content().try_as<FrameworkElement>();
    if (!xamlContent) {
        RuntimeTrace(L"Register aborted: XamlRoot content missing");
        return;
    }

    std::shared_ptr<TaskbarVisualState> existingStateForXamlRoot;
    void* triggerXamlRootAbi = winrt::get_abi(trigger.XamlRoot());
    {
        std::lock_guard lock(g_visualsMutex);
        for (auto it = g_visuals.begin(); it != g_visuals.end();) {
            auto existingRoot = (*it)->rootGrid.get();
            if (!existingRoot) {
                it = g_visuals.erase(it);
                continue;
            }
            try {
                auto existingXamlRoot = existingRoot.XamlRoot();
                if ((*it)->monitor == monitor && existingXamlRoot &&
                    winrt::get_abi(existingXamlRoot) ==
                        triggerXamlRootAbi) {
                    existingStateForXamlRoot = *it;
                    break;
                }
            } catch (...) {
            }
            ++it;
        }
    }
    if (existingStateForXamlRoot) {
        if (!EnsureAllowedTaskbarTarget(
                existingStateForXamlRoot, L"XamlVisualMutation",
                L"refresh existing taskbar geometry",
                L"RegisterTaskbarVisuals.ExistingXamlRoot",
                winrt::get_abi(xamlContent))) {
            return;
        }
        auto mode = GetVisualMode(
            existingStateForXamlRoot->monitor, GetSettingsSnapshot());
        auto presentation =
            adaptive_taskbar_morph::ResolveVisualPresentation(mode);
        UpdateDesktopPillGeometry(existingStateForXamlRoot);
        UpdateTrayPillGeometry(existingStateForXamlRoot);
        if (presentation.showFullSurface &&
            presentation.ownsCustomGeometry) {
            EnforceFullBackgroundGeometry(existingStateForXamlRoot);
        }
        ApplyVisualStateOnUiThread(
            existingStateForXamlRoot, mode, false);
        RuntimeTrace(
            L"Existing taskbar geometry refreshed fast mode=%d",
            static_cast<int>(mode));
        return;
    }

    auto taskbarFrame = FindDescendant(
        xamlContent, [](FrameworkElement const& element) {
            return winrt::get_class_name(element) == L"Taskbar.TaskbarFrame";
        });
    if (!taskbarFrame) {
        RuntimeTrace(L"Register aborted: TaskbarFrame missing");
        return;
    }

    auto root = FindDescendant(
                    taskbarFrame, [](FrameworkElement const& element) {
                        return element.Name() == L"RootGrid";
                    })
                    .try_as<wuxc::Grid>();
    auto tray = FindDescendant(
                    xamlContent, [](FrameworkElement const& element) {
                        return element.Name() == L"SystemTrayFrameGrid";
                    })
                    .try_as<wuxc::Panel>();
    auto taskbarRepeater = FindDescendant(
        taskbarFrame, [](FrameworkElement const& element) {
            return element.Name() == L"TaskbarFrameRepeater";
        });
    auto backgroundControl = FindDescendant(
        xamlContent, [](FrameworkElement const& element) {
            return element.Name() == L"BackgroundControl" &&
                   winrt::get_class_name(element) ==
                       L"Taskbar.TaskbarBackground";
        });
    auto fullControl = backgroundControl.try_as<wuxc::Control>();
    auto full = backgroundControl
                    ? FindDescendant(
                          backgroundControl,
                          [](FrameworkElement const& element) {
                              return element.Name() == L"BackgroundFill";
                          })
                          .try_as<wuxs::Rectangle>()
                    : nullptr;
    auto fullStroke =
        backgroundControl
            ? FindDescendant(
                  backgroundControl,
                  [](FrameworkElement const& element) {
                      return element.Name() == L"BackgroundStroke";
                  })
                  .try_as<wuxs::Rectangle>()
            : nullptr;
    auto fullParent =
        full ? wuxm::VisualTreeHelper::GetParent(full).try_as<wuxc::Grid>()
             : nullptr;
    if (!root || !tray || !taskbarRepeater) {
        RuntimeTrace(
            L"Register aborted: root=%d tray=%d repeater=%d "
            L"backgroundControl=%d full=%d",
            !!root, !!tray, !!taskbarRepeater, !!backgroundControl, !!full);
        DebugLog(L"Taskbar visual targets are incomplete");
        return;
    }

    void* rootAbi = winrt::get_abi(root);
    std::shared_ptr<TaskbarVisualState> existingState;
    {
        std::lock_guard lock(g_visualsMutex);
        for (auto it = g_visuals.begin(); it != g_visuals.end();) {
            auto existingRoot = (*it)->rootGrid.get();
            if (!existingRoot) {
                it = g_visuals.erase(it);
            } else {
                if (winrt::get_abi(existingRoot) == rootAbi) {
                    existingState = *it;
                    break;
                }
                ++it;
            }
        }
    }
    if (existingState) {
        if (!EnsureAllowedTaskbarTarget(
                existingState, L"XamlVisualMutation",
                L"refresh existing taskbar geometry",
                L"RegisterTaskbarVisuals.ExistingRootGrid", rootAbi)) {
            return;
        }
        DiscoverForegroundTargets(root, existingState->foregroundRegistry);
        DiscoverForegroundTargets(tray, existingState->foregroundRegistry);
        UpdateDesktopPillGeometry(existingState);
        UpdateTrayPillGeometry(existingState);
        auto mode = GetVisualMode(
            existingState->monitor, GetSettingsSnapshot());
        auto presentation =
            adaptive_taskbar_morph::ResolveVisualPresentation(mode);
        if (presentation.showFullSurface &&
            presentation.ownsCustomGeometry) {
            EnforceFullBackgroundGeometry(existingState);
        }
        ApplyVisualStateOnUiThread(existingState, mode, false);
        RuntimeTrace(L"Existing taskbar geometry refreshed mode=%d targets=%zu",
                     static_cast<int>(mode),
                     existingState->foregroundRegistry.TargetCount());
        return;
    }

    HWND taskbarWnd = GetTaskbarForMonitor(monitor);
    if (!ValidateWindowOperation(
            L"XamlVisualRegistration", taskbarWnd,
            L"capture taskbar XAML visual tree",
            L"RegisterTaskbarVisuals.NewState", rootAbi)) {
        return;
    }

    auto state = std::make_shared<TaskbarVisualState>();
    state->monitor = monitor;
    state->taskbarWnd = taskbarWnd;
    state->rootGrid = winrt::make_weak(root);
    state->trayGrid = winrt::make_weak(tray);
    state->taskbarRepeater = winrt::make_weak(taskbarRepeater);
    if (fullControl) {
        state->fullBackgroundControl = winrt::make_weak(fullControl);
    }
    if (full) {
        state->fullBackground = winrt::make_weak(full);
        state->originalFullOpacity = full.Opacity();
    }
    if (fullParent) {
        state->fullBackgroundParent = winrt::make_weak(fullParent);
    }
    if (fullStroke) {
        state->fullBackgroundStroke = winrt::make_weak(fullStroke);
    }
    if (!CaptureTaskbarProperties(state, root, tray, fullControl, full,
                                  fullParent, fullStroke)) {
        RuntimeTrace(L"Register aborted: a native property cannot be "
                     L"captured faithfully");
        return;
    }

    DiscoverForegroundTargets(root, state->foregroundRegistry);
    DiscoverForegroundTargets(tray, state->foregroundRegistry);
    RuntimeTrace(L"Initial foreground targets registered count=%zu",
                 state->foregroundRegistry.TargetCount());

    try {
    if (full && fullParent) {
        wuxs::Rectangle customFull;
        customFull.Name(L"AdaptiveTaskbarFullBar");
        customFull.IsHitTestVisible(false);
        customFull.HorizontalAlignment(HorizontalAlignment::Stretch);
        customFull.VerticalAlignment(VerticalAlignment::Stretch);
        customFull.Opacity(0);
        uint32_t fullIndex = 0;
        if (fullParent.Children().IndexOf(full, fullIndex)) {
            fullParent.Children().InsertAt(fullIndex + 1, customFull);
        } else {
            fullParent.Children().Append(customFull);
        }
        state->customFullBackground = customFull;

        wuxs::Rectangle customGlow;
        customGlow.Name(L"AdaptiveTaskbarTopGlow");
        customGlow.IsHitTestVisible(false);
        customGlow.HorizontalAlignment(HorizontalAlignment::Stretch);
        customGlow.VerticalAlignment(VerticalAlignment::Top);
        customGlow.Height(adaptive_taskbar_morph::kAdaptiveGlowHeight);
        customGlow.Visibility(Visibility::Collapsed);
        fullParent.Children().Append(customGlow);
        state->customTopGlow = customGlow;

        wuxs::Rectangle customLine;
        customLine.Name(L"AdaptiveTaskbarTopLine");
        customLine.IsHitTestVisible(false);
        customLine.HorizontalAlignment(HorizontalAlignment::Stretch);
        customLine.VerticalAlignment(VerticalAlignment::Top);
        customLine.Height(1.0);
        customLine.Visibility(Visibility::Collapsed);
        fullParent.Children().Append(customLine);
        state->customTopLine = customLine;
    }

    wuxc::Border desktopPill;
    desktopPill.Name(L"AdaptiveTaskbarDesktopPill");
    desktopPill.IsHitTestVisible(false);
    desktopPill.HorizontalAlignment(HorizontalAlignment::Left);
    desktopPill.VerticalAlignment(VerticalAlignment::Stretch);
    desktopPill.UseLayoutRounding(true);
    desktopPill.Visibility(Visibility::Collapsed);
    wuxm::TranslateTransform desktopPillTransform;
    desktopPill.RenderTransform(desktopPillTransform);
    root.Children().InsertAt(0, desktopPill);
    state->desktopPill = winrt::make_weak(desktopPill);
    state->desktopPillTransform = desktopPillTransform;

    wuxc::Canvas trayPillLayer;
    trayPillLayer.Name(L"AdaptiveTaskbarTrayPillLayer");
    trayPillLayer.IsHitTestVisible(false);
    trayPillLayer.HorizontalAlignment(HorizontalAlignment::Stretch);
    trayPillLayer.VerticalAlignment(VerticalAlignment::Stretch);
    if (auto trayGrid = tray.try_as<wuxc::Grid>()) {
        wuxc::Grid::SetColumnSpan(
            trayPillLayer,
            std::max<int32_t>(
                1, static_cast<int32_t>(trayGrid.ColumnDefinitions().Size())));
        wuxc::Grid::SetRowSpan(
            trayPillLayer,
            std::max<int32_t>(
                1, static_cast<int32_t>(trayGrid.RowDefinitions().Size())));
    }
    wuxc::Border trayPill;
    trayPill.Name(L"AdaptiveTaskbarTrayPill");
    trayPill.IsHitTestVisible(false);
    trayPill.UseLayoutRounding(true);
    trayPill.Visibility(Visibility::Collapsed);
    trayPillLayer.Children().Append(trayPill);
    tray.Children().InsertAt(0, trayPillLayer);
    state->trayPillLayer = winrt::make_weak(trayPillLayer);
    state->trayPill = winrt::make_weak(trayPill);
    std::weak_ptr<TaskbarVisualState> weakState = state;

    if (auto itemsRepeater =
            taskbarRepeater.try_as<muxc::ItemsRepeater>()) {
        state->desktopElementPreparedToken =
            itemsRepeater.ElementPrepared(
                [weakState](
                    muxc::ItemsRepeater const&,
                    muxc::ItemsRepeaterElementPreparedEventArgs const& args) {
                    if (auto state = weakState.lock();
                        state && !g_unloading) {
                        RegisterDesktopRepeaterElement(
                            state,
                            args.Element().try_as<FrameworkElement>(), true);
                    }
                });
        state->desktopElementPreparedRegistered = true;
        state->desktopElementClearingToken =
            itemsRepeater.ElementClearing(
                [weakState](
                    muxc::ItemsRepeater const&,
                    muxc::ItemsRepeaterElementClearingEventArgs const& args) {
                    if (auto state = weakState.lock();
                        state && !g_unloading) {
                        ClearDesktopRepeaterElement(
                            state,
                            args.Element().try_as<FrameworkElement>());
                    }
                });
        state->desktopElementClearingRegistered = true;

        auto source = itemsRepeater.ItemsSourceView();
        int count = source ? source.Count() : 0;
        for (int index = 0; index < count; index++) {
            RegisterDesktopRepeaterElement(
                state,
                itemsRepeater.TryGetElement(index)
                    .try_as<FrameworkElement>(),
                false);
        }
        RuntimeTrace(L"Desktop lifecycle seeded active=%zu source=%d",
                     state->desktopActiveElements.size(), count);
    } else {
        RuntimeTrace(L"TaskbarFrameRepeater is not an ItemsRepeater");
    }

    state->desktopLayoutUpdatedToken = root.LayoutUpdated(
        [weakState](winrt::Windows::Foundation::IInspectable const&,
                    winrt::Windows::Foundation::IInspectable const&) {
            if (auto state = weakState.lock(); state && !g_unloading) {
                CheckVisualPropertyDivergence(state);
                ScheduleDesktopPillGeometryUpdate(state);
            }
        });
    state->desktopLayoutUpdatedRegistered = true;
    state->trayLayoutUpdatedToken = tray.LayoutUpdated(
        [weakState](winrt::Windows::Foundation::IInspectable const&,
                    winrt::Windows::Foundation::IInspectable const&) {
            if (auto state = weakState.lock(); state && !g_unloading) {
                CheckVisualPropertyDivergence(state);
                ScheduleTrayPillGeometryUpdate(state);
            }
        });
    state->trayLayoutUpdatedRegistered = true;
    DebugLog(
        L"Targets root=%.1fx%.1f tray=%.1fx%.1f control=%d "
        L"controlMargin=%.1f,%.1f,%.1f,%.1f controlRadius=%.1f "
        L"fill=%d fillRadius=%.1f,%.1f parent=%d parentRadius=%.1f",
        root.ActualWidth(), root.ActualHeight(), tray.ActualWidth(),
        tray.ActualHeight(), !!fullControl,
        fullControl ? fullControl.Margin().Left : 0,
        fullControl ? fullControl.Margin().Top : 0,
        fullControl ? fullControl.Margin().Right : 0,
        fullControl ? fullControl.Margin().Bottom : 0,
        fullControl ? fullControl.CornerRadius().TopLeft : 0, !!full,
        full ? full.RadiusX() : 0, full ? full.RadiusY() : 0, !!fullParent,
        fullParent ? fullParent.CornerRadius().TopLeft : 0);
    if (!ConfigureVisualStateOnUiThread(state)) {
        RuntimeTrace(L"Register rollback: visual configuration failed");
        RestoreVisualOnUiThread(state);
        return;
    }
    RequestAdaptiveSnapshot(kSnapshotReasonRegister);
    RuntimeTrace(
        L"Register complete root=%.1fx%.1f tray=%.1fx%.1f control=%d full=%d",
        root.ActualWidth(), root.ActualHeight(), tray.ActualWidth(),
        tray.ActualHeight(), !!fullControl, !!full);
    DebugLog(L"Registered taskbar visuals for monitor %p", monitor);
    {
        std::lock_guard lock(g_visualsMutex);
        g_visuals.push_back(state);
    }
    } catch (...) {
        auto error = winrt::to_hresult();
        RuntimeTrace(L"Register rollback after exception: %08X", error);
        RestoreVisualOnUiThread(state);
        Wh_Log(L"Taskbar visual registration failed: %08X", error);
    }
}

FrameworkElement GetFrameworkElementFromNative(void* pThis) {
    try {
        void* unknownPointer = reinterpret_cast<void**>(pThis) + 3;
        winrt::Windows::Foundation::IUnknown unknown;
        winrt::copy_from_abi(unknown, unknownPointer);
        return unknown.try_as<FrameworkElement>();
    } catch (...) {
        return nullptr;
    }
}

void QueueTaskbarScan(void* pThis) {
    static thread_local bool pending = false;
    if (pending || g_unloading) {
        return;
    }
    try {
        auto element = GetFrameworkElementFromNative(pThis);
        if (!element || !element.Dispatcher()) {
            RuntimeTrace(L"QueueTaskbarScan skipped: element=%d dispatcher=%d",
                         !!element, element && !!element.Dispatcher());
            return;
        }
        RuntimeTrace(L"QueueTaskbarScan queued class=%s name=%s",
                     winrt::get_class_name(element).c_str(),
                     element.Name().c_str());
        pending = true;
        auto weak = winrt::make_weak(element);
        element.Dispatcher().RunAsync(
            winrt::Windows::UI::Core::CoreDispatcherPriority::Low,
            [weak]() {
                pending = false;
                if (auto element = weak.get()) {
                    try {
                        RuntimeTrace(L"QueueTaskbarScan dispatch executing");
                        RegisterTaskbarVisuals(element);
                    } catch (...) {
                        RuntimeTrace(L"Taskbar scan exception: %08X",
                                     winrt::to_hresult());
                        Wh_Log(L"Taskbar scan failed: %08X",
                               winrt::to_hresult());
                    }
                }
            });
    } catch (...) {
        pending = false;
    }
}

using UpdateVisualStates_t = void(WINAPI*)(void*);
UpdateVisualStates_t TaskListButton_UpdateVisualStates_Original;
UpdateVisualStates_t ExperienceToggleButton_UpdateVisualStates_Original;

void WINAPI TaskListButton_UpdateVisualStates_Hook(void* pThis) {
    TaskListButton_UpdateVisualStates_Original(pThis);
    QueueTaskbarScan(pThis);
}

void WINAPI ExperienceToggleButton_UpdateVisualStates_Hook(void* pThis) {
    ExperienceToggleButton_UpdateVisualStates_Original(pThis);
    QueueTaskbarScan(pThis);
}

bool HookTaskbarViewSymbols(HMODULE module) {
    RuntimeTrace(L"HookTaskbarViewSymbols module=%p", module);
    WindhawkUtils::SYMBOL_HOOK hooks[] = {
        {{LR"(private: void __cdecl winrt::Taskbar::implementation::TaskListButton::UpdateVisualStates(void))"},
         &TaskListButton_UpdateVisualStates_Original,
         TaskListButton_UpdateVisualStates_Hook},
        {{LR"(private: void __cdecl winrt::Taskbar::implementation::ExperienceToggleButton::UpdateVisualStates(void))"},
         &ExperienceToggleButton_UpdateVisualStates_Original,
         ExperienceToggleButton_UpdateVisualStates_Hook,
         true},
    };
    bool result = HookSymbols(module, hooks, ARRAYSIZE(hooks));
    RuntimeTrace(L"HookTaskbarViewSymbols result=%d", result);
    return result;
}

HMODULE GetTaskbarViewModule() {
    HMODULE module = GetModuleHandle(L"Taskbar.View.dll");
    return module ? module : GetModuleHandle(L"ExplorerExtensions.dll");
}

using LoadLibraryExW_t = decltype(&LoadLibraryExW);
LoadLibraryExW_t LoadLibraryExW_Original;

HMODULE WINAPI LoadLibraryExW_Hook(LPCWSTR fileName,
                                   HANDLE file,
                                   DWORD flags) {
    HMODULE module = LoadLibraryExW_Original(fileName, file, flags);
    if (module && fileName) {
        adaptive_taskbar_morph::ConflictComponent comp =
            adaptive_taskbar_morph::ConflictComponent::None;
        if (adaptive_taskbar_morph::IsConflictingModuleName(fileName, &comp)) {
            TriggerRuntimeFailSafe(
                comp, std::wstring(L"Dynamic module load: ") + fileName);
        }
    }
    if (module && !g_taskbarViewDllLoaded &&
        GetTaskbarViewModule() == module &&
        !g_taskbarViewDllLoaded.exchange(true)) {
        if (HookTaskbarViewSymbols(module)) {
            Wh_ApplyHookOperations();
        }
    }
    return module;
}

enum WINDOWCOMPOSITIONATTRIB { WCA_ACCENT_POLICY = 19 };
enum ACCENT_STATE {
    ACCENT_ENABLE_GRADIENT = 1,
    ACCENT_ENABLE_TRANSPARENTGRADIENT = 2,
};
struct ACCENTPOLICY {
    ACCENT_STATE accentState;
    UINT accentFlags;
    COLORREF gradientColor;
    LONG animationId;
};
struct WINDOWCOMPOSITIONATTRIBDATA {
    WINDOWCOMPOSITIONATTRIB attrib;
    void* data;
    UINT size;
};
using SetWindowCompositionAttribute_t =
    BOOL(WINAPI*)(HWND, const WINDOWCOMPOSITIONATTRIBDATA*);
SetWindowCompositionAttribute_t pSetWindowCompositionAttribute;

void ApplyTaskbarCornerPreference(HWND hWnd, bool maximized) {
    if (!g_conflictStateMachine.AreVisualWritesAllowed()) {
        return;
    }
    const wchar_t* value =
        maximized ? L"DWMWCP_DONOTROUND" : L"DWMWCP_DEFAULT";
    if (!ValidateWindowOperation(
            L"DwmSetWindowAttribute(DWMWA_WINDOW_CORNER_PREFERENCE)", hWnd,
            value, L"ApplyTaskbarCornerPreference")) {
        return;
    }

    DWM_WINDOW_CORNER_PREFERENCE cornerPreference =
        maximized ? DWMWCP_DONOTROUND : DWMWCP_DEFAULT;
    HRESULT cornerResult = DwmSetWindowAttribute(
        hWnd, DWMWA_WINDOW_CORNER_PREFERENCE, &cornerPreference,
        sizeof(cornerPreference));
    RuntimeTrace(L"DWM corner preference visible=%d result=%08X",
                 maximized, cornerResult);
}

void ApplyNativeBackdrop(HWND hWnd, bool visible) {
    if (visible && !g_conflictStateMachine.AreVisualWritesAllowed()) {
        return;
    }
    const wchar_t* value =
        visible ? L"ACCENT_ENABLE_GRADIENT"
                : L"ACCENT_ENABLE_TRANSPARENTGRADIENT";
    if (!ValidateWindowOperation(
            L"SetWindowCompositionAttribute(WCA_ACCENT_POLICY)", hWnd,
            value, L"ApplyNativeBackdrop")) {
        return;
    }

    ApplyTaskbarCornerPreference(hWnd, visible);

    if (!pSetWindowCompositionAttribute) {
        return;
    }
    auto settings = GetSettingsSnapshot();
    auto color = settings.maximizedTintColor;
    BYTE alpha = visible ? 0xFF : 0;
    COLORREF gradient =
        color.R | (color.G << 8) | (color.B << 16) | (alpha << 24);
    ACCENTPOLICY policy{
        visible ? ACCENT_ENABLE_GRADIENT
                : ACCENT_ENABLE_TRANSPARENTGRADIENT,
        visible ? 0u : 0x13u, gradient, 0};
    WINDOWCOMPOSITIONATTRIBDATA data{WCA_ACCENT_POLICY, &policy,
                                     sizeof(policy)};
    BOOL result = pSetWindowCompositionAttribute(hWnd, &data);
    RuntimeTrace(
        L"[TaskbarMorph] OperationResult="
        L"SetWindowCompositionAttribute(WCA_ACCENT_POLICY) HWND=%p "
        L"Result=%d Caller=ApplyNativeBackdrop",
        hWnd, result);
}

using GetWindowBand_t = BOOL(WINAPI*)(HWND, DWORD*);
GetWindowBand_t pGetWindowBand;

bool IsMultitaskingViewWindow(HWND hWnd) {
    DWORD processId = 0;
    DWORD threadId = GetWindowThreadProcessId(hWnd, &processId);
    if (!threadId || processId != GetCurrentProcessId()) {
        return false;
    }
    if (pGetWindowBand) {
        DWORD band = 0;
        if (!pGetWindowBand(hWnd, &band) || band != 5) {
            return false;
        }
    }
    HANDLE thread =
        OpenThread(THREAD_QUERY_LIMITED_INFORMATION, FALSE, threadId);
    if (!thread) {
        return false;
    }
    PWSTR description = nullptr;
    bool result =
        SUCCEEDED(GetThreadDescription(thread, &description)) && description &&
        wcscmp(description, L"MultitaskingView") == 0;
    if (description) {
        LocalFree(description);
    }
    CloseHandle(thread);
    return result;
}

void ProcessMonitorChanges(const std::vector<MonitorState::Change>& changes) {
    if (IsSpecialViewActive()) {
        return;
    }
    for (const auto& change : changes) {
        DebugLog(L"Monitor %p scene=%d", change.monitor,
                 static_cast<int>(change.scene));
        RuntimeTrace(L"Monitor scene monitor=%p scene=%d",
                     change.monitor, static_cast<int>(change.scene));
        UpdateVisualsForMonitor(change.monitor, true);
    }
}

void UpdateSpecialViewReason(unsigned reason, bool active) {
    unsigned previous = active
                            ? g_specialViewReasons.fetch_or(
                                  reason, std::memory_order_acq_rel)
                            : g_specialViewReasons.fetch_and(
                                  ~reason, std::memory_order_acq_rel);
    unsigned current = active ? previous | reason : previous & ~reason;
    if ((previous == 0) != (current == 0)) {
        UpdateAllVisuals(true);
        if (current == 0) {
            RequestSceneReconcile(
                L"special-view-exit", kSnapshotReasonRestore,
                GetForegroundWindow());
        }
    }
}

const wchar_t* SceneObjectEventName(DWORD event) {
    switch (event) {
        case EVENT_OBJECT_CREATE:
            return L"create";
        case EVENT_OBJECT_DESTROY:
            return L"destroy";
        case EVENT_OBJECT_SHOW:
            return L"show";
        case EVENT_OBJECT_HIDE:
            return L"hide";
        case EVENT_OBJECT_LOCATIONCHANGE:
            return L"location";
        case EVENT_OBJECT_CLOAKED:
            return L"cloak";
        case EVENT_OBJECT_UNCLOAKED:
            return L"uncloak";
        default:
            return L"object";
    }
}

void CALLBACK WinEventProc(HWINEVENTHOOK,
                           DWORD event,
                           HWND hWnd,
                           LONG objectId,
                           LONG,
                           DWORD,
                           DWORD) {
    if (g_unloading || objectId != OBJID_WINDOW ||
        (GetWindowLong(hWnd, GWL_STYLE) & WS_CHILD) ||
        IsTaskbarWindow(hWnd)) {
        return;
    }

    if (IsMultitaskingViewWindow(hWnd)) {
        bool entering = event == EVENT_OBJECT_CREATE ||
                        event == EVENT_OBJECT_SHOW ||
                        event == EVENT_OBJECT_UNCLOAKED;
        bool leaving = event == EVENT_OBJECT_DESTROY ||
                       event == EVENT_OBJECT_HIDE ||
                       event == EVENT_OBJECT_CLOAKED;
        if (entering) {
            UpdateSpecialViewReason(kSpecialViewMultitasking, true);
        } else if (leaving) {
            UpdateSpecialViewReason(kSpecialViewMultitasking, false);
        }
        return;
    }

    bool wasTracked = g_monitorState.IsTracked(hWnd);
    HWND lastForeground =
        g_lastForegroundWindow.load(std::memory_order_acquire);
    std::vector<MonitorState::Change> changes;
    bool tracked = false;
    if (event == EVENT_OBJECT_DESTROY) {
        changes = g_monitorState.Remove(hWnd);
    } else if (event == EVENT_OBJECT_HIDE || event == EVENT_OBJECT_CLOAKED) {
        changes = g_monitorState.Update(hWnd, false, false, nullptr);
    } else {
        HMONITOR monitor =
            MonitorFromWindow(hWnd, MONITOR_DEFAULTTONEAREST);
        auto trackingState = GetWindowTrackingState(
            hWnd, monitor, GetSettingsSnapshot());
        tracked = trackingState.has_value();
        changes = g_monitorState.Update(
            hWnd, tracked, trackingState.value_or(false), monitor);
    }
    ProcessMonitorChanges(changes);
    bool currentForeground = GetForegroundWindow() == hWnd;
    bool leaving =
        event == EVENT_OBJECT_DESTROY || event == EVENT_OBJECT_HIDE ||
        event == EVENT_OBJECT_CLOAKED;
    bool entering =
        event == EVENT_OBJECT_CREATE || event == EVENT_OBJECT_SHOW ||
        event == EVENT_OBJECT_UNCLOAKED;
    bool sceneRelevant =
        leaving
            ? wasTracked || lastForeground == hWnd || currentForeground
            : entering
                  ? tracked || currentForeground
                  : event == EVENT_OBJECT_LOCATIONCHANGE
                        ? wasTracked || tracked || lastForeground == hWnd ||
                              currentForeground
                        : !changes.empty();
    if (sceneRelevant) {
        RequestSceneReconcile(
            SceneObjectEventName(event), kSnapshotReasonRestore, hWnd,
            lastForeground);
    }
}

void CALLBACK PeekEventProc(HWINEVENTHOOK,
                            DWORD event,
                            HWND hWnd,
                            LONG,
                            LONG,
                            DWORD,
                            DWORD) {
    bool entering = event == EVENT_SYSTEM_PEEKSTART;
    if (entering) {
        // If peek is associated with a specific window (such as hovering a taskbar thumbnail
        // to preview an application window/tab), this is an app thumbnail preview, NOT a desktop peek.
        // It must NOT force Scene::Desktop (which would collapse the taskbar into capsules).
        if (hWnd && hWnd != GetDesktopWindow() && hWnd != GetShellWindow() &&
            !IsTaskbarWindow(hWnd)) {
            UpdateSpecialViewReason(kSpecialViewPeek, false);
            return;
        }

        // Furthermore, check cursor position: if the cursor is not in the "Show Desktop" corner,
        // the user is hovering over taskbar buttons or thumbnails, NOT peeking at the desktop.
        POINT pt{};
        if (GetCursorPos(&pt)) {
            HWND taskbar = FindPrimaryTaskbar();
            RECT tbRect{};
            if (taskbar && GetWindowRect(taskbar, &tbRect)) {
                bool inShowDesktopCorner =
                    (pt.x >= tbRect.right - 24) &&
                    (pt.y >= tbRect.top) && (pt.y <= tbRect.bottom);
                if (!inShowDesktopCorner) {
                    UpdateSpecialViewReason(kSpecialViewPeek, false);
                    return;
                }
            } else {
                HMONITOR mon = MonitorFromPoint(pt, MONITOR_DEFAULTTONEAREST);
                MONITORINFO mi{sizeof(mi)};
                if (GetMonitorInfoW(mon, &mi)) {
                    bool inShowDesktopCorner =
                        (pt.x >= mi.rcMonitor.right - 24) &&
                        (pt.y >= mi.rcMonitor.bottom - 52);
                    if (!inShowDesktopCorner) {
                        UpdateSpecialViewReason(kSpecialViewPeek, false);
                        return;
                    }
                }
            }
        }
    }
    UpdateSpecialViewReason(kSpecialViewPeek, entering);
}

void CALLBACK ForegroundEventProc(HWINEVENTHOOK,
                                  DWORD,
                                  HWND hWnd,
                                  LONG,
                                  LONG,
                                  DWORD,
                                  DWORD) {
    if (g_unloading || !hWnd) {
        return;
    }
    bool taskbarForeground = IsTaskbarWindow(hWnd);
    WCHAR foregroundClass[64]{};
    GetClassName(hWnd, foregroundClass, ARRAYSIZE(foregroundClass));
    bool shellForeground =
        hWnd == GetShellWindow() ||
        _wcsicmp(foregroundClass, L"Progman") == 0 ||
        _wcsicmp(foregroundClass, L"WorkerW") == 0;
    if (taskbarForeground || shellForeground) {
        UpdateSpecialViewReason(
            kSpecialViewDesktop,
            !g_monitorState.HasVisibleTrackedWindow());
        return;
    }
    UpdateSpecialViewReason(kSpecialViewDesktop, false);
    HWND previousForeground =
        g_lastForegroundWindow.exchange(hWnd, std::memory_order_acq_rel);

    HMONITOR monitor =
        MonitorFromWindow(hWnd, MONITOR_DEFAULTTONEAREST);
    auto trackingState = GetWindowTrackingState(
        hWnd, monitor, GetSettingsSnapshot());
    bool tracked = trackingState.has_value();
    auto changes = g_monitorState.Update(
        hWnd, tracked, trackingState.value_or(false), monitor);
    if (tracked) {
        g_monitorState.MarkForeground(hWnd);
    }
    ProcessMonitorChanges(changes);
    RequestSceneReconcile(
        L"foreground", kSnapshotReasonForeground, hWnd,
        previousForeground);
}

void CALLBACK MinimizeEventProc(HWINEVENTHOOK,
                                DWORD event,
                                HWND hWnd,
                                LONG,
                                LONG,
                                DWORD,
                                DWORD) {
    if (g_unloading || !hWnd || IsTaskbarWindow(hWnd)) {
        return;
    }
    HMONITOR monitor =
        MonitorFromWindow(hWnd, MONITOR_DEFAULTTONEAREST);
    std::optional<bool> trackingState;
    if (event == EVENT_SYSTEM_MINIMIZEEND) {
        trackingState = GetWindowTrackingState(
            hWnd, monitor, GetSettingsSnapshot());
    }
    bool tracked = trackingState.has_value();
    auto changes = g_monitorState.Update(
        hWnd, tracked, trackingState.value_or(false), monitor);
    if (tracked && GetForegroundWindow() == hWnd) {
        g_monitorState.MarkForeground(hWnd);
    }
    ProcessMonitorChanges(changes);
    if (event == EVENT_SYSTEM_MINIMIZESTART) {
        // Resolve the newly revealed foreground after the worker's existing
        // coalescing delay instead of keeping the minimized window's tint.
        RequestSceneReconcile(
            L"minimize-start", kSnapshotReasonForeground, hWnd);
    } else if (event == EVENT_SYSTEM_MINIMIZEEND) {
        RequestSceneReconcile(
            L"minimize-end", kSnapshotReasonRestore, hWnd);
    }
}

void CALLBACK NameChangeEventProc(HWINEVENTHOOK,
                                  DWORD,
                                  HWND hWnd,
                                  LONG objectId,
                                  LONG,
                                  DWORD,
                                  DWORD) {
    if (g_unloading || objectId != OBJID_WINDOW || !hWnd ||
        hWnd != GetForegroundWindow() ||
        (GetWindowLong(hWnd, GWL_STYLE) & WS_CHILD) ||
        IsTaskbarWindow(hWnd)) {
        return;
    }
    HMONITOR monitor =
        MonitorFromWindow(hWnd, MONITOR_DEFAULTTONEAREST);
    auto settings = GetSettingsSnapshot();
    if (IsWindowCandidate(hWnd, settings) &&
        UsesAdaptiveFullBar(monitor, settings)) {
        RequestSceneReconcile(
            L"title", kSnapshotReasonTitle, hWnd);
    }
}

std::atomic<HANDLE> g_eventThread = nullptr;
HANDLE g_eventThreadReady = nullptr;

DWORD WINAPI EventThreadProc(void*) {
    MSG message;
    PeekMessage(&message, nullptr, WM_USER, WM_USER, PM_NOREMOVE);
    SetEvent(g_eventThreadReady);

    HWINEVENTHOOK objectHook1 =
        SetWinEventHook(EVENT_OBJECT_CREATE, EVENT_OBJECT_HIDE, nullptr,
                        WinEventProc, 0, 0, WINEVENT_OUTOFCONTEXT);
    HWINEVENTHOOK objectHook2 = SetWinEventHook(
        EVENT_OBJECT_LOCATIONCHANGE, EVENT_OBJECT_LOCATIONCHANGE, nullptr,
        WinEventProc, 0, 0, WINEVENT_OUTOFCONTEXT);
    HWINEVENTHOOK objectHook3 =
        SetWinEventHook(EVENT_OBJECT_CLOAKED, EVENT_OBJECT_UNCLOAKED, nullptr,
                        WinEventProc, 0, 0, WINEVENT_OUTOFCONTEXT);
    HWINEVENTHOOK peekHook =
        SetWinEventHook(EVENT_SYSTEM_PEEKSTART, EVENT_SYSTEM_PEEKEND, nullptr,
                        PeekEventProc, 0, 0, WINEVENT_OUTOFCONTEXT);
    HWINEVENTHOOK foregroundHook =
        SetWinEventHook(EVENT_SYSTEM_FOREGROUND, EVENT_SYSTEM_FOREGROUND,
                        nullptr, ForegroundEventProc, 0, 0,
                        WINEVENT_OUTOFCONTEXT);
    HWINEVENTHOOK minimizeHook =
        SetWinEventHook(EVENT_SYSTEM_MINIMIZESTART, EVENT_SYSTEM_MINIMIZEEND,
                        nullptr, MinimizeEventProc, 0, 0,
                        WINEVENT_OUTOFCONTEXT);
    HWINEVENTHOOK nameChangeHook =
        SetWinEventHook(EVENT_OBJECT_NAMECHANGE, EVENT_OBJECT_NAMECHANGE,
                        nullptr, NameChangeEventProc, 0, 0,
                        WINEVENT_OUTOFCONTEXT);

    while (GetMessage(&message, nullptr, 0, 0) > 0) {
        if (!message.hwnd && message.message == WM_APP) {
            PostQuitMessage(0);
        }
        TranslateMessage(&message);
        DispatchMessage(&message);
    }

    if (objectHook1) UnhookWinEvent(objectHook1);
    if (objectHook2) UnhookWinEvent(objectHook2);
    if (objectHook3) UnhookWinEvent(objectHook3);
    if (peekHook) UnhookWinEvent(peekHook);
    if (foregroundHook) UnhookWinEvent(foregroundHook);
    if (minimizeHook) UnhookWinEvent(minimizeHook);
    if (nameChangeHook) UnhookWinEvent(nameChangeHook);
    return 0;
}

void PopulateMonitorState() {
    g_monitorState.Clear();
    g_lastForegroundWindow.store(
        GetForegroundWindow(), std::memory_order_release);
    EnumWindows(
        [](HWND hWnd, LPARAM) -> BOOL {
            HMONITOR monitor =
                MonitorFromWindow(hWnd, MONITOR_DEFAULTTONEAREST);
            auto trackingState = GetWindowTrackingState(
                hWnd, monitor, GetSettingsSnapshot());
            if (trackingState) {
                g_monitorState.Update(
                    hWnd, true, *trackingState, monitor);
            }
            return TRUE;
        },
        0);
    g_monitorState.MarkForeground(GetForegroundWindow());
}

void RestoreVisualOnUiThread(
    const std::shared_ptr<TaskbarVisualState>& state) {
    auto diagnosticRoot = state ? state->rootGrid.get() : nullptr;
    if (!EnsureAllowedTaskbarTarget(
            state, L"XamlVisualRestore",
            L"restore properties captured by Adaptive Taskbar Morph",
            L"RestoreVisualOnUiThread",
            diagnosticRoot ? winrt::get_abi(diagnosticRoot) : nullptr)) {
        return;
    }
    if (state->storyboard) {
        state->storyboard.Stop();
        state->storyboard = nullptr;
    }
    if (state->desktopGeometryStoryboard) {
        state->desktopGeometryStoryboard.Stop();
        state->desktopGeometryStoryboard = nullptr;
    }
    if (auto itemsRepeater =
            state->taskbarRepeater.get().try_as<muxc::ItemsRepeater>()) {
        if (state->desktopElementPreparedRegistered) {
            try {
                itemsRepeater.ElementPrepared(
                    state->desktopElementPreparedToken);
            } catch (...) {
            }
            state->desktopElementPreparedRegistered = false;
        }
        if (state->desktopElementClearingRegistered) {
            try {
                itemsRepeater.ElementClearing(
                    state->desktopElementClearingToken);
            } catch (...) {
            }
            state->desktopElementClearingRegistered = false;
        }
    }
    state->desktopActiveElements.clear();
    state->desktopPillTransform = nullptr;
    if (auto root = state->rootGrid.get()) {
        if (state->desktopLayoutUpdatedRegistered) {
            try {
                root.LayoutUpdated(state->desktopLayoutUpdatedToken);
            } catch (...) {
            }
            state->desktopLayoutUpdatedRegistered = false;
        }
        if (auto pill = state->desktopPill.get()) {
            uint32_t pillIndex = 0;
            if (root.Children().IndexOf(pill, pillIndex)) {
                root.Children().RemoveAt(pillIndex);
            }
        }
    }
    if (auto tray = state->trayGrid.get()) {
        if (state->trayLayoutUpdatedRegistered) {
            try {
                tray.LayoutUpdated(state->trayLayoutUpdatedToken);
            } catch (...) {
            }
            state->trayLayoutUpdatedRegistered = false;
        }
        if (auto layer = state->trayPillLayer.get()) {
            uint32_t layerIndex = 0;
            if (tray.Children().IndexOf(layer, layerIndex)) {
                tray.Children().RemoveAt(layerIndex);
            }
        }
    }
    if (auto parent = state->fullBackgroundParent.get()) {
        if (auto customFull = state->customFullBackground) {
            uint32_t customFullIndex = 0;
            if (parent.Children().IndexOf(customFull, customFullIndex)) {
                parent.Children().RemoveAt(customFullIndex);
            }
        }
        if (auto line = state->customTopLine) {
            uint32_t lineIndex = 0;
            if (parent.Children().IndexOf(line, lineIndex)) {
                parent.Children().RemoveAt(lineIndex);
            }
        }
        if (auto glow = state->customTopGlow) {
            uint32_t glowIndex = 0;
            if (parent.Children().IndexOf(glow, glowIndex)) {
                parent.Children().RemoveAt(glowIndex);
            }
        }
    }
    RestoreCapturedProperties(state);
    if (state->nativeFallbackActive) {
        ApplyNativeBackdrop(state->taskbarWnd, false);
    }
    state->rootBrush = nullptr;
    state->trayBrush = nullptr;
    state->fullBrush = nullptr;
    state->customFullBackground = nullptr;
    state->customTopLine = nullptr;
    state->customTopGlow = nullptr;
    state->topLineBrush = nullptr;
    state->topGlowBrush = nullptr;
    state->topNeutralBrush = nullptr;
    state->rootBrushController = nullptr;
    state->trayBrushController = nullptr;
    if (state->fullBrushController) {
        state->fullBrushController->SetOnFrameUpdated(nullptr);
    }
    state->fullBrushController = nullptr;
}

bool CheckLoadedModuleConflicts(
    adaptive_taskbar_morph::ConflictComponent* outComponent,
    std::wstring* outReason) {
    HANDLE snap = CreateToolhelp32Snapshot(
        TH32CS_SNAPMODULE | TH32CS_SNAPMODULE32, GetCurrentProcessId());
    if (snap != INVALID_HANDLE_VALUE) {
        MODULEENTRY32W me{};
        me.dwSize = sizeof(me);
        if (Module32FirstW(snap, &me)) {
            do {
                adaptive_taskbar_morph::ConflictComponent comp =
                    adaptive_taskbar_morph::ConflictComponent::None;
                if (adaptive_taskbar_morph::IsConflictingModuleName(me.szModule,
                                                                   &comp)) {
                    if (outComponent) {
                        *outComponent = comp;
                    }
                    if (outReason) {
                        *outReason = std::wstring(L"Conflicting module loaded: ") +
                                     me.szModule;
                    }
                    CloseHandle(snap);
                    return true;
                }
            } while (Module32NextW(snap, &me));
        }
        CloseHandle(snap);
    }

    static const wchar_t* const kKnownConflictDlls[] = {
        L"taskbar-styler.wh.dll",
        L"taskbar-styler.dll",
        L"windhawk-mod-taskbar-styler.dll",
        L"dynamic-taskbar-transparency.wh.dll",
        L"dynamic-taskbar-transparency.dll",
        L"windhawk-mod-dynamic-taskbar-transparency.dll",
        L"TranslucentTB.dll",
        L"TranslucentTB-x64.dll",
        L"translucenttb.wh.dll",
        L"taskbar-background-helper.wh.dll",
        L"taskbar-background-helper.dll",
        L"windhawk-mod-taskbar-background-helper.dll",
        L"ExplorerBlurMica.dll",
        L"ExplorerBlurMica64.dll",
    };

    for (const wchar_t* dllName : kKnownConflictDlls) {
        if (GetModuleHandleW(dllName)) {
            adaptive_taskbar_morph::ConflictComponent comp =
                adaptive_taskbar_morph::ConflictComponent::None;
            adaptive_taskbar_morph::IsConflictingModuleName(dllName, &comp);
            if (outComponent) {
                *outComponent = comp;
            }
            if (outReason) {
                *outReason =
                    std::wstring(L"Conflicting module loaded: ") + dllName;
            }
            return true;
        }
    }

    return false;
}

void ApplyRuntimeFailSafeEffects(
    adaptive_taskbar_morph::ConflictComponent comp,
    std::wstring_view reason) noexcept {
    try {
    RuntimeTrace(L"[TaskbarMorph] ENTERING FAIL-SAFE: Component=%s Reason=%s",
                 adaptive_taskbar_morph::ConflictComponentToString(comp),
                 std::wstring(reason).c_str());
    Wh_Log(L"Adaptive Taskbar Morph entered fail-safe mode: %s (%s)",
           adaptive_taskbar_morph::ConflictComponentToString(comp),
           std::wstring(reason).c_str());

    StopAdaptiveSnapshotWorker();

    std::vector<std::shared_ptr<TaskbarVisualState>> visuals;
    {
        std::lock_guard lock(g_visualsMutex);
        visuals = g_visuals;
    }
    for (auto& state : visuals) {
        if (!state) continue;
        try {
            if (auto root = state->rootGrid.get()) {
                auto dispatcher = root.Dispatcher();
                if (dispatcher.HasThreadAccess()) {
                    RestoreVisualOnUiThread(state);
                } else {
                    std::weak_ptr<TaskbarVisualState> weak = state;
                    dispatcher.RunAsync(
                        winrt::Windows::UI::Core::CoreDispatcherPriority::Normal,
                        [weak]() {
                            auto state = weak.lock();
                            if (!state) {
                                return;
                            }
                            try {
                                RestoreVisualOnUiThread(state);
                            } catch (...) {
                                RuntimeTrace(
                                    L"[TaskbarMorph] Deferred fail-safe restore failed monitor=%p",
                                    state->monitor);
                            }
                        });
                }
            }
        } catch (...) {
            RuntimeTrace(
                L"[TaskbarMorph] Fail-safe restore scheduling failed monitor=%p",
                state->monitor);
        }
    }
    } catch (...) {
        // Fail-safe is already active. Recovery diagnostics or allocation
        // failures must not escape into a visual-write lease destructor.
    }
}

void TriggerRuntimeFailSafe(adaptive_taskbar_morph::ConflictComponent comp,
                            std::wstring_view reason) {
    if (g_conflictStateMachine.OnConflictDetected(comp, reason)) {
        ApplyRuntimeFailSafeEffects(comp, reason);
    }
}

void TriggerRuntimePropertyDivergence(std::wstring_view propertyName,
                                      std::wstring_view observed,
                                      std::wstring_view expected) {
    if (!g_conflictStateMachine.OnPropertyDivergence(propertyName, observed,
                                                    expected)) {
        return;
    }
    ApplyRuntimeFailSafeEffects(
        adaptive_taskbar_morph::ConflictComponent::PropertyDivergence,
        g_conflictStateMachine.GetConflictReason());
}

BOOL Wh_ModInit() {
    g_conflictStateMachine.SetDeferredConflictHandler(
        [](adaptive_taskbar_morph::ConflictComponent component,
           std::wstring reason) {
            ApplyRuntimeFailSafeEffects(component, reason);
        });
    LoadSettings();
    ResetRuntimeTrace();
    RuntimeTrace(L"Wh_ModInit begin");
    Wh_Log(L"Initializing");
    PopulateMonitorState();

    HMODULE user32 =
        LoadLibraryEx(L"user32.dll", nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32);
    pSetWindowCompositionAttribute =
        reinterpret_cast<SetWindowCompositionAttribute_t>(
            GetProcAddress(user32, "SetWindowCompositionAttribute"));
    pGetWindowBand =
        reinterpret_cast<GetWindowBand_t>(GetProcAddress(user32,
                                                         "GetWindowBand"));

    adaptive_taskbar_morph::ConflictComponent initConflict =
        adaptive_taskbar_morph::ConflictComponent::None;
    std::wstring initReason;
    if (CheckLoadedModuleConflicts(&initConflict, &initReason)) {
        g_conflictStateMachine.OnConflictDetected(initConflict, initReason);
        RuntimeTrace(L"Wh_ModInit: Conflicting module detected at initialization: %s (%s)",
                     adaptive_taskbar_morph::ConflictComponentToString(initConflict),
                     initReason.c_str());
        Wh_Log(L"Conflicting module detected at initialization: %s (%s). Entering fail-safe mode.",
               adaptive_taskbar_morph::ConflictComponentToString(initConflict),
               initReason.c_str());
    }

    HMODULE kernelBase = GetModuleHandle(L"kernelbase.dll");
    if (kernelBase && !LoadLibraryExW_Original) {
        auto loadLibraryEx = reinterpret_cast<LoadLibraryExW_t>(
            GetProcAddress(kernelBase, "LoadLibraryExW"));
        WindhawkUtils::SetFunctionHook(loadLibraryEx, LoadLibraryExW_Hook,
                                       &LoadLibraryExW_Original);
    }

    if (HMODULE module = GetTaskbarViewModule()) {
        RuntimeTrace(L"Taskbar view module already loaded: %p", module);
        g_taskbarViewDllLoaded = true;
        if (!HookTaskbarViewSymbols(module)) {
            RuntimeTrace(L"Wh_ModInit failed: symbol hook");
            Wh_Log(L"Failed to hook Taskbar.View symbols");
            return FALSE;
        }
    }

    g_eventThreadReady = CreateEvent(nullptr, TRUE, FALSE, nullptr);
    if (!g_eventThreadReady) {
        RuntimeTrace(L"Wh_ModInit failed: event thread ready event");
        return FALSE;
    }

    HANDLE eventThread =
        CreateThread(nullptr, 0, EventThreadProc, nullptr, 0, nullptr);
    if (!eventThread) {
        RuntimeTrace(L"Wh_ModInit failed: event thread");
        CloseHandle(g_eventThreadReady);
        g_eventThreadReady = nullptr;
        return FALSE;
    }

    g_eventThread = eventThread;
    WaitForSingleObject(g_eventThreadReady, INFINITE);
    CloseHandle(g_eventThreadReady);
    g_eventThreadReady = nullptr;
    if (!g_conflictStateMachine.IsFailSafeActive()) {
        if (!StartAdaptiveSnapshotWorker()) {
            RuntimeTrace(L"Adaptive snapshot worker could not be started");
            Wh_Log(L"Adaptive snapshot worker could not be started");
        }
    } else {
        RuntimeTrace(L"Wh_ModInit: snapshot worker omitted (fail-safe active)");
    }
    RuntimeTrace(L"Wh_ModInit complete");
    return TRUE;
}

void Wh_ModAfterInit() {
    RuntimeTrace(L"Wh_ModAfterInit");
    if (!g_conflictStateMachine.AreVisualWritesAllowed()) {
        RuntimeTrace(L"Wh_ModAfterInit: visual writes disallowed (fail-safe active)");
        return;
    }
    UpdateAllVisuals(false);
    RequestAdaptiveSnapshot(kSnapshotReasonRegister);
}

void Wh_ModSettingsChanged() {
    LoadSettings();
    ResetRuntimeTrace();
    RuntimeTrace(L"Wh_ModSettingsChanged");

    adaptive_taskbar_morph::ConflictComponent currentConflict =
        adaptive_taskbar_morph::ConflictComponent::None;
    std::wstring currentReason;
    bool hasConflict = CheckLoadedModuleConflicts(&currentConflict, &currentReason);

    if (g_conflictStateMachine.IsFailSafeActive()) {
        if (!hasConflict) {
            RuntimeTrace(L"Wh_ModSettingsChanged: Conflict cleared, reconciling fail-safe state");
            Wh_Log(L"Conflict cleared, resuming normal operation");
            g_conflictStateMachine.Reconcile(false);
            if (!StartAdaptiveSnapshotWorker()) {
                Wh_Log(L"Adaptive snapshot worker could not be started on reconciliation");
            }
        } else {
            RuntimeTrace(L"Wh_ModSettingsChanged: Conflict still present: %s", currentReason.c_str());
            return;
        }
    } else if (hasConflict) {
        TriggerRuntimeFailSafe(currentConflict, currentReason);
        return;
    }

    PopulateMonitorState();
    std::vector<std::shared_ptr<TaskbarVisualState>> visuals;
    {
        std::lock_guard lock(g_visualsMutex);
        visuals = g_visuals;
    }
    for (auto& state : visuals) {
        if (auto root = state->rootGrid.get()) {
            auto dispatcher = root.Dispatcher();
            std::weak_ptr<TaskbarVisualState> weak = state;
            dispatcher.RunAsync(
                winrt::Windows::UI::Core::CoreDispatcherPriority::Normal,
                [weak]() {
                    if (auto state = weak.lock()) {
                        ConfigureVisualStateOnUiThread(state);
                    }
                });
        }
    }
    RequestAdaptiveSnapshot(kSnapshotReasonSettings);
}

void Wh_ModUninit() {
    RuntimeTrace(L"Wh_ModUninit");
    Wh_Log(L"Uninitializing");
    g_unloading = true;
    StopAdaptiveSnapshotWorker();

    HANDLE eventThread = g_eventThread.exchange(nullptr);
    if (eventThread) {
        PostThreadMessage(GetThreadId(eventThread), WM_APP, 0, 0);
        WaitForSingleObject(eventThread, INFINITE);
        CloseHandle(eventThread);
    }

    std::vector<std::shared_ptr<TaskbarVisualState>> visuals;
    {
        std::lock_guard lock(g_visualsMutex);
        visuals = std::move(g_visuals);
    }
    for (auto& state : visuals) {
        if (auto root = state->rootGrid.get()) {
            auto dispatcher = root.Dispatcher();
            if (dispatcher.HasThreadAccess()) {
                RestoreVisualOnUiThread(state);
            } else {
                try {
                    dispatcher
                        .RunAsync(
                            winrt::Windows::UI::Core::CoreDispatcherPriority::
                                Normal,
                            [state]() { RestoreVisualOnUiThread(state); })
                        .get();
                } catch (...) {
                }
            }
        } else if (state->nativeFallbackActive) {
            ApplyNativeBackdrop(state->taskbarWnd, false);
        }
    }
    g_monitorState.Clear();
    {
        std::lock_guard lock(g_fallbackProbeMutex);
        g_fallbackProbeStates.clear();
    }
    {
        std::lock_guard lock(g_samplingLifecycleMutex);
        g_samplingLifecycleStates.clear();
    }
    CloseRuntimeTrace();
}

#endif  // ADAPTIVE_TASKBAR_MORPH_LOGIC_TEST

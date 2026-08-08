// ==WindhawkMod==
// @id              adaptive-taskbar-palette
// @name            Adaptive Taskbar Palette
// @name:ru-RU      Адаптивная палитра панели задач
// @description     Adapts the Windows 11 taskbar background palette based on active window state on each monitor
// @description:ru-RU Адаптирует палитру фона панели задач Windows 11 на основе состояния активного окна на каждом мониторе
// @version         1.0.0
// @author          Pavel Kudryavtsev
// @github          https://github.com/PalPalych5
// @include         explorer.exe
// @architecture    x86-64
// @compilerOptions -ldwmapi -lgdi32 -lole32 -loleaut32 -lruntimeobject
// @license         GPL-3.0
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Adaptive Taskbar Palette

Adaptive color and scene provider for **Taskbar Styler 1.8**. The mod publishes
separate Desktop, Windowed and Maximized surfaces for every monitor. Palette
owns their live gradient and crossfade; Taskbar Styler owns their geometry.

Install a matching adapter from the project documentation. Without an adapter,
the injected surfaces remain collapsed and Windows keeps its normal appearance.
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- scenes:
  - desktop: adaptive
    $name: Desktop
    $name:ru-RU: Рабочий стол
    $options:
    - adaptive: Adaptive
    - fixed: Fixed
    - disabled: Disabled
    $options:ru-RU:
    - adaptive: Адаптивный
    - fixed: Фиксированный
    - disabled: Отключён
  - desktopFixedColor: "#101218"
    $name: Desktop fixed color
    $name:ru-RU: Фиксированный цвет рабочего стола
  - windowed: adaptive
    $name: Windowed
    $name:ru-RU: Обычные окна
    $options:
    - adaptive: Adaptive
    - fixed: Fixed
    - disabled: Disabled
    $options:ru-RU:
    - adaptive: Адаптивный
    - fixed: Фиксированный
    - disabled: Отключён
  - windowedFixedColor: "#101218"
    $name: Windowed fixed color
    $name:ru-RU: Фиксированный цвет обычных окон
  - maximized: adaptive
    $name: Maximized
    $name:ru-RU: Развёрнутое окно
    $options:
    - adaptive: Adaptive
    - fixed: Fixed
    - disabled: Disabled
    $options:ru-RU:
    - adaptive: Адаптивный
    - fixed: Фиксированный
    - disabled: Отключён
  - maximizedFixedColor: "#101218"
    $name: Maximized fixed color
    $name:ru-RU: Фиксированный цвет развёрнутого окна
- palette:
  - fallbackColor: "#101218"
    $name: Fallback color
    $name:ru-RU: Резервный цвет
  - adaptiveStrength: 65
    $name: Adaptive strength (%)
    $name:ru-RU: Сила адаптивного цвета (%)
  - contrastProtection: true
    $name: Protect taskbar contrast
    $name:ru-RU: Защищать контраст панели
- behavior:
  - enableAnimation: true
    $name: Enable transitions
    $name:ru-RU: Включить переходы
  - animationDurationMs: 260
    $name: Transition duration (ms)
    $name:ru-RU: Длительность перехода (мс)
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
  - debugLogging: false
    $name: Debug logging
    $name:ru-RU: Журнал отладки
*/
// ==/WindhawkModSettings==

#include <windows.h>
#include <appmodel.h>
#include <shared_mutex>
#include <algorithm>
#include <array>
#include <atomic>
#include <chrono>
#include <cmath>
#include <cstdint>
#include <functional>
#include <memory>
#include <mutex>
#include <optional>
#include <string>
#include <string_view>
#include <unordered_map>
#include <unordered_set>
#include <vector>

#undef GetCurrentTime

#include <winrt/Windows.Foundation.h>
#include <winrt/Windows.Foundation.Collections.h>
#include <winrt/Windows.UI.Core.h>
#include <winrt/Windows.UI.ViewManagement.h>
#include <winrt/Windows.UI.Xaml.Automation.Peers.h>
#include <winrt/Windows.UI.Xaml.Controls.h>
#include <winrt/Windows.UI.Xaml.Media.Animation.h>
#include <winrt/Windows.UI.Xaml.Media.h>
#include <winrt/Windows.UI.Xaml.h>
#include <winrt/base.h>

namespace adaptive_taskbar_palette {

enum class Scene {
    Desktop,
    Windowed,
    Maximized,
};

enum class Profile {
    Adaptive,
    Fixed,
    Disabled,
};

enum class SurfaceRole {
    Bar,
    Main,
    Tray,
};

struct GradientPalette {
    winrt::Windows::UI::Color left;
    winrt::Windows::UI::Color center;
    winrt::Windows::UI::Color right;
};

// Seams for TDD
inline Scene ResolveScene(bool hasWindow, bool hasMaximized) {
    if (!hasWindow) return Scene::Desktop;
    if (hasMaximized) return Scene::Maximized;
    return Scene::Windowed;
}

class SpecialWindowTracker {
public:
    bool Add(uintptr_t window) {
        if (!window) return false;
        std::lock_guard lock(m_mutex);
        return m_windows.insert(window).second;
    }

    bool Remove(uintptr_t window) {
        std::lock_guard lock(m_mutex);
        return m_windows.erase(window) != 0;
    }

    bool Contains(uintptr_t window) const {
        std::lock_guard lock(m_mutex);
        return m_windows.contains(window);
    }

    bool Active() const {
        std::lock_guard lock(m_mutex);
        return !m_windows.empty();
    }

    int Count() const {
        std::lock_guard lock(m_mutex);
        return static_cast<int>(m_windows.size());
    }

private:
    mutable std::mutex m_mutex;
    std::unordered_set<uintptr_t> m_windows;
};

constexpr DWORD kEventObjectUncloaked = 0x8018;

inline bool ShouldActivateMultitaskingView(DWORD event, bool visible) {
    return event == EVENT_OBJECT_SHOW || event == kEventObjectUncloaked ||
           (event == EVENT_OBJECT_CREATE && visible);
}

inline double SrgbChannelToLinear(uint8_t channel) {
    double value = channel / 255.0;
    return value <= 0.04045 ? value / 12.92
                            : std::pow((value + 0.055) / 1.055, 2.4);
}

inline double CalculateRelativeLuminance(winrt::Windows::UI::Color color) {
    return 0.2126 * SrgbChannelToLinear(color.R) +
           0.7152 * SrgbChannelToLinear(color.G) +
           0.0722 * SrgbChannelToLinear(color.B);
}

inline double CalculateContrastRatio(winrt::Windows::UI::Color first,
                                     winrt::Windows::UI::Color second) {
    double firstLuminance = CalculateRelativeLuminance(first);
    double secondLuminance = CalculateRelativeLuminance(second);
    double lighter = std::max(firstLuminance, secondLuminance);
    double darker = std::min(firstLuminance, secondLuminance);
    return (lighter + 0.05) / (darker + 0.05);
}

inline winrt::Windows::UI::Color InterpolateColor(
    winrt::Windows::UI::Color from,
    winrt::Windows::UI::Color to,
    double amount) {
    amount = std::clamp(amount, 0.0, 1.0);
    auto channel = [amount](uint8_t a, uint8_t b) {
        return static_cast<uint8_t>(std::lround(
            static_cast<double>(a) + (static_cast<double>(b) - a) * amount));
    };
    return {channel(from.A, to.A), channel(from.R, to.R),
            channel(from.G, to.G), channel(from.B, to.B)};
}

inline winrt::Windows::UI::Color ProtectContrast(
    winrt::Windows::UI::Color background,
    winrt::Windows::UI::Color foreground,
    double minimumRatio) {
    if (CalculateContrastRatio(background, foreground) >= minimumRatio) {
        return background;
    }

    bool lightForeground = CalculateRelativeLuminance(foreground) >= 0.5;
    winrt::Windows::UI::Color endpoint =
        lightForeground ? winrt::Windows::UI::Color{background.A, 0, 0, 0}
                        : winrt::Windows::UI::Color{background.A, 255, 255, 255};
    double low = 0.0;
    double high = 1.0;
    for (int iteration = 0; iteration < 24; iteration++) {
        double middle = (low + high) / 2.0;
        auto candidate = InterpolateColor(background, endpoint, middle);
        if (CalculateContrastRatio(candidate, foreground) >= minimumRatio) {
            high = middle;
        } else {
            low = middle;
        }
    }
    return InterpolateColor(background, endpoint, high);
}

inline GradientPalette BuildPalette(
    const std::array<winrt::Windows::UI::Color, 5>& samples,
    winrt::Windows::UI::Color fallback,
    int adaptiveStrength,
    bool protectContrast,
    winrt::Windows::UI::Color foreground) {
    auto average = [](winrt::Windows::UI::Color a,
                      winrt::Windows::UI::Color b) {
        return winrt::Windows::UI::Color{
            0xFF, static_cast<uint8_t>((static_cast<int>(a.R) + b.R) / 2),
            static_cast<uint8_t>((static_cast<int>(a.G) + b.G) / 2),
            static_cast<uint8_t>((static_cast<int>(a.B) + b.B) / 2)};
    };
    double strength = std::clamp(adaptiveStrength, 0, 100) / 100.0;
    GradientPalette palette{
        InterpolateColor(fallback, average(samples[0], samples[1]), strength),
        InterpolateColor(fallback, samples[2], strength),
        InterpolateColor(fallback, average(samples[3], samples[4]), strength),
    };
    if (protectContrast) {
        palette.left = ProtectContrast(palette.left, foreground, 4.5);
        palette.center = ProtectContrast(palette.center, foreground, 4.5);
        palette.right = ProtectContrast(palette.right, foreground, 4.5);
    }
    return palette;
}

inline std::wstring_view SurfaceName(Scene scene, SurfaceRole role) {
    static constexpr std::wstring_view names[3][3] = {
        {L"AdaptivePaletteDesktopBar", L"AdaptivePaletteDesktopMain",
         L"AdaptivePaletteDesktopTray"},
        {L"AdaptivePaletteWindowedBar", L"AdaptivePaletteWindowedMain",
         L"AdaptivePaletteWindowedTray"},
        {L"AdaptivePaletteMaximizedBar", L"AdaptivePaletteMaximizedMain",
         L"AdaptivePaletteMaximizedTray"},
    };
    return names[static_cast<size_t>(scene)][static_cast<size_t>(role)];
}

class PaletteCache {
public:
    void Set(HMONITOR monitor, Scene scene, const GradientPalette& palette) {
        std::lock_guard lock(m_mutex);
        m_cache[{monitor, scene}] = palette;
    }

    std::optional<GradientPalette> Get(HMONITOR monitor, Scene scene) {
        std::lock_guard lock(m_mutex);
        auto it = m_cache.find({monitor, scene});
        if (it != m_cache.end()) {
            return it->second;
        }
        return std::nullopt;
    }

    void Clear() {
        std::lock_guard lock(m_mutex);
        m_cache.clear();
    }

private:
    struct Key {
        HMONITOR monitor;
        Scene scene;
        bool operator==(const Key& other) const {
            return monitor == other.monitor && scene == other.scene;
        }
    };
    struct KeyHash {
        std::size_t operator()(const Key& k) const {
            return std::hash<void*>{}(k.monitor) ^ (std::hash<int>{}(static_cast<int>(k.scene)) << 1);
        }
    };
    std::mutex m_mutex;
    std::unordered_map<Key, GradientPalette, KeyHash> m_cache;
};

} // namespace adaptive_taskbar_palette

#ifndef ADAPTIVE_TASKBAR_PALETTE_LOGIC_TEST

#include <windhawk_utils.h>
#include <dwmapi.h>
#include <initguid.h>

using namespace winrt::Windows::UI::Xaml;
namespace wuxc = winrt::Windows::UI::Xaml::Controls;
namespace wuxm = winrt::Windows::UI::Xaml::Media;
namespace wuxa = winrt::Windows::UI::Xaml::Media::Animation;
namespace wuxap = winrt::Windows::UI::Xaml::Automation::Peers;

namespace adaptive_taskbar_palette {

struct Settings {
    std::array<Profile, 3> profiles{
        Profile::Adaptive, Profile::Adaptive, Profile::Adaptive};
    std::array<winrt::Windows::UI::Color, 3> fixedColors{
        winrt::Windows::UI::Color{0xFF, 0x10, 0x12, 0x18},
        winrt::Windows::UI::Color{0xFF, 0x10, 0x12, 0x18},
        winrt::Windows::UI::Color{0xFF, 0x10, 0x12, 0x18}};
    winrt::Windows::UI::Color fallbackColor{0xFF, 0x10, 0x12, 0x18};
    int adaptiveStrength = 65;
    bool contrastProtection = true;
    bool enableAnimation = true;
    int animationDurationMs = 260;
    bool treatFullscreenAsMaximized = false;
    std::unordered_set<std::wstring> excludedPrograms;
    bool debugLogging = false;
};

Settings g_settings;
std::shared_mutex g_settingsMutex;

Settings GetSettingsSnapshot() {
    std::shared_lock lock(g_settingsMutex);
    return g_settings;
}

bool IsDebugLoggingEnabled() {
    std::shared_lock lock(g_settingsMutex);
    return g_settings.debugLogging;
}

#define DebugLog(...)                \
    do {                             \
        if (IsDebugLoggingEnabled()) \
            Wh_Log(__VA_ARGS__);     \
    } while (0)

Profile ParseProfile(PCWSTR value) {
    if (value && wcscmp(value, L"fixed") == 0) return Profile::Fixed;
    if (value && wcscmp(value, L"disabled") == 0) return Profile::Disabled;
    return Profile::Adaptive;
}

winrt::Windows::UI::Color ParseColor(
    PCWSTR value,
    winrt::Windows::UI::Color fallback) {
    if (!value || wcslen(value) != 7 || value[0] != L'#') return fallback;
    wchar_t* end = nullptr;
    unsigned long parsed = wcstoul(value + 1, &end, 16);
    if (!end || *end) return fallback;
    return {0xFF, static_cast<uint8_t>((parsed >> 16) & 0xFF),
            static_cast<uint8_t>((parsed >> 8) & 0xFF),
            static_cast<uint8_t>(parsed & 0xFF)};
}

std::wstring Uppercase(std::wstring value) {
    if (!value.empty()) {
        LCMapStringEx(LOCALE_NAME_USER_DEFAULT, LCMAP_UPPERCASE, value.data(),
                      static_cast<int>(value.size()), value.data(),
                      static_cast<int>(value.size()), nullptr, nullptr, 0);
    }
    return value;
}

Profile ProfileForScene(const Settings& settings, Scene scene) {
    return settings.profiles[static_cast<size_t>(scene)];
}

void UpdateSettings() {
    Settings updated;
    constexpr PCWSTR profileKeys[] = {
        L"scenes.desktop", L"scenes.windowed", L"scenes.maximized"};
    constexpr PCWSTR colorKeys[] = {L"scenes.desktopFixedColor",
                                    L"scenes.windowedFixedColor",
                                    L"scenes.maximizedFixedColor"};
    for (size_t index = 0; index < 3; index++) {
        PCWSTR profile = Wh_GetStringSetting(profileKeys[index]);
        PCWSTR color = Wh_GetStringSetting(colorKeys[index]);
        updated.profiles[index] = ParseProfile(profile);
        updated.fixedColors[index] = ParseColor(color, updated.fixedColors[index]);
        Wh_FreeStringSetting(profile);
        Wh_FreeStringSetting(color);
    }

    PCWSTR fallback = Wh_GetStringSetting(L"palette.fallbackColor");
    updated.fallbackColor = ParseColor(fallback, updated.fallbackColor);
    Wh_FreeStringSetting(fallback);
    updated.adaptiveStrength =
        std::clamp(Wh_GetIntSetting(L"palette.adaptiveStrength"), 0, 100);
    updated.contrastProtection =
        Wh_GetIntSetting(L"palette.contrastProtection") != 0;
    updated.enableAnimation =
        Wh_GetIntSetting(L"behavior.enableAnimation") != 0;
    updated.animationDurationMs = std::clamp(
        Wh_GetIntSetting(L"behavior.animationDurationMs"), 0, 5000);

    PCWSTR fullscreen = Wh_GetStringSetting(L"behavior.fullscreen");
    updated.treatFullscreenAsMaximized =
        fullscreen && wcscmp(fullscreen, L"useMaximizedProfile") == 0;
    Wh_FreeStringSetting(fullscreen);
    for (int index = 0;; index++) {
        PCWSTR excluded =
            Wh_GetStringSetting(L"behavior.excludedPrograms[%d]", index);
        bool hasValue = excluded && *excluded;
        if (hasValue) updated.excludedPrograms.insert(Uppercase(excluded));
        Wh_FreeStringSetting(excluded);
        if (!hasValue) break;
    }
    updated.debugLogging = Wh_GetIntSetting(L"advanced.debugLogging") != 0;

    std::unique_lock lock(g_settingsMutex);
    g_settings = std::move(updated);
}

struct MonitorVisualState {
    HMONITOR monitor = nullptr;
    HWND taskbarWnd = nullptr;
    winrt::weak_ref<wuxc::Grid> rootGrid;
    winrt::weak_ref<wuxc::Grid> systemTrayGrid;
    winrt::weak_ref<wuxc::Grid> fullBackgroundParent;
    winrt::weak_ref<FrameworkElement> backgroundFill;
    
    // Injected surfaces
    wuxc::Border surfaces[9]; // Bar/Main/Tray x Desktop/Windowed/Maximized
    wuxc::Grid stateElement;

    std::atomic<Scene> currentScene{Scene::Desktop};
    std::atomic<bool> adapterActive{false};
    winrt::event_token layoutUpdatedToken{};
    bool layoutUpdatedRegistered = false;
    bool missingAdapterLogged = false;
    int layoutPasses = 0;
    Scene displayedScene = Scene::Desktop;
    Profile displayedProfile = Profile::Disabled;
    bool hasDisplayedState = false;
};

std::mutex g_visualsMutex;
std::vector<std::shared_ptr<MonitorVisualState>> g_visuals;
PaletteCache g_paletteCache;
std::atomic<bool> g_unloading{false};

// Event-driven monitor state tracking
struct WindowRecord {
    HMONITOR monitor;
    bool maximized;
};
std::mutex g_windowsMutex;
std::unordered_map<HWND, WindowRecord> g_trackedWindows;
std::unordered_map<HMONITOR, std::unordered_set<HWND>> g_monitorWindows;
std::unordered_map<HMONITOR, std::unordered_set<HWND>> g_monitorMaximizedWindows;

// Event loop variables
HANDLE g_workerThread = nullptr;
HANDLE g_workerWakeEvent = nullptr;
HANDLE g_workerStopEvent = nullptr;

void RebuildWindowTracking();
void UpdateMonitorScene(HMONITOR monitor);

HWND GetTaskbarForMonitor(HMONITOR monitor) {
    HWND taskbar = nullptr;
    while ((taskbar = FindWindowEx(nullptr, taskbar, L"Shell_TrayWnd", nullptr)) != nullptr) {
        if (MonitorFromWindow(taskbar, MONITOR_DEFAULTTONEAREST) == monitor) {
            return taskbar;
        }
    }
    taskbar = nullptr;
    while ((taskbar = FindWindowEx(nullptr, taskbar, L"shell_secondarytraywnd", nullptr)) != nullptr) {
        if (MonitorFromWindow(taskbar, MONITOR_DEFAULTTONEAREST) == monitor) {
            return taskbar;
        }
    }
    return nullptr;
}

struct BottomCaptureBuffer {
    HDC memoryDc = CreateCompatibleDC(nullptr);
    HBITMAP bitmap = nullptr;
    HGDIOBJ originalBitmap = nullptr;
    void* bits = nullptr;
    int width = 0;
    int height = 0;

    bool Ensure(int requestedWidth, int requestedHeight) {
        if (bitmap && width == requestedWidth && height == requestedHeight) {
            return true;
        }
        if (bitmap) {
            SelectObject(memoryDc, originalBitmap);
            DeleteObject(bitmap);
            bitmap = nullptr;
            bits = nullptr;
        }
        if (!memoryDc) return false;
        BITMAPINFO info{};
        info.bmiHeader.biSize = sizeof(info.bmiHeader);
        info.bmiHeader.biWidth = requestedWidth;
        info.bmiHeader.biHeight = -requestedHeight;
        info.bmiHeader.biPlanes = 1;
        info.bmiHeader.biBitCount = 32;
        info.bmiHeader.biCompression = BI_RGB;
        bitmap = CreateDIBSection(nullptr, &info, DIB_RGB_COLORS, &bits,
                                  nullptr, 0);
        if (!bitmap || !bits) return false;
        HGDIOBJ previous = SelectObject(memoryDc, bitmap);
        if (!originalBitmap) originalBitmap = previous;
        width = requestedWidth;
        height = requestedHeight;
        return true;
    }

    ~BottomCaptureBuffer() {
        if (bitmap) {
            SelectObject(memoryDc, originalBitmap);
            DeleteObject(bitmap);
        }
        if (memoryDc) DeleteDC(memoryDc);
    }
};

std::optional<std::array<winrt::Windows::UI::Color, 5>>
CaptureBottomSamples(HMONITOR monitor) {
    MONITORINFO monitorInfo{sizeof(monitorInfo)};
    RECT taskbarRect{};
    HWND taskbar = GetTaskbarForMonitor(monitor);
    if (!monitor || !taskbar || !GetMonitorInfo(monitor, &monitorInfo) ||
        !GetWindowRect(taskbar, &taskbarRect)) {
        return std::nullopt;
    }
    RECT source = monitorInfo.rcMonitor;
    int sampleY = std::min(source.bottom, taskbarRect.top) - 4;
    constexpr int captureHeight = 72;
    int captureTop =
        std::max(static_cast<int>(source.top), sampleY - captureHeight + 1);
    int width = source.right - source.left;
    int height = sampleY - captureTop + 1;
    if (width <= 0 || height <= 0) return std::nullopt;

    HDC screenDc = GetDC(nullptr);
    if (!screenDc) return std::nullopt;
    thread_local BottomCaptureBuffer buffer;
    bool captured = buffer.Ensure(width, height) &&
                    BitBlt(buffer.memoryDc, 0, 0, width, height, screenDc,
                           source.left, captureTop, SRCCOPY | CAPTUREBLT);
    ReleaseDC(nullptr, screenDc);
    if (!captured) return std::nullopt;

    auto pixels = static_cast<const uint32_t*>(buffer.bits);
    int patchWidth = std::min(49, width);
    std::array<winrt::Windows::UI::Color, 5> samples{};
    for (size_t sampleIndex = 0; sampleIndex < samples.size(); sampleIndex++) {
        int centerX = width * (static_cast<int>(sampleIndex) * 2 + 1) / 10;
        int sourceX = std::clamp(centerX - patchWidth / 2, 0,
                                 width - patchWidth);
        uint64_t red = 0;
        uint64_t green = 0;
        uint64_t blue = 0;
        uint64_t weight = 0;
        for (int y = 0; y < height; y++) {
            uint64_t pixelWeight = y * 2 >= height ? 3 : 2;
            for (int x = 0; x < patchWidth; x++) {
                uint32_t pixel = pixels[y * width + sourceX + x];
                blue += (pixel & 0xFF) * pixelWeight;
                green += ((pixel >> 8) & 0xFF) * pixelWeight;
                red += ((pixel >> 16) & 0xFF) * pixelWeight;
                weight += pixelWeight;
            }
        }
        samples[sampleIndex] = {
            0xFF, static_cast<uint8_t>(red / weight),
            static_cast<uint8_t>(green / weight),
            static_cast<uint8_t>(blue / weight)};
    }
    return samples;
}

winrt::Windows::UI::Color GetTaskbarForegroundColor() {
    try {
        winrt::Windows::UI::ViewManagement::UISettings settings;
        return settings.GetColorValue(
            winrt::Windows::UI::ViewManagement::UIColorType::Foreground);
    } catch (...) {
        return {0xFF, 0xFF, 0xFF, 0xFF};
    }
}

std::optional<GradientPalette> SampleMonitorPalette(
    HMONITOR monitor,
    const Settings& settings) {
    auto samples = CaptureBottomSamples(monitor);
    if (!samples) return std::nullopt;
    return BuildPalette(*samples, settings.fallbackColor,
                        settings.adaptiveStrength,
                        settings.contrastProtection,
                        GetTaskbarForegroundColor());
}

GradientPalette SolidPalette(winrt::Windows::UI::Color color) {
    return {color, color, color};
}

GradientPalette SafeSolidPalette(winrt::Windows::UI::Color color,
                                 const Settings& settings) {
    if (settings.contrastProtection) {
        color = ProtectContrast(color, GetTaskbarForegroundColor(), 4.5);
    }
    return SolidPalette(color);
}

wuxm::LinearGradientBrush CreateGradientBrush(
    const GradientPalette& palette) {
    wuxm::LinearGradientBrush brush;
    brush.StartPoint({0.0f, 0.5f});
    brush.EndPoint({1.0f, 0.5f});
    constexpr double offsets[] = {0.0, 0.5, 1.0};
    const winrt::Windows::UI::Color colors[] = {
        palette.left, palette.center, palette.right};
    for (size_t index = 0; index < 3; index++) {
        wuxm::GradientStop stop;
        stop.Offset(offsets[index]);
        stop.Color(colors[index]);
        brush.GradientStops().Append(stop);
    }
    return brush;
}

void ApplyPaletteToSurface(const wuxc::Border& surface,
                           const GradientPalette& palette,
                           const Settings& settings) {
    auto brush = surface.Background().try_as<wuxm::LinearGradientBrush>();
    if (!brush || brush.GradientStops().Size() != 3) {
        surface.Background(CreateGradientBrush(palette));
        return;
    }
    const winrt::Windows::UI::Color colors[] = {
        palette.left, palette.center, palette.right};
    if (!settings.enableAnimation || settings.animationDurationMs <= 0) {
        for (uint32_t index = 0; index < 3; index++) {
            brush.GradientStops().GetAt(index).Color(colors[index]);
        }
        return;
    }
    try {
        wuxa::Storyboard storyboard;
        for (uint32_t index = 0; index < 3; index++) {
            auto stop = brush.GradientStops().GetAt(index);
            wuxa::ColorAnimation animation;
            animation.From(stop.Color());
            animation.To(colors[index]);
            animation.Duration(DurationHelper::FromTimeSpan(
                std::chrono::milliseconds(settings.animationDurationMs)));
            wuxa::Storyboard::SetTarget(animation, stop);
            wuxa::Storyboard::SetTargetProperty(animation, L"Color");
            storyboard.Children().Append(animation);
        }
        storyboard.Begin();
    } catch (...) {
        for (uint32_t index = 0; index < 3; index++) {
            brush.GradientStops().GetAt(index).Color(colors[index]);
        }
    }
}

// Animate opacity using storyboard
void ApplyOpacity(FrameworkElement const& element, double to, int durationMs) {
    if (!element) return;
    auto settings = GetSettingsSnapshot();
    if (!settings.enableAnimation) {
        element.Opacity(to);
        return;
    }
    try {
        wuxa::DoubleAnimation anim;
        anim.Duration(DurationHelper::FromTimeSpan(winrt::Windows::Foundation::TimeSpan{std::chrono::milliseconds(durationMs)}));
        anim.To(to);
        wuxa::Storyboard sb;
        sb.Children().Append(anim);
        wuxa::Storyboard::SetTarget(anim, element);
        wuxa::Storyboard::SetTargetProperty(anim, L"Opacity");
        sb.Begin();
    } catch (...) {
        element.Opacity(to);
    }
}

void ReconcileMonitorVisuals(std::shared_ptr<MonitorVisualState> state) {
    if (!state) return;
    auto root = state->rootGrid.get();
    if (!root) return;

    auto dispatcher = root.Dispatcher();
    if (!dispatcher) return;

    dispatcher.RunAsync(winrt::Windows::UI::Core::CoreDispatcherPriority::Normal, [state]() {
        if (g_unloading) return;
        auto settings = GetSettingsSnapshot();
        Scene targetScene = state->currentScene.load(std::memory_order_acquire);
        Profile currentProfile = ProfileForScene(settings, targetScene);
        if (settings.debugLogging) {
            Wh_SetIntValue(L"diagnosticDisplayedScene",
                           static_cast<int>(targetScene));
        }

        // 1. Update tag
        state->stateElement.Tag(winrt::box_value(static_cast<int>(targetScene)));

        // 2. Resolve background color
        GradientPalette activePalette =
            SafeSolidPalette(settings.fallbackColor, settings);
        if (currentProfile == Profile::Fixed) {
            activePalette = SafeSolidPalette(
                settings.fixedColors[static_cast<size_t>(targetScene)],
                settings);
        } else if (currentProfile == Profile::Adaptive) {
            auto cached = g_paletteCache.Get(state->monitor, targetScene);
            if (cached.has_value()) {
                activePalette = *cached;
            }
        }

        int sceneIndex = static_cast<int>(targetScene);
        for (int role = 0; role < 3; role++) {
            ApplyPaletteToSurface(state->surfaces[sceneIndex * 3 + role],
                                  activePalette, settings);
        }

        bool visualStateChanged = !state->hasDisplayedState ||
                                  state->displayedScene != targetScene ||
                                  state->displayedProfile != currentProfile;
        if (visualStateChanged) {
            for (int s = 0; s < 3; s++) {
                double targetOpacity =
                    (s == sceneIndex && currentProfile != Profile::Disabled)
                        ? 1.0
                        : 0.0;
                for (int role = 0; role < 3; role++) {
                    ApplyOpacity(state->surfaces[s * 3 + role], targetOpacity,
                                 settings.animationDurationMs);
                }
            }
            state->displayedScene = targetScene;
            state->displayedProfile = currentProfile;
            state->hasDisplayedState = true;
        }
    });
}

bool IsInteractiveDesktopAvailable() {
    HDESK desktop = OpenInputDesktop(0, FALSE, DESKTOP_READOBJECTS);
    if (!desktop) return false;
    wchar_t name[64]{};
    DWORD required = 0;
    bool result = GetUserObjectInformation(
                      desktop, UOI_NAME, name, sizeof(name), &required) &&
                  _wcsicmp(name, L"Default") == 0;
    CloseDesktop(desktop);
    return result;
}

// Background thread procedure
DWORD WINAPI WorkerThreadProc(LPVOID) {
    HANDLE events[] = {g_workerStopEvent, g_workerWakeEvent};
    while (!g_unloading) {
        auto settings = GetSettingsSnapshot();
        bool anyAdaptive = false;
        std::vector<std::shared_ptr<MonitorVisualState>> activeVisuals;
        {
            std::lock_guard lock(g_visualsMutex);
            for (auto const& v : g_visuals) {
                if (!v->adapterActive.load(std::memory_order_acquire)) continue;
                Scene scene = v->currentScene.load(std::memory_order_acquire);
                Profile profile = ProfileForScene(settings, scene);
                if (profile == Profile::Adaptive) {
                    anyAdaptive = true;
                    activeVisuals.push_back(v);
                }
            }
        }

        if (anyAdaptive && !IsInteractiveDesktopAvailable()) {
            if (settings.debugLogging) {
                Wh_SetIntValue(L"diagnosticInteractiveDesktop", 0);
            }
            anyAdaptive = false;
        } else if (settings.debugLogging) {
            Wh_SetIntValue(L"diagnosticInteractiveDesktop", 1);
            Wh_SetIntValue(L"diagnosticAdaptiveVisualCount",
                           static_cast<int>(activeVisuals.size()));
        }
        DWORD waitResult = WaitForMultipleObjects(
            ARRAYSIZE(events), events, FALSE, anyAdaptive ? 1000 : INFINITE);
        if (waitResult == WAIT_OBJECT_0 || g_unloading) break;
        if (waitResult == WAIT_OBJECT_0 + 1 &&
            WaitForSingleObject(g_workerStopEvent, 180) == WAIT_OBJECT_0) {
            break;
        }
        if (waitResult == WAIT_OBJECT_0 + 1) {
            RebuildWindowTracking();
        }
        settings = GetSettingsSnapshot();

        // Sample
        for (auto const& state : activeVisuals) {
            Scene scene = state->currentScene.load(std::memory_order_acquire);
            if (ProfileForScene(settings, scene) != Profile::Adaptive) continue;
            auto palette = SampleMonitorPalette(state->monitor, settings);
            if (palette) {
                if (settings.debugLogging) {
                    Wh_SetIntValue(L"diagnosticSampleSuccess", 1);
                    Wh_SetIntValue(
                        L"diagnosticSampleLeftRgb",
                        (static_cast<int>(palette->left.R) << 16) |
                            (static_cast<int>(palette->left.G) << 8) |
                            static_cast<int>(palette->left.B));
                }
                g_paletteCache.Set(state->monitor, scene, *palette);
                ReconcileMonitorVisuals(state);
            } else if (settings.debugLogging) {
                Wh_SetIntValue(L"diagnosticSampleSuccess", 0);
            }
        }
    }
    return 0;
}

// Find descendants (XAML tree traversal)
FrameworkElement FindDescendant(
    DependencyObject const& parent,
    std::function<bool(FrameworkElement const&)> predicate) {
    if (!parent) return nullptr;
    int count = wuxm::VisualTreeHelper::GetChildrenCount(parent);
    for (int i = 0; i < count; i++) {
        auto child = wuxm::VisualTreeHelper::GetChild(parent, i);
        auto fe = child.try_as<FrameworkElement>();
        if (fe) {
            if (predicate(fe)) return fe;
            auto desc = FindDescendant(fe, predicate);
            if (desc) return desc;
        }
    }
    return nullptr;
}

HMONITOR MonitorFromElement(FrameworkElement const& element) {
    try {
        auto peer = wuxap::FrameworkElementAutomationPeer::CreatePeerForElement(element);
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

void InjectSurfaces(std::shared_ptr<MonitorVisualState> state) {
    auto root = state->rootGrid.get();
    auto tray = state->systemTrayGrid.get();
    auto fullParent = state->fullBackgroundParent.get();
    auto backgroundFill = state->backgroundFill.get();
    if (!root || !tray || !fullParent || !backgroundFill) return;

    try {
        for (int scene = 0; scene < 3; scene++) {
            for (int role = 0; role < 3; role++) {
            int i = scene * 3 + role;
            wuxc::Border border;
            border.Name(SurfaceName(static_cast<Scene>(scene),
                                    static_cast<SurfaceRole>(role)));
            border.IsHitTestVisible(false);
            border.HorizontalAlignment(HorizontalAlignment::Stretch);
            border.VerticalAlignment(VerticalAlignment::Stretch);
            border.Visibility(Visibility::Collapsed);
            border.Opacity(0.0);
            state->surfaces[i] = border;

            if (role == static_cast<int>(SurfaceRole::Bar)) {
                uint32_t backgroundIndex = 0;
                if (fullParent.Children().IndexOf(backgroundFill,
                                                  backgroundIndex)) {
                    fullParent.Children().InsertAt(backgroundIndex + 1,
                                                   border);
                } else {
                    fullParent.Children().Append(border);
                }
            } else if (role == static_cast<int>(SurfaceRole::Tray)) {
                tray.Children().InsertAt(0, border);
            } else {
                root.Children().InsertAt(0, border);
            }
            }
        }

        wuxc::Grid stateEl;
        stateEl.Name(L"AdaptivePaletteState");
        stateEl.IsHitTestVisible(false);
        stateEl.Visibility(Visibility::Collapsed);
        stateEl.Tag(winrt::box_value(0));
        state->stateElement = stateEl;
        root.Children().Append(stateEl);

        std::weak_ptr<MonitorVisualState> weakState = state;
        state->layoutUpdatedToken = root.LayoutUpdated(
            [weakState](winrt::Windows::Foundation::IInspectable const&,
                        winrt::Windows::Foundation::IInspectable const&) {
                auto state = weakState.lock();
                if (!state || g_unloading) return;
                bool active = false;
                for (const auto& surface : state->surfaces) {
                    if (surface && surface.Visibility() == Visibility::Visible &&
                        surface.ActualWidth() > 0 && surface.ActualHeight() > 0) {
                        active = true;
                        break;
                    }
                }
                bool previous = state->adapterActive.exchange(
                    active, std::memory_order_acq_rel);
                if (IsDebugLoggingEnabled()) {
                    Wh_SetIntValue(L"diagnosticAdapterActive", active ? 1 : 0);
                }
                if (active != previous && g_workerWakeEvent) {
                    DebugLog(L"Adaptive Taskbar Palette: adapter monitor=%p "
                             L"active=%d", state->monitor, active);
                    SetEvent(g_workerWakeEvent);
                }
                state->layoutPasses++;
                if (!active && !state->missingAdapterLogged &&
                    state->layoutPasses >= 5) {
                    state->missingAdapterLogged = true;
                    DebugLog(L"Adaptive Taskbar Palette: no active Taskbar "
                             L"Styler adapter on monitor %p", state->monitor);
                }
            });
        state->layoutUpdatedRegistered = true;
        DebugLog(L"Adaptive Taskbar Palette: injected surfaces monitor=%p",
                 state->monitor);
    } catch (...) {
        Wh_Log(L"Failed to inject visual surfaces");
    }
}

void RemoveInjectedSurfaces(std::shared_ptr<MonitorVisualState> state) {
    auto root = state->rootGrid.get();
    auto tray = state->systemTrayGrid.get();
    auto fullParent = state->fullBackgroundParent.get();
    if (root && state->layoutUpdatedRegistered) {
        try {
            root.LayoutUpdated(state->layoutUpdatedToken);
        } catch (...) {
        }
        state->layoutUpdatedRegistered = false;
    }
    if (root) {
        try {
            for (int i = 0; i < 9; i++) {
                if (i % 3 == static_cast<int>(SurfaceRole::Main) &&
                    state->surfaces[i]) {
                    uint32_t index = 0;
                    if (root.Children().IndexOf(state->surfaces[i], index)) {
                        root.Children().RemoveAt(index);
                    }
                }
            }
            if (state->stateElement) {
                uint32_t index = 0;
                if (root.Children().IndexOf(state->stateElement, index)) {
                    root.Children().RemoveAt(index);
                }
            }
        } catch (...) {}
    }
    if (tray) {
        try {
            for (int i = 0; i < 9; i++) {
                if (i % 3 == static_cast<int>(SurfaceRole::Tray) &&
                    state->surfaces[i]) {
                    uint32_t index = 0;
                    if (tray.Children().IndexOf(state->surfaces[i], index)) {
                        tray.Children().RemoveAt(index);
                    }
                }
            }
        } catch (...) {}
    }
    if (fullParent) {
        try {
            for (int i = 0; i < 9; i++) {
                if (i % 3 == static_cast<int>(SurfaceRole::Bar) &&
                    state->surfaces[i]) {
                    uint32_t index = 0;
                    if (fullParent.Children().IndexOf(state->surfaces[i], index)) {
                        fullParent.Children().RemoveAt(index);
                    }
                }
            }
        } catch (...) {}
    }
}

// Hook functions and callbacks
void RegisterTaskbarVisuals(FrameworkElement const& trigger) {
    if (g_unloading || !trigger) return;
    HMONITOR monitor = MonitorFromElement(trigger);
    if (!monitor) return;

    auto xamlContent = trigger.XamlRoot().Content().try_as<FrameworkElement>();
    if (!xamlContent) return;

    auto root = FindDescendant(xamlContent, [](FrameworkElement const& element) {
        return element.Name() == L"RootGrid";
    }).try_as<wuxc::Grid>();

    auto tray = FindDescendant(xamlContent, [](FrameworkElement const& element) {
        return element.Name() == L"SystemTrayFrameGrid";
    }).try_as<wuxc::Grid>();

    auto backgroundFill = FindDescendant(
        xamlContent, [](FrameworkElement const& element) {
            return element.Name() == L"BackgroundFill";
        });
    auto fullParent =
        backgroundFill
            ? wuxm::VisualTreeHelper::GetParent(backgroundFill).try_as<wuxc::Grid>()
            : nullptr;

    if (!root || !tray || !fullParent) return;

    std::shared_ptr<MonitorVisualState> state;
    {
        std::lock_guard lock(g_visualsMutex);
        void* rootAbi = winrt::get_abi(root);
        for (auto iterator = g_visuals.begin(); iterator != g_visuals.end();) {
            auto existingRoot = (*iterator)->rootGrid.get();
            if (!existingRoot) {
                iterator = g_visuals.erase(iterator);
                continue;
            }
            if (winrt::get_abi(existingRoot) == rootAbi) {
                state = *iterator;
                break;
            }
            ++iterator;
        }
        if (!state) {
            state = std::make_shared<MonitorVisualState>();
            state->monitor = monitor;
            state->taskbarWnd = GetTaskbarForMonitor(monitor);
            state->rootGrid = winrt::make_weak(root);
            state->systemTrayGrid = winrt::make_weak(tray);
            state->fullBackgroundParent = winrt::make_weak(fullParent);
            state->backgroundFill = winrt::make_weak(backgroundFill);
            g_visuals.push_back(state);
            InjectSurfaces(state);
        }
    }

    UpdateMonitorScene(monitor);
    ReconcileMonitorVisuals(state);
}

// WinEvent-driven window tracking. A delayed full reconciliation is requested
// for event bursts, but no enumeration runs while the desktop is idle.
#ifndef EVENT_OBJECT_CLOAKED
#define EVENT_OBJECT_CLOAKED 0x8017
#define EVENT_OBJECT_UNCLOAKED 0x8018
#endif
constexpr DWORD kEventSystemPeekStart = 0x0021;
constexpr DWORD kEventSystemPeekEnd = 0x0022;
constexpr unsigned kSpecialPeek = 1u << 0;
constexpr unsigned kSpecialMultitasking = 1u << 1;
std::atomic<unsigned> g_specialViewReasons{0};
SpecialWindowTracker g_multitaskingWindows;

bool IsTaskbarWindow(HWND window) {
    if (!window) return false;
    wchar_t className[64]{};
    GetClassName(window, className, ARRAYSIZE(className));
    return _wcsicmp(className, L"Shell_TrayWnd") == 0 ||
           _wcsicmp(className, L"Shell_SecondaryTrayWnd") == 0;
}

bool IsWindowCloaked(HWND window) {
    DWORD cloaked = 0;
    return SUCCEEDED(DwmGetWindowAttribute(window, DWMWA_CLOAKED, &cloaked,
                                           sizeof(cloaked))) &&
           cloaked != 0;
}

bool IsWindowExcluded(HWND window, const Settings& settings) {
    if (settings.excludedPrograms.empty()) return false;
    DWORD processId = 0;
    GetWindowThreadProcessId(window, &processId);
    HANDLE process = OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, FALSE,
                                 processId);
    std::wstring path;
    std::wstring appId;
    if (process) {
        wchar_t buffer[32768]{};
        DWORD length = ARRAYSIZE(buffer);
        if (QueryFullProcessImageName(process, 0, buffer, &length)) {
            path.assign(buffer, length);
        }
        UINT32 appIdLength = 0;
        if (GetApplicationUserModelId(process, &appIdLength, nullptr) ==
                ERROR_INSUFFICIENT_BUFFER &&
            appIdLength > 1) {
            std::vector<wchar_t> appIdBuffer(appIdLength);
            if (GetApplicationUserModelId(process, &appIdLength,
                                          appIdBuffer.data()) == ERROR_SUCCESS) {
                appId.assign(appIdBuffer.data());
            }
        }
        CloseHandle(process);
    }
    path = Uppercase(std::move(path));
    if (settings.excludedPrograms.contains(path)) return true;
    size_t slash = path.find_last_of(L"\\/");
    if (slash != std::wstring::npos &&
        settings.excludedPrograms.contains(path.substr(slash + 1))) {
        return true;
    }
    return settings.excludedPrograms.contains(Uppercase(std::move(appId)));
}

bool IsWindowCandidate(HWND window, const Settings& settings) {
    if (!window || !IsWindow(window) || !IsWindowVisible(window) ||
        IsIconic(window) || IsWindowCloaked(window) ||
        IsTaskbarWindow(window) || window == GetShellWindow() ||
        (GetWindowLong(window, GWL_STYLE) & WS_CHILD) ||
        (GetWindowLong(window, GWL_EXSTYLE) & WS_EX_NOACTIVATE)) {
        return false;
    }
    HWND parent = GetAncestor(window, GA_PARENT);
    if (parent && parent != GetDesktopWindow()) return false;
    wchar_t className[64]{};
    GetClassName(window, className, ARRAYSIZE(className));
    if (_wcsicmp(className, L"Progman") == 0 ||
        _wcsicmp(className, L"WorkerW") == 0 ||
        _wcsicmp(className, L"LivePreview") == 0) {
        return false;
    }
    RECT bounds{};
    if (!GetWindowRect(window, &bounds) || IsRectEmpty(&bounds)) return false;
    return !IsWindowExcluded(window, settings);
}

bool IsFullscreenWindow(HWND window, HMONITOR monitor) {
    MONITORINFO info{sizeof(info)};
    RECT bounds{};
    return monitor && GetMonitorInfo(monitor, &info) &&
           SUCCEEDED(DwmGetWindowAttribute(window,
                                           DWMWA_EXTENDED_FRAME_BOUNDS,
                                           &bounds, sizeof(bounds))) &&
           EqualRect(&bounds, &info.rcMonitor);
}

std::optional<WindowRecord> GetWindowRecord(
    HWND window,
    const Settings& settings) {
    if (!IsWindowCandidate(window, settings)) return std::nullopt;
    HMONITOR monitor =
        MonitorFromWindow(window, MONITOR_DEFAULTTONEAREST);
    if (!monitor) return std::nullopt;
    WINDOWPLACEMENT placement{sizeof(placement)};
    bool maximized = GetWindowPlacement(window, &placement) &&
                     placement.showCmd == SW_SHOWMAXIMIZED;
    if (!maximized && IsFullscreenWindow(window, monitor)) {
        if (!settings.treatFullscreenAsMaximized) return std::nullopt;
        maximized = true;
    }
    return WindowRecord{monitor, maximized};
}

void AddWindowLocked(HWND window, const WindowRecord& record) {
    g_trackedWindows[window] = record;
    g_monitorWindows[record.monitor].insert(window);
    if (record.maximized) g_monitorMaximizedWindows[record.monitor].insert(window);
}

std::optional<HMONITOR> RemoveWindowLocked(HWND window) {
    auto existing = g_trackedWindows.find(window);
    if (existing == g_trackedWindows.end()) return std::nullopt;
    HMONITOR monitor = existing->second.monitor;
    g_monitorWindows[monitor].erase(window);
    g_monitorMaximizedWindows[monitor].erase(window);
    if (g_monitorWindows[monitor].empty()) g_monitorWindows.erase(monitor);
    if (g_monitorMaximizedWindows[monitor].empty())
        g_monitorMaximizedWindows.erase(monitor);
    g_trackedWindows.erase(existing);
    return monitor;
}

void UpdateMonitorScene(HMONITOR monitor) {
    if (!monitor) return;
    bool hasWindow = false;
    bool hasMaximized = false;
    {
        std::lock_guard lock(g_windowsMutex);
        auto windows = g_monitorWindows.find(monitor);
        auto maximized = g_monitorMaximizedWindows.find(monitor);
        hasWindow = windows != g_monitorWindows.end() && !windows->second.empty();
        hasMaximized = maximized != g_monitorMaximizedWindows.end() &&
                       !maximized->second.empty();
    }
    Scene resolved = g_specialViewReasons.load(std::memory_order_acquire)
                         ? Scene::Desktop
                         : ResolveScene(hasWindow, hasMaximized);
    if (IsDebugLoggingEnabled()) {
        Wh_SetIntValue(L"diagnosticResolvedScene",
                       static_cast<int>(resolved));
        Wh_SetIntValue(L"diagnosticHasWindow", hasWindow ? 1 : 0);
        Wh_SetIntValue(L"diagnosticHasMaximized", hasMaximized ? 1 : 0);
        Wh_SetIntValue(
            L"diagnosticSpecialReasons",
            static_cast<int>(g_specialViewReasons.load(std::memory_order_acquire)));
    }
    std::vector<std::shared_ptr<MonitorVisualState>> visuals;
    {
        std::lock_guard lock(g_visualsMutex);
        visuals = g_visuals;
    }
    for (const auto& visual : visuals) {
        if (visual->monitor != monitor) continue;
        Scene previous =
            visual->currentScene.exchange(resolved, std::memory_order_acq_rel);
        if (previous != resolved) {
            DebugLog(L"Adaptive Taskbar Palette: monitor=%p scene=%d",
                     monitor, static_cast<int>(resolved));
            ReconcileMonitorVisuals(visual);
        }
    }
}

void RefreshWindowTracking(HWND window) {
    Settings settings = GetSettingsSnapshot();
    auto replacement = GetWindowRecord(window, settings);
    std::optional<HMONITOR> oldMonitor;
    {
        std::lock_guard lock(g_windowsMutex);
        oldMonitor = RemoveWindowLocked(window);
        if (replacement) AddWindowLocked(window, *replacement);
    }
    if (oldMonitor) UpdateMonitorScene(*oldMonitor);
    if (replacement && (!oldMonitor || *oldMonitor != replacement->monitor)) {
        UpdateMonitorScene(replacement->monitor);
    } else if (replacement) {
        UpdateMonitorScene(replacement->monitor);
    }
}

void RebuildWindowTracking() {
    Settings settings = GetSettingsSnapshot();
    struct Context {
        const Settings* settings;
        std::unordered_map<HWND, WindowRecord> windows;
        std::unordered_map<HMONITOR, std::unordered_set<HWND>> byMonitor;
        std::unordered_map<HMONITOR, std::unordered_set<HWND>> maximized;
    } context{&settings};
    EnumWindows(
        [](HWND window, LPARAM parameter) -> BOOL {
            auto& context = *reinterpret_cast<Context*>(parameter);
            auto record = GetWindowRecord(window, *context.settings);
            if (record) {
                context.windows[window] = *record;
                context.byMonitor[record->monitor].insert(window);
                if (record->maximized)
                    context.maximized[record->monitor].insert(window);
            }
            return TRUE;
        },
        reinterpret_cast<LPARAM>(&context));

    std::unordered_set<HMONITOR> affected;
    {
        std::lock_guard lock(g_windowsMutex);
        for (const auto& [monitor, windows] : g_monitorWindows) {
            (void)windows;
            affected.insert(monitor);
        }
        for (const auto& [monitor, windows] : context.byMonitor) {
            (void)windows;
            affected.insert(monitor);
        }
        g_trackedWindows = std::move(context.windows);
        g_monitorWindows = std::move(context.byMonitor);
        g_monitorMaximizedWindows = std::move(context.maximized);
    }
    for (HMONITOR monitor : affected) UpdateMonitorScene(monitor);
}

bool IsMultitaskingViewWindow(HWND window) {
    DWORD processId = 0;
    DWORD threadId = GetWindowThreadProcessId(window, &processId);
    if (!threadId || processId != GetCurrentProcessId()) return false;
    HANDLE thread =
        OpenThread(THREAD_QUERY_LIMITED_INFORMATION, FALSE, threadId);
    if (!thread) return false;
    PWSTR description = nullptr;
    bool result = SUCCEEDED(GetThreadDescription(thread, &description)) &&
                  description && wcscmp(description, L"MultitaskingView") == 0;
    if (description) LocalFree(description);
    CloseHandle(thread);
    return result;
}

void SetSpecialView(unsigned reason, bool active) {
    if (active) {
        g_specialViewReasons.fetch_or(reason, std::memory_order_acq_rel);
    } else {
        g_specialViewReasons.fetch_and(~reason, std::memory_order_acq_rel);
    }
    std::vector<HMONITOR> monitors;
    {
        std::lock_guard lock(g_visualsMutex);
        for (const auto& visual : g_visuals) monitors.push_back(visual->monitor);
    }
    for (HMONITOR monitor : monitors) UpdateMonitorScene(monitor);
    SetEvent(g_workerWakeEvent);
}

void CALLBACK WinEventProc(HWINEVENTHOOK, DWORD event, HWND window,
                           LONG objectId, LONG, DWORD, DWORD) {
    if (g_unloading || !window || objectId != OBJID_WINDOW ||
        IsTaskbarWindow(window)) {
        return;
    }
    uintptr_t windowKey = reinterpret_cast<uintptr_t>(window);
    bool entering = ShouldActivateMultitaskingView(
        event, IsWindowVisible(window));
    bool leaving = event == EVENT_OBJECT_DESTROY ||
                   event == EVENT_OBJECT_HIDE ||
                   event == EVENT_OBJECT_CLOAKED;
    if (g_multitaskingWindows.Contains(windowKey)) {
        if (leaving && g_multitaskingWindows.Remove(windowKey)) {
            SetSpecialView(kSpecialMultitasking,
                           g_multitaskingWindows.Active());
        }
        return;
    }
    if (entering && IsMultitaskingViewWindow(window)) {
        g_multitaskingWindows.Add(windowKey);
        if (IsDebugLoggingEnabled()) {
            Wh_SetIntValue(L"diagnosticMultitaskingEnterEvent",
                           static_cast<int>(event));
            Wh_SetIntValue(L"diagnosticMultitaskingVisible",
                           IsWindowVisible(window) ? 1 : 0);
            Wh_SetIntValue(L"diagnosticMultitaskingCloaked",
                           IsWindowCloaked(window) ? 1 : 0);
            Wh_SetIntValue(L"diagnosticMultitaskingCount",
                           g_multitaskingWindows.Count());
        }
        SetSpecialView(kSpecialMultitasking, true);
        return;
    }
    RefreshWindowTracking(window);
    SetEvent(g_workerWakeEvent);
}

void CALLBACK PeekEventProc(HWINEVENTHOOK, DWORD event, HWND, LONG, LONG,
                            DWORD, DWORD) {
    SetSpecialView(kSpecialPeek, event == kEventSystemPeekStart);
}

void CALLBACK ForegroundEventProc(HWINEVENTHOOK, DWORD, HWND window, LONG,
                                  LONG, DWORD, DWORD) {
    if (g_unloading || !window) return;
    RefreshWindowTracking(window);
    SetEvent(g_workerWakeEvent);
}

void CALLBACK MinimizeEventProc(HWINEVENTHOOK, DWORD, HWND window, LONG,
                                LONG, DWORD, DWORD) {
    if (g_unloading || !window || IsTaskbarWindow(window)) return;
    RefreshWindowTracking(window);
    SetEvent(g_workerWakeEvent);
}

HANDLE g_eventThread = nullptr;
HANDLE g_eventThreadReady = nullptr;

DWORD WINAPI EventThreadProc(void*) {
    MSG message{};
    PeekMessage(&message, nullptr, WM_USER, WM_USER, PM_NOREMOVE);
    HWINEVENTHOOK objectHook1 = SetWinEventHook(
        EVENT_OBJECT_CREATE, EVENT_OBJECT_HIDE, nullptr, WinEventProc, 0, 0,
        WINEVENT_OUTOFCONTEXT);
    HWINEVENTHOOK objectHook2 = SetWinEventHook(
        EVENT_OBJECT_LOCATIONCHANGE, EVENT_OBJECT_LOCATIONCHANGE, nullptr,
        WinEventProc, 0, 0, WINEVENT_OUTOFCONTEXT);
    HWINEVENTHOOK objectHook3 = SetWinEventHook(
        EVENT_OBJECT_CLOAKED, EVENT_OBJECT_UNCLOAKED, nullptr, WinEventProc,
        0, 0, WINEVENT_OUTOFCONTEXT);
    HWINEVENTHOOK peekHook = SetWinEventHook(
        kEventSystemPeekStart, kEventSystemPeekEnd, nullptr, PeekEventProc, 0,
        0, WINEVENT_OUTOFCONTEXT);
    HWINEVENTHOOK foregroundHook = SetWinEventHook(
        EVENT_SYSTEM_FOREGROUND, EVENT_SYSTEM_FOREGROUND, nullptr,
        ForegroundEventProc, 0, 0, WINEVENT_OUTOFCONTEXT);
    HWINEVENTHOOK minimizeHook = SetWinEventHook(
        EVENT_SYSTEM_MINIMIZESTART, EVENT_SYSTEM_MINIMIZEEND, nullptr,
        MinimizeEventProc, 0, 0, WINEVENT_OUTOFCONTEXT);
    SetEvent(g_eventThreadReady);
    while (GetMessage(&message, nullptr, 0, 0) > 0) {
        if (!message.hwnd && message.message == WM_APP) PostQuitMessage(0);
        TranslateMessage(&message);
        DispatchMessage(&message);
    }
    if (objectHook1) UnhookWinEvent(objectHook1);
    if (objectHook2) UnhookWinEvent(objectHook2);
    if (objectHook3) UnhookWinEvent(objectHook3);
    if (peekHook) UnhookWinEvent(peekHook);
    if (foregroundHook) UnhookWinEvent(foregroundHook);
    if (minimizeHook) UnhookWinEvent(minimizeHook);
    return 0;
}

void QueueTaskbarScan(void* pThis) {
    static thread_local bool pending = false;
    if (pending || g_unloading) return;
    try {
        void* unknownPointer = reinterpret_cast<void**>(pThis) + 3;
        winrt::Windows::Foundation::IUnknown unknown;
        winrt::copy_from_abi(unknown, unknownPointer);
        auto element = unknown.try_as<FrameworkElement>();
        if (element && element.Dispatcher()) {
            pending = true;
            auto weak = winrt::make_weak(element);
            element.Dispatcher().RunAsync(
                winrt::Windows::UI::Core::CoreDispatcherPriority::Low,
                [weak]() {
                    pending = false;
                    if (auto element = weak.get()) RegisterTaskbarVisuals(element);
                });
        }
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
    if (!module) return false;
    WindhawkUtils::SYMBOL_HOOK hooks[] = {
        {{LR"(private: void __cdecl winrt::Taskbar::implementation::TaskListButton::UpdateVisualStates(void))"},
         &TaskListButton_UpdateVisualStates_Original,
         TaskListButton_UpdateVisualStates_Hook},
        {{LR"(private: void __cdecl winrt::Taskbar::implementation::ExperienceToggleButton::UpdateVisualStates(void))"},
         &ExperienceToggleButton_UpdateVisualStates_Original,
         ExperienceToggleButton_UpdateVisualStates_Hook, true},
    };
    return HookSymbols(module, hooks, ARRAYSIZE(hooks));
}

HMODULE GetTaskbarViewModule() {
    HMODULE module = GetModuleHandle(L"Taskbar.View.dll");
    return module ? module : GetModuleHandle(L"ExplorerExtensions.dll");
}

std::atomic<bool> g_taskbarViewDllLoaded{false};
using LoadLibraryExW_t = decltype(&LoadLibraryExW);
LoadLibraryExW_t LoadLibraryExW_Original;

HMODULE WINAPI LoadLibraryExW_Hook(LPCWSTR fileName, HANDLE file, DWORD flags) {
    HMODULE module = LoadLibraryExW_Original(fileName, file, flags);
    if (module && !g_taskbarViewDllLoaded &&
        GetTaskbarViewModule() == module &&
        !g_taskbarViewDllLoaded.exchange(true)) {
        if (HookTaskbarViewSymbols(module)) Wh_ApplyHookOperations();
    }
    return module;
}

} // namespace adaptive_taskbar_palette

// Windhawk mod entry points
BOOL Wh_ModInit() {
    using namespace adaptive_taskbar_palette;

    UpdateSettings();

    g_workerWakeEvent = CreateEvent(nullptr, FALSE, FALSE, nullptr);
    g_workerStopEvent = CreateEvent(nullptr, TRUE, FALSE, nullptr);
    if (!g_workerWakeEvent || !g_workerStopEvent) return FALSE;

    RebuildWindowTracking();
    if (HMODULE module = GetTaskbarViewModule()) {
        g_taskbarViewDllLoaded = true;
        if (!HookTaskbarViewSymbols(module)) return FALSE;
    } else {
        HMODULE kernelBase = GetModuleHandle(L"kernelbase.dll");
        auto loadLibraryEx = reinterpret_cast<LoadLibraryExW_t>(
            GetProcAddress(kernelBase, "LoadLibraryExW"));
        if (!loadLibraryEx || !WindhawkUtils::SetFunctionHook(
                                  loadLibraryEx, LoadLibraryExW_Hook,
                                  &LoadLibraryExW_Original)) {
            return FALSE;
        }
    }

    g_eventThreadReady = CreateEvent(nullptr, TRUE, FALSE, nullptr);
    if (!g_eventThreadReady) return FALSE;
    g_eventThread = CreateThread(nullptr, 0, EventThreadProc, nullptr, 0, nullptr);
    if (!g_eventThread) return FALSE;
    WaitForSingleObject(g_eventThreadReady, INFINITE);
    CloseHandle(g_eventThreadReady);
    g_eventThreadReady = nullptr;

    g_workerThread =
        CreateThread(nullptr, 0, WorkerThreadProc, nullptr, 0, nullptr);
    if (!g_workerThread) return FALSE;
    SetEvent(g_workerWakeEvent);

    return TRUE;
}

void Wh_ModUninit() {
    using namespace adaptive_taskbar_palette;

    g_unloading = true;
    if (g_workerStopEvent) SetEvent(g_workerStopEvent);

    if (g_workerThread) {
        WaitForSingleObject(g_workerThread, INFINITE);
        CloseHandle(g_workerThread);
    }
    if (g_workerWakeEvent) CloseHandle(g_workerWakeEvent);
    if (g_workerStopEvent) CloseHandle(g_workerStopEvent);
    g_workerThread = nullptr;
    g_workerWakeEvent = nullptr;
    g_workerStopEvent = nullptr;

    if (g_eventThread) {
        PostThreadMessage(GetThreadId(g_eventThread), WM_APP, 0, 0);
        WaitForSingleObject(g_eventThread, INFINITE);
        CloseHandle(g_eventThread);
        g_eventThread = nullptr;
    }

    // Remove surfaces on UI thread
    std::vector<std::shared_ptr<MonitorVisualState>> visuals;
    {
        std::lock_guard lock(g_visualsMutex);
        visuals = std::move(g_visuals);
    }
    for (auto const& state : visuals) {
        auto root = state->rootGrid.get();
        if (root && root.Dispatcher()) {
            auto dispatcher = root.Dispatcher();
            if (dispatcher.HasThreadAccess()) {
                RemoveInjectedSurfaces(state);
            } else {
                try {
                    dispatcher.RunAsync(
                        winrt::Windows::UI::Core::CoreDispatcherPriority::Normal,
                        [state]() { RemoveInjectedSurfaces(state); }).get();
                } catch (...) {
                }
            }
        }
    }
    {
        std::lock_guard lock(g_windowsMutex);
        g_trackedWindows.clear();
        g_monitorWindows.clear();
        g_monitorMaximizedWindows.clear();
    }
    g_paletteCache.Clear();
}

void Wh_ModSettingsChanged() {
    using namespace adaptive_taskbar_palette;
    UpdateSettings();
    RebuildWindowTracking();
    std::vector<std::shared_ptr<MonitorVisualState>> visuals;
    {
        std::lock_guard lock(g_visualsMutex);
        visuals = g_visuals;
    }
    for (auto const& state : visuals) {
        adaptive_taskbar_palette::ReconcileMonitorVisuals(state);
    }
    SetEvent(g_workerWakeEvent);
}

#endif // ADAPTIVE_TASKBAR_PALETTE_LOGIC_TEST

param(
    [switch]$CheckLiveExplorer
)

$ErrorActionPreference = 'Stop'

function Normalize-ModuleName {
    param([string]$PathOrName)

    $name = Split-Path -Leaf $PathOrName
    $lower = $name.ToLowerInvariant()

    if ($lower.EndsWith('.wh.dll')) {
        $lower = $lower.Substring(0, $lower.Length - 7)
    } elseif ($lower.EndsWith('.dll')) {
        $lower = $lower.Substring(0, $lower.Length - 4)
    } elseif ($lower.EndsWith('.exe')) {
        $lower = $lower.Substring(0, $lower.Length - 4)
    } elseif ($lower.EndsWith('.wh')) {
        $lower = $lower.Substring(0, $lower.Length - 3)
    }

    if ($lower.StartsWith('windhawk-mod-')) {
        $lower = $lower.Substring(13)
    }

    return $lower
}

function Classify-ModuleName {
    param([string]$PathOrName)

    $norm = Normalize-ModuleName $PathOrName

    if ($norm -eq 'taskbar-styler') {
        return 'TaskbarStyler'
    }
    if ($norm -eq 'dynamic-taskbar-transparency') {
        return 'DynamicTaskbarTransparency'
    }
    if ($norm -eq 'translucenttb' -or $norm.StartsWith('translucenttb-') -or $norm.StartsWith('translucenttb_')) {
        return 'TranslucentTB'
    }
    if ($norm -eq 'taskbar-background-helper') {
        return 'TaskbarBackgroundHelper'
    }
    if ($norm -eq 'explorerblurmica' -or $norm.StartsWith('explorerblurmica')) {
        return 'ExplorerBlurMica'
    }
    return 'None'
}

Write-Host "Verifying normalized conflict module classifications..."

$positiveCases = @(
    @{ Name = 'taskbar-styler'; Expected = 'TaskbarStyler' },
    @{ Name = 'taskbar-styler.wh.dll'; Expected = 'TaskbarStyler' },
    @{ Name = 'windhawk-mod-taskbar-styler.dll'; Expected = 'TaskbarStyler' },
    @{ Name = 'C:\Windhawk\mods\taskbar-styler.wh.dll'; Expected = 'TaskbarStyler' },
    @{ Name = 'Taskbar-Styler.DLL'; Expected = 'TaskbarStyler' },
    @{ Name = 'dynamic-taskbar-transparency'; Expected = 'DynamicTaskbarTransparency' },
    @{ Name = 'dynamic-taskbar-transparency.wh.dll'; Expected = 'DynamicTaskbarTransparency' },
    @{ Name = 'windhawk-mod-dynamic-taskbar-transparency.dll'; Expected = 'DynamicTaskbarTransparency' },
    @{ Name = 'TranslucentTB.exe'; Expected = 'TranslucentTB' },
    @{ Name = 'TranslucentTB.dll'; Expected = 'TranslucentTB' },
    @{ Name = 'TranslucentTB-x64.dll'; Expected = 'TranslucentTB' },
    @{ Name = 'C:\Program Files\TranslucentTB\TranslucentTB.exe'; Expected = 'TranslucentTB' },
    @{ Name = 'taskbar-background-helper'; Expected = 'TaskbarBackgroundHelper' },
    @{ Name = 'taskbar-background-helper.wh.dll'; Expected = 'TaskbarBackgroundHelper' },
    @{ Name = 'windhawk-mod-taskbar-background-helper.dll'; Expected = 'TaskbarBackgroundHelper' },
    @{ Name = 'ExplorerBlurMica.dll'; Expected = 'ExplorerBlurMica' },
    @{ Name = 'ExplorerBlurMica64.dll'; Expected = 'ExplorerBlurMica' },
    @{ Name = 'explorerblurmica'; Expected = 'ExplorerBlurMica' }
)

foreach ($testCase in $positiveCases) {
    $actual = Classify-ModuleName $testCase.Name
    if ($actual -ne $testCase.Expected) {
        throw "Positive classification failed for '$($testCase.Name)': expected $($testCase.Expected), got $actual"
    }
}
Write-Host "  -> All $($positiveCases.Count) positive conflict patterns classified correctly."

$negativeCases = @(
    'explorer.exe',
    'shell32.dll',
    'uxtheme.dll',
    'twinui.pcshell.dll',
    'windows.ui.xaml.dll',
    'kernel32.dll',
    'user32.dll',
    'windhawk.dll',
    'adaptive-taskbar-morph.wh.dll',
    'clock-seconds.wh.dll',
    'taskbar-volume-control.wh.dll'
)

foreach ($neg in $negativeCases) {
    $actual = Classify-ModuleName $neg
    if ($actual -ne 'None') {
        throw "Negative classification failed: '$neg' was falsely classified as $actual"
    }
}
Write-Host "  -> All $($negativeCases.Count) negative modules confirmed non-conflicting."

# Run pure C++ conflict tests
$workspace = Split-Path -Parent $PSScriptRoot
$compiler = 'C:\Program Files\Windhawk\Compiler\bin\clang++.exe'
$modSource = Join-Path $workspace 'mods\adaptive-taskbar-morph.wh.cpp'
$marker = '// === Runtime implementation ==='
$conflictTestCpp = Join-Path $workspace 'tests\adaptive-taskbar-morph-conflict-tests.cpp'
$conflictTestExe = Join-Path $workspace '.adaptive-taskbar-morph-conflict-tests.exe'
$pureHeaderDir = Join-Path $env:TEMP ("atm-pure-logic-" + [guid]::NewGuid().ToString('N'))
New-Item -ItemType Directory -Force -Path $pureHeaderDir | Out-Null
$pureHeaderPath = Join-Path $pureHeaderDir 'adaptive_taskbar_morph_pure.hpp'

try {
    $allLines = [IO.File]::ReadAllLines($modSource)
    $markerIndex = [Array]::IndexOf($allLines, $marker)
    if ($markerIndex -lt 0) {
        throw "Pure/runtime separator marker not found in $modSource"
    }
    [IO.File]::WriteAllLines($pureHeaderPath, $allLines[0..($markerIndex - 1)], [Text.UTF8Encoding]::new($false))

    Write-Host "Compiling and running pure C++ conflict tests..."
    & $compiler '-std=c++23' '-Wall' '-Wextra' '-Werror' '-static' "-I$pureHeaderDir" $conflictTestCpp '-o' $conflictTestExe
    if ($LASTEXITCODE -ne 0) {
        throw "Conflict tests compilation failed with exit code $LASTEXITCODE"
    }

    & $conflictTestExe
    if ($LASTEXITCODE -ne 0) {
        throw "Conflict tests execution failed with exit code $LASTEXITCODE"
    }
}
finally {
    Remove-Item -Path $conflictTestExe -Force -ErrorAction SilentlyContinue
    if (Test-Path -LiteralPath $pureHeaderDir) {
        Remove-Item -LiteralPath $pureHeaderDir -Recurse -Force -ErrorAction SilentlyContinue
    }
}
Write-Host "  -> Pure C++ conflict tests passed."

if ($CheckLiveExplorer) {
    Write-Host "Checking loaded modules in live explorer.exe..."
    $explorerProc = Get-Process -Name 'explorer' -ErrorAction SilentlyContinue | Select-Object -First 1
    if ($explorerProc) {
        $foundConflict = $false
        foreach ($mod in $explorerProc.Modules) {
            $class = Classify-ModuleName $mod.ModuleName
            if ($class -ne 'None') {
                Write-Warning "Live conflicting module detected: $($mod.ModuleName) ($class)"
                $foundConflict = $true
            }
        }
        if (-not $foundConflict) {
            Write-Host "  -> Live explorer.exe is clean (no conflicting taskbar modules loaded)."
        }
    }
}

Write-Host "Conflict verification completed successfully."

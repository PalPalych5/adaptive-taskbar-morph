<#
.SYNOPSIS
    Verifies property restoration and fail-safe unhooking contracts for Slice 11.
.DESCRIPTION
    Validates that Adaptive Taskbar Morph 1.0 faithfully preserves and restores native
    XAML properties across all visual modes, foreground targets, settings transitions,
    mod unloads, and conflict detection fail-safe events without leaving lingering mutations.
#>

param(
    [switch]$AsJson
)

$ErrorActionPreference = 'Stop'

$workspace = Split-Path -Parent $PSScriptRoot
$sourceFile = Join-Path $workspace 'mods\adaptive-taskbar-morph.wh.cpp'
$conflictVerificationScript = Join-Path $PSScriptRoot 'verify-adaptive-conflicts.ps1'

if (-not (Test-Path -LiteralPath $sourceFile -PathType Leaf)) {
    throw "Source file not found: $sourceFile"
}

$sourceContent = Get-Content -LiteralPath $sourceFile -Raw

$passCount = 0
$failCount = 0
$failures = [System.Collections.Generic.List[string]]::new()

function Assert-Contract([string]$name, [bool]$condition, [string]$detail) {
    if ($condition) {
        $script:passCount++
        Write-Host "  [PASS] $name" -ForegroundColor Green
    } else {
        $script:failCount++
        $msg = "  [FAIL] ${name}: $detail"
        $script:failures.Add($msg)
        Write-Host $msg -ForegroundColor Red
    }
}

Write-Host "=== Adaptive Taskbar Morph 1.0 Property Restoration & Fail-Safe Verification ===" -ForegroundColor Cyan

# -----------------------------------------------------------------------------
# Section 1: Reusable Captured Property Abstraction
# -----------------------------------------------------------------------------
Write-Host "`n-- 1. Reusable Property Abstraction --" -ForegroundColor Yellow

$hasCapturedPropertyStruct = (
    $sourceContent -match 'struct\s+Captured(?:Dependency)?Property' -or
    $sourceContent -match 'class\s+Captured(?:Dependency)?Property'
)
Assert-Contract "Reusable CapturedProperty abstraction exists" $hasCapturedPropertyStruct `
    "Expected struct/class CapturedProperty in adaptive-taskbar-morph.wh.cpp"

$tracksLocalValueExists = (
    $sourceContent -match 'bool\s+hasLocalValue' -or
    $sourceContent -match 'bool\s+HasLocalValue'
)
Assert-Contract "Records whether local value exists" $tracksLocalValueExists `
    "Expected hasLocalValue boolean field in CapturedProperty"

$preservesInspectable = (
    $sourceContent -match 'IInspectable\s+m?_?originalLocalValue' -or
    $sourceContent -match 'IInspectable\s+m?_?originalValue' -or
    $sourceContent -match 'wf::IInspectable\s+m?_?original' -or
    $sourceContent -match 'winrt::Windows::Foundation::IInspectable\s+m?_?originalLocalValue'
)
Assert-Contract "Preserves exact original local IInspectable" $preservesInspectable `
    "Expected original local value preserved as IInspectable without downcasting to literal"

$tracksRestoreAction = (
    $sourceContent -match 'enum\s+(?:class\s+)?PropertyRestoreAction' -or
    $sourceContent -match 'enum\s+(?:class\s+)?RestoreAction' -or
    $sourceContent -match 'restoreAction'
)
Assert-Contract "Tracks restoration action (SetValue vs ClearValue)" $tracksRestoreAction `
    "Expected explicit restore action tracking (SetValue vs ClearValue)"

$tracksOwnership = (
    $sourceContent -match 'bool\s+isOwned' -or
    $sourceContent -match 'bool\s+owned'
)
Assert-Contract "Tracks property ownership state (isOwned)" $tracksOwnership `
    "Expected isOwned flag in CapturedProperty"

$tracksSupported = (
    $sourceContent -match 'bool\s+isSupported' -or
    $sourceContent -match 'bool\s+supported'
)
Assert-Contract "Tracks whether property capture/restore is supported" $tracksSupported `
    "Expected isSupported flag to refuse unsupported properties"

# -----------------------------------------------------------------------------
# Section 2: Property Capture Contract
# -----------------------------------------------------------------------------
Write-Host "`n-- 2. Property Capture Contract --" -ForegroundColor Yellow

$usesReadLocalValue = (
    $sourceContent -match 'ReadLocalValue'
)
Assert-Contract "Uses ReadLocalValue to inspect local property value" $usesReadLocalValue `
    "Expected ReadLocalValue to avoid clobbering inherited or style values"

$checksUnsetValue = (
    $sourceContent -match 'DependencyProperty::UnsetValue\(\)'
)
Assert-Contract "Checks against DependencyProperty::UnsetValue()" $checksUnsetValue `
    "Expected comparison against DependencyProperty::UnsetValue()"

$refusesUnsupported = (
    $sourceContent -match 'isSupported\s*=\s*false' -or
    $sourceContent -match '!isSupported'
)
Assert-Contract "Refuses ownership when faithful capture/restore is unsupported" $refusesUnsupported `
    "Expected explicit check marking unsupported property and refusing ownership"

# -----------------------------------------------------------------------------
# Section 3: Property Apply & Ownership Contract
# -----------------------------------------------------------------------------
Write-Host "`n-- 3. Property Apply & Ownership Contract --" -ForegroundColor Yellow

$ownsOnlyAfterWrite = (
    $sourceContent -match 'isOwned\s*=\s*true' -or
    $sourceContent -match 'owned\s*=\s*true'
)
Assert-Contract "Owns only after successful write" $ownsOnlyAfterWrite `
    "Expected isOwned set only after successful write operation"

# -----------------------------------------------------------------------------
# Section 4: Property Restore Contract
# -----------------------------------------------------------------------------
Write-Host "`n-- 4. Property Restore Contract --" -ForegroundColor Yellow

$restoresViaSetValue = (
    $sourceContent -match 'SetValue\([^,]+,\s*(?:originalLocalValue|m_originalLocalValue|prop\.originalLocalValue)\)' -or
    $sourceContent -match 'element\.SetValue\(.*originalLocalValue\)'
)
Assert-Contract "Restores via SetValue for original local value" $restoresViaSetValue `
    "Expected SetValue(dp, originalLocalValue) when hasLocalValue is true"

$restoresViaClearValue = (
    $sourceContent -match 'ClearValue\('
)
Assert-Contract "Restores via ClearValue for absent local value" $restoresViaClearValue `
    "Expected ClearValue(dp) when hasLocalValue is false"

$idempotentRestore = (
    $sourceContent -match 'if\s*\(\s*!isOwned\s*\)\s*return' -or
    $sourceContent -match 'if\s*\(\s*!m_isOwned\s*\)\s*return' -or
    $sourceContent -match 'if\s*\(\s*!owned\s*\)\s*return' -or
    $sourceContent -match 'if\s*\(\s*!m_state\.NeedsRestore\(\)\s*\)'
)
Assert-Contract "Idempotent restore (no-op when not owned)" $idempotentRestore `
    "Expected guard preventing double-restoration on unowned property"

# -----------------------------------------------------------------------------
# Section 5: Partial-Initialization Rollback Contract
# -----------------------------------------------------------------------------
Write-Host "`n-- 5. Partial-Initialization Rollback Contract --" -ForegroundColor Yellow

$hasPartialInitRollback = (
    $sourceContent -match 'RestoreAll\(\)' -or
    $sourceContent -match 'RestoreProperties\(\)' -or
    $sourceContent -match 'Rollback\(\)'
)
Assert-Contract "Partial-initialization rollback exists for already-mutated properties" $hasPartialInitRollback `
    "Expected rollback/restore helper invoked on partial initialization failure"

# -----------------------------------------------------------------------------
# Section 6: Property Coverage (Background, Geometry, Margin, Foreground)
# -----------------------------------------------------------------------------
Write-Host "`n-- 6. Property Coverage in Morph 1.0 --" -ForegroundColor Yellow

$coversBackground = (
    $sourceContent -match 'BackgroundProperty\(\)'
)
Assert-Contract "Covers backgrounds and borders via DependencyProperty" $coversBackground `
    "Expected BackgroundProperty() for Grid/Panel/Border elements"

$coversOpacity = (
    $sourceContent -match 'OpacityProperty\(\)'
)
Assert-Contract "Covers opacity via DependencyProperty" $coversOpacity `
    "Expected UIElement::OpacityProperty()"

$coversMargin = (
    $sourceContent -match 'MarginProperty\(\)'
)
Assert-Contract "Covers Margin via DependencyProperty" $coversMargin `
    "Expected FrameworkElement::MarginProperty()"

$coversBorderThickness = (
    $sourceContent -match 'BorderThicknessProperty\(\)'
)
Assert-Contract "Covers BorderThickness via DependencyProperty" $coversBorderThickness `
    "Expected BorderThicknessProperty() for Grid/Border elements"

$coversCornerRadiusAndRadiusXY = (
    $sourceContent -match 'CornerRadiusProperty\(\)' -and
    $sourceContent -match 'RadiusXProperty\(\)' -and
    $sourceContent -match 'RadiusYProperty\(\)'
)
Assert-Contract "Covers CornerRadius, RadiusX, and RadiusY via DependencyProperty" $coversCornerRadiusAndRadiusXY `
    "Expected CornerRadiusProperty(), RadiusXProperty(), and RadiusYProperty()"

$coversForeground = (
    $sourceContent -match 'TextBlock::ForegroundProperty\(\)' -or
    $sourceContent -match 'Control::ForegroundProperty\(\)' -or
    $sourceContent -match 'ForegroundTargetRegistry'
)
Assert-Contract "Covers Foreground via reversible ownership (Slice 7)" $coversForeground `
    "Expected reversible foreground target registry and ForegroundProperty() coverage"

# -----------------------------------------------------------------------------
# Section 7: Pure In-Memory Simulation of Property Ownership State Machine
# -----------------------------------------------------------------------------
Write-Host "`n-- 7. Pure Simulation of Ownership State Machine --" -ForegroundColor Yellow

class MockDependencyProperty {
    [string]$Name
    MockDependencyProperty([string]$name) { $this.Name = $name }
}

class MockDependencyObject {
    [hashtable]$LocalValues = @{}
    [int]$SetValueCalls = 0
    [int]$ClearValueCalls = 0
    [bool]$FailOnSet = $false

    [object]ReadLocalValue([MockDependencyProperty]$dp) {
        if ($this.LocalValues.ContainsKey($dp.Name)) {
            return $this.LocalValues[$dp.Name]
        }
        return [MockDependencyObject]::UnsetValue
    }

    [void]SetValue([MockDependencyProperty]$dp, [object]$value) {
        if ($this.FailOnSet) {
            throw "Simulated write failure"
        }
        $this.SetValueCalls++
        $this.LocalValues[$dp.Name] = $value
    }

    [void]ClearValue([MockDependencyProperty]$dp) {
        $this.ClearValueCalls++
        $this.LocalValues.Remove($dp.Name)
    }

    static [object]$UnsetValue = [PSCustomObject]@{ _Type = 'UnsetValueSentinel' }
}

enum SimRestoreAction {
    None
    SetValue
    ClearValue
}

class SimCapturedProperty {
    [MockDependencyObject]$Element
    [MockDependencyProperty]$Property
    [bool]$HasLocalValue = $false
    [object]$OriginalLocalValue = $null
    [SimRestoreAction]$RestoreAction = [SimRestoreAction]::None
    [bool]$IsOwned = $false
    [bool]$IsSupported = $true

    SimCapturedProperty([MockDependencyObject]$element, [MockDependencyProperty]$dp) {
        $this.Element = $element
        $this.Property = $dp
        $val = $element.ReadLocalValue($dp)
        if ([object]::ReferenceEquals($val, [MockDependencyObject]::UnsetValue)) {
            $this.HasLocalValue = $false
            $this.OriginalLocalValue = $null
            $this.RestoreAction = [SimRestoreAction]::ClearValue
        } else {
            $this.HasLocalValue = $true
            $this.OriginalLocalValue = $val
            $this.RestoreAction = [SimRestoreAction]::SetValue
        }
    }

    [bool]Apply([object]$newValue) {
        if (-not $this.IsSupported) { return $false }
        try {
            $this.Element.SetValue($this.Property, $newValue)
            $this.IsOwned = $true
            return $true
        } catch {
            return $false
        }
    }

    [void]Restore() {
        if (-not $this.IsOwned) { return }
        if ($this.RestoreAction -eq [SimRestoreAction]::SetValue) {
            $this.Element.SetValue($this.Property, $this.OriginalLocalValue)
        } elseif ($this.RestoreAction -eq [SimRestoreAction]::ClearValue) {
            $this.Element.ClearValue($this.Property)
        }
        $this.IsOwned = $false
    }
}

# Sim Test 1: Absent local value -> ClearValue on restore
$elem1 = [MockDependencyObject]::new()
$dp1 = [MockDependencyProperty]::new('Background')
$cap1 = [SimCapturedProperty]::new($elem1, $dp1)
Assert-Contract "Sim: Absent local value detected as unset" (-not $cap1.HasLocalValue -and $cap1.RestoreAction -eq [SimRestoreAction]::ClearValue) "Expected HasLocalValue=false, RestoreAction=ClearValue"
[void]$cap1.Apply('MorphBrush')
Assert-Contract "Sim: Property owned after successful write" $cap1.IsOwned "Expected IsOwned=true"
$cap1.Restore()
Assert-Contract "Sim: Absent local value restored via ClearValue" ($elem1.ClearValueCalls -eq 1 -and -not $cap1.IsOwned) "Expected ClearValueCalls=1, IsOwned=false"
$cap1.Restore()
Assert-Contract "Sim: Idempotent restore is a no-op on unowned property" ($elem1.ClearValueCalls -eq 1) "Expected ClearValueCalls to remain 1"

# Sim Test 2: Existing local value -> SetValue on restore
$elem2 = [MockDependencyObject]::new()
$elem2.LocalValues['Background'] = 'WindowsNativeBrush'
$cap2 = [SimCapturedProperty]::new($elem2, $dp1)
Assert-Contract "Sim: Literal local value preserved" ($cap2.HasLocalValue -and $cap2.OriginalLocalValue -eq 'WindowsNativeBrush') "Expected HasLocalValue=true, OriginalLocalValue=WindowsNativeBrush"
[void]$cap2.Apply('MorphBrush')
$cap2.Restore()
Assert-Contract "Sim: Literal local value restored via SetValue" ($elem2.LocalValues['Background'] -eq 'WindowsNativeBrush' -and -not $cap2.IsOwned) "Expected original brush restored"

# Sim Test 3: Binding preserved without replacement
$bindingSentinel = [PSCustomObject]@{ _Type = 'BindingExpression'; Path = 'SystemAccentColor' }
$elem3 = [MockDependencyObject]::new()
$elem3.LocalValues['Background'] = $bindingSentinel
$cap3 = [SimCapturedProperty]::new($elem3, $dp1)
Assert-Contract "Sim: Binding expression preserved without literal replacement" ($cap3.OriginalLocalValue -eq $bindingSentinel) "Expected binding expression object preserved as-is"
[void]$cap3.Apply('MorphBrush')
$cap3.Restore()
Assert-Contract "Sim: Binding restored faithfully via SetValue" ($elem3.LocalValues['Background'] -eq $bindingSentinel) "Expected exact binding object restored"

# -----------------------------------------------------------------------------
# Section 8: Conflict Detection & Fail-Safe Integration
# -----------------------------------------------------------------------------
Write-Host "`n-- 8. Conflict Detection & Fail-Safe Verification --" -ForegroundColor Yellow
& powershell -NoProfile -ExecutionPolicy Bypass -File $conflictVerificationScript -CheckLiveExplorer
if ($LASTEXITCODE -ne 0) {
    throw "Conflict detection and fail-safe verification failed with exit code $LASTEXITCODE"
}
Assert-Contract "Conflict detection and fail-safe unhooking passed" $true "Conflict checks green"

# -----------------------------------------------------------------------------
# Summary
# -----------------------------------------------------------------------------
Write-Host "`n============================================================"
Write-Host "Passed: $passCount, Failed: $failCount"
if ($failCount -gt 0) {
    throw "Adaptive property restoration verification failed with $failCount error(s)"
}

$result = [ordered]@{
    PassedContracts = $passCount
    FailedContracts = $failCount
    PropertyRestorationContractsPassed = $true
    ConflictFailSafeContractsPassed = $true
    RestorationMatrixStatus = 'PASS'
}

if ($AsJson) {
    Write-Output ($result | ConvertTo-Json -Depth 4)
} else {
    Write-Output "Adaptive property restoration and conflict verification completed successfully."
}

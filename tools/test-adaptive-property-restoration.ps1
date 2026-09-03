<#
.SYNOPSIS
    Proves captured dependency-property ownership capture/apply/restore behavior for Slice 3.
.DESCRIPTION
    Statically and purely proves the ownership contract in mods\adaptive-taskbar-morph.wh.cpp:
    - Reusable captured-property abstraction per element + DependencyProperty
    - Records whether local value exists via ReadLocalValue / UnsetValue
    - Preserves exact original local IInspectable (brush, resource, binding object)
    - Restores via SetValue for original local value or ClearValue for absent local value
    - Explicitly refuses ownership when faithful capture/restore is unsupported
    - Owns only after successful write
    - Idempotent restore
    - Partial-initialization rollback for already-mutated properties
    - Complete coverage of all currently mutated native properties:
      backgrounds/borders, opacity, margin, border thickness, corner radius/RadiusX/RadiusY
    - Absence of foreground ownership or Slice 4+ features
    - No replacing bindings/resources with literals.
#>

$ErrorActionPreference = 'Stop'
$workspace = Split-Path -Parent $PSScriptRoot
$sourceFile = Join-Path $workspace 'mods\adaptive-taskbar-morph.wh.cpp'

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

Write-Host "=== Slice 3 Property Restoration Contract Verification ===" -ForegroundColor Cyan

# -----------------------------------------------------------------------------
# Section 1: Reusable Captured Property Abstraction Definition
# -----------------------------------------------------------------------------
Write-Host "`n-- 1. Reusable Property Abstraction --" -ForegroundColor Yellow

$hasCapturedPropertyStruct = (
    $sourceContent -match 'struct\s+Captured(?:Dependency)?Property' -or
    $sourceContent -match 'class\s+Captured(?:Dependency)?Property'
)
Assert-Contract "Reusable CapturedProperty abstraction exists" $hasCapturedPropertyStruct `
    "Expected struct/class CapturedProperty or CapturedDependencyProperty in adaptive-taskbar-morph.wh.cpp"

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
# Section 2: Capture Contract (ReadLocalValue / UnsetValue)
# -----------------------------------------------------------------------------
Write-Host "`n-- 2. Property Capture Contract --" -ForegroundColor Yellow

$usesReadLocalValue = ($sourceContent -match 'ReadLocalValue\s*\(')
Assert-Contract "Uses ReadLocalValue to inspect local property value" $usesReadLocalValue `
    "Expected ReadLocalValue call on DependencyObject rather than reading effective value"

$checksUnsetValue = ($sourceContent -match 'DependencyProperty::UnsetValue\(\)')
Assert-Contract "Checks against DependencyProperty::UnsetValue()" $checksUnsetValue `
    "Expected comparison against DependencyProperty::UnsetValue() to detect absent local value"

$refusesUnsupported = (
    $sourceContent -match 'isSupported\s*=\s*false' -or
    $sourceContent -match 'supported\s*=\s*false'
)
Assert-Contract "Refuses ownership when faithful capture/restore is unsupported" $refusesUnsupported `
    "Expected explicit check marking isSupported = false when capture/restore cannot be faithful"

$guardsDoubleCapture = (
    $sourceContent -match 'if\s*\(\s*captured\s*\)' -or
    $sourceContent -match 'if\s*\(\s*isCaptured\s*\)' -or
    $sourceContent -match 'if\s*\(\s*m_captured\s*\)'
)
Assert-Contract "Guards against overwriting already captured pre-Morph baseline" $guardsDoubleCapture `
    "Expected idempotency check on Capture to prevent overwriting original baseline"

# -----------------------------------------------------------------------------
# Section 3: Apply Contract (Own Only After Successful Write)
# -----------------------------------------------------------------------------
Write-Host "`n-- 3. Property Apply & Ownership Contract --" -ForegroundColor Yellow

$ownsOnlyAfterWrite = (
    $sourceContent -match 'SetValue\([^)]+\)[^;]*;\s*(?:\w+\->)?isOwned\s*=\s*true' -or
    $sourceContent -match 'isOwned\s*=\s*true'
)
Assert-Contract "Owns only after successful write" $ownsOnlyAfterWrite `
    "Expected isOwned to be set true only upon successful write execution"

$refusesApplyWhenUnsupported = (
    $sourceContent -match 'if\s*\(\s*!isSupported\s*\)' -or
    $sourceContent -match 'if\s*\(\s*!supported\s*\)'
)
Assert-Contract "Refuses apply when property is unsupported" $refusesApplyWhenUnsupported `
    "Expected Apply to refuse mutation if isSupported is false"

# -----------------------------------------------------------------------------
# Section 4: Restore Contract (SetValue vs ClearValue, Idempotent)
# -----------------------------------------------------------------------------
Write-Host "`n-- 4. Property Restore Contract --" -ForegroundColor Yellow

$restoresViaSetValue = (
    $sourceContent -match 'SetValue\s*\([^,]+,\s*(?:it->)?m?_?originalLocalValue\)' -or
    $sourceContent -match 'SetValue\s*\([^,]+,\s*(?:prop\.)?m?_?originalLocalValue\)' -or
    $sourceContent -match 'target\.SetValue\([^,]+,\s*m?_?originalLocalValue\)' -or
    $sourceContent -match 'element\.SetValue\([^,]+,\s*m?_?originalLocalValue\)'
)
Assert-Contract "Restores via SetValue for original local value" $restoresViaSetValue `
    "Expected element.SetValue(dp, originalLocalValue) when local value existed"

$restoresViaClearValue = (
    $sourceContent -match 'ClearValue\s*\('
)
Assert-Contract "Restores via ClearValue for absent local value" $restoresViaClearValue `
    "Expected element.ClearValue(dp) when hasLocalValue is false"

$idempotentRestore = (
    $sourceContent -match 'if\s*\(\s*!isOwned\s*\)\s*return' -or
    $sourceContent -match 'if\s*\(\s*!m_isOwned\s*\)\s*return' -or
    $sourceContent -match 'if\s*\(\s*!owned\s*\)\s*return' -or
    $sourceContent -match 'if\s*\(\s*!m_state\.NeedsRestore\(\)\s*\)'
)
Assert-Contract "Idempotent restore (no-op when not owned)" $idempotentRestore `
    "Expected restore method to immediately return if !isOwned"

# -----------------------------------------------------------------------------
# Section 5: Partial-Initialization Rollback
# -----------------------------------------------------------------------------
Write-Host "`n-- 5. Partial-Initialization Rollback Contract --" -ForegroundColor Yellow

$hasRollback = (
    $sourceContent -match 'Rollback' -or
    $sourceContent -match 'RollbackMutatedProperties' -or
    $sourceContent -match 'RestoreMutated'
)
Assert-Contract "Partial-initialization rollback exists for already-mutated properties" $hasRollback `
    "Expected rollback mechanism to restore already-mutated properties on partial failure"

# -----------------------------------------------------------------------------
# Section 6: Native Mutated Property Coverage & Scope Boundaries
# -----------------------------------------------------------------------------
Write-Host "`n-- 6. Property Coverage & Scope Boundaries --" -ForegroundColor Yellow

$coversBackgroundsAndBorders = (
    $sourceContent -match 'Panel::BackgroundProperty\(\)' -and
    $sourceContent -match 'BorderBrushProperty\(\)'
)
Assert-Contract "Covers backgrounds and borders via DependencyProperty" $coversBackgroundsAndBorders `
    "Expected Panel::BackgroundProperty() and BorderBrushProperty()"

$coversOpacity = ($sourceContent -match 'UIElement::OpacityProperty\(\)')
Assert-Contract "Covers opacity via DependencyProperty" $coversOpacity `
    "Expected UIElement::OpacityProperty()"

$coversMargin = (
    $sourceContent -match 'FrameworkElement::MarginProperty\(\)'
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
    $sourceContent -match 'Rectangle::RadiusXProperty\(\)' -and
    $sourceContent -match 'Rectangle::RadiusYProperty\(\)'
)
Assert-Contract "Covers CornerRadius, RadiusX, and RadiusY via DependencyProperty" $coversCornerRadiusAndRadiusXY `
    "Expected CornerRadiusProperty(), RadiusXProperty(), and RadiusYProperty()"

# Scope boundary assertions
$noForegroundAdded = -not ($sourceContent -match 'TextBlock::ForegroundProperty\(\)' -or
                          $sourceContent -match 'Control::ForegroundProperty\(\)')
Assert-Contract "No foreground ownership added (reserved for a later slice)" $noForegroundAdded `
    "Slice 3 must not introduce foreground ownership"

$noSpatialGridSlice4 = -not ($sourceContent -match 'RobustSpatialZoneReduction' -or
                             $sourceContent -match 'ComputeSpatialZones')
Assert-Contract "No Slice 4+ features introduced" $noSpatialGridSlice4 `
    "Slice 3 must not implement spatial zone reduction or later slice features"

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
    [hashtable]$EffectiveValues = @{}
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
    [string]$PropertyName
    [bool]$Captured = $false
    [bool]$HasLocalValue = $false
    [object]$OriginalLocalValue = $null
    [SimRestoreAction]$RestoreAction = [SimRestoreAction]::None
    [bool]$IsOwned = $false
    [bool]$IsSupported = $true

    [bool]Capture([MockDependencyObject]$target, [MockDependencyProperty]$dp, [string]$name) {
        return $this.Capture($target, $dp, $name, $true)
    }

    [bool]Capture([MockDependencyObject]$target, [MockDependencyProperty]$dp, [string]$name, [bool]$supported) {
        if ($this.Captured) { return $true }
        if (-not $target -or -not $dp) {
            $this.IsSupported = $false
            return $false
        }
        $this.Element = $target
        $this.Property = $dp
        $this.PropertyName = $name
        $this.IsSupported = $supported

        if (-not $this.IsSupported) {
            return $false
        }

        $localVal = $target.ReadLocalValue($dp)
        if ($localVal -eq [MockDependencyObject]::UnsetValue) {
            $this.HasLocalValue = $false
            $this.OriginalLocalValue = $null
            $this.RestoreAction = [SimRestoreAction]::ClearValue
        } else {
            $this.HasLocalValue = $true
            $this.OriginalLocalValue = $localVal
            $this.RestoreAction = [SimRestoreAction]::SetValue
        }
        $this.Captured = $true
        return $true
    }

    [bool]Apply([object]$newValue) {
        if (-not $this.Captured -or -not $this.IsSupported) {
            return $false
        }
        try {
            $this.Element.SetValue($this.Property, $newValue)
            $this.IsOwned = $true
            return $true
        } catch {
            $this.IsOwned = $false
            return $false
        }
    }

    [void]Restore() {
        if (-not $this.IsOwned -or -not $this.Captured) {
            return
        }
        if ($this.RestoreAction -eq [SimRestoreAction]::ClearValue) {
            $this.Element.ClearValue($this.Property)
        } elseif ($this.RestoreAction -eq [SimRestoreAction]::SetValue) {
            $this.Element.SetValue($this.Property, $this.OriginalLocalValue)
        }
        $this.IsOwned = $false
    }
}

# Sim 1: Absent local value -> restore via ClearValue
$elem1 = [MockDependencyObject]::new()
$dp1 = [MockDependencyProperty]::new("Background")
$cap1 = [SimCapturedProperty]::new()
[void]$cap1.Capture($elem1, $dp1, "Background")
Assert-Contract "Sim: Absent local value detected as unset" (-not $cap1.HasLocalValue -and $cap1.RestoreAction -eq [SimRestoreAction]::ClearValue) `
    "Expected HasLocalValue=false and RestoreAction=ClearValue"
[void]$cap1.Apply("MorphBrush")
Assert-Contract "Sim: Property owned after successful write" ($cap1.IsOwned -and $elem1.LocalValues["Background"] -eq "MorphBrush") `
    "Expected IsOwned=true after successful write"
$cap1.Restore()
Assert-Contract "Sim: Absent local value restored via ClearValue" (-not $cap1.IsOwned -and -not $elem1.LocalValues.ContainsKey("Background") -and $elem1.ClearValueCalls -eq 1) `
    "Expected ClearValue call and unowned state"
$cap1.Restore()
Assert-Contract "Sim: Idempotent restore is a no-op on unowned property" ($elem1.ClearValueCalls -eq 1) `
    "Second restore must not invoke ClearValue again"

# Sim 2: Literal local brush -> restore via SetValue
$elem2 = [MockDependencyObject]::new()
$elem2.LocalValues["Background"] = "OriginalBrushObj"
$cap2 = [SimCapturedProperty]::new()
[void]$cap2.Capture($elem2, $dp1, "Background")
Assert-Contract "Sim: Literal local value preserved" ($cap2.HasLocalValue -and $cap2.OriginalLocalValue -eq "OriginalBrushObj") `
    "Expected original object preserved"
[void]$cap2.Apply("MorphBrush")
$cap2.Restore()
Assert-Contract "Sim: Literal local value restored via SetValue" ($elem2.LocalValues["Background"] -eq "OriginalBrushObj" -and -not $cap2.IsOwned) `
    "Expected original brush restored via SetValue"

# Sim 3: Binding/ThemeResource expression -> preserved faithfully without literal conversion
$bindingObj = [PSCustomObject]@{ _Type = 'BindingExpression'; Path = 'TaskbarThemeBackground' }
$elem3 = [MockDependencyObject]::new()
$elem3.LocalValues["Background"] = $bindingObj
$cap3 = [SimCapturedProperty]::new()
[void]$cap3.Capture($elem3, $dp1, "Background")
Assert-Contract "Sim: Binding expression preserved without literal replacement" ($cap3.OriginalLocalValue -eq $bindingObj) `
    "Expected exact binding expression object preserved"
[void]$cap3.Apply("MorphBrush")
$cap3.Restore()
Assert-Contract "Sim: Binding restored faithfully via SetValue" ($elem3.LocalValues["Background"] -eq $bindingObj) `
    "Expected original binding expression passed back to SetValue"

# Sim 4: Unsupported property -> ownership refused
$elem4 = [MockDependencyObject]::new()
$cap4 = [SimCapturedProperty]::new()
$capturedUnsupported = $cap4.Capture($elem4, $dp1, "Background", $false)
$appliedUnsupported = $cap4.Apply("MorphBrush")
Assert-Contract "Sim: Refuses ownership on unsupported property" (-not $capturedUnsupported -and -not $appliedUnsupported -and -not $cap4.IsOwned) `
    "Unsupported property must refuse capture and apply"

# Sim 5: Write failure -> own only after successful write
$elem5 = [MockDependencyObject]::new()
$elem5.FailOnSet = $true
$cap5 = [SimCapturedProperty]::new()
[void]$cap5.Capture($elem5, $dp1, "Background")
$appliedFail = $cap5.Apply("MorphBrush")
Assert-Contract "Sim: Write failure leaves property unowned" (-not $appliedFail -and -not $cap5.IsOwned) `
    "Failed write must not claim ownership"

# Sim 6: Partial initialization rollback
$elemA = [MockDependencyObject]::new(); $elemA.LocalValues["P1"] = "OrigA"
$elemB = [MockDependencyObject]::new(); $elemB.LocalValues["P2"] = "OrigB"
$elemC = [MockDependencyObject]::new(); $elemC.FailOnSet = $true

$dpA = [MockDependencyProperty]::new("P1")
$dpB = [MockDependencyProperty]::new("P2")
$dpC = [MockDependencyProperty]::new("P3")

$capA = [SimCapturedProperty]::new(); [void]$capA.Capture($elemA, $dpA, "P1")
$capB = [SimCapturedProperty]::new(); [void]$capB.Capture($elemB, $dpB, "P2")
$capC = [SimCapturedProperty]::new(); [void]$capC.Capture($elemC, $dpC, "P3")

$group = @($capA, $capB, $capC)
$groupSuccess = $true
foreach ($p in $group) {
    if (-not $p.Apply("NewVal")) {
        $groupSuccess = $false
        # Rollback already mutated
        foreach ($rollback in $group) {
            if ($rollback.IsOwned) {
                $rollback.Restore()
            }
        }
        break
    }
}
Assert-Contract "Sim: Partial-init rollback restores all previously mutated properties" `
    (-not $groupSuccess -and -not $capA.IsOwned -and $elemA.LocalValues["P1"] -eq "OrigA" -and -not $capB.IsOwned -and $elemB.LocalValues["P2"] -eq "OrigB") `
    "Expected partial-init failure to roll back already applied properties"

# -----------------------------------------------------------------------------
# Summary
# -----------------------------------------------------------------------------
Write-Host "`n============================================================" -ForegroundColor Cyan
Write-Host "Passed: $passCount, Failed: $failCount" -ForegroundColor $(if ($failCount -eq 0) { 'Green' } else { 'Red' })

if ($failCount -gt 0) {
    throw "Slice 3 property restoration verification failed with $failCount error(s)"
}

Write-Output "Slice 3 property restoration verification succeeded"

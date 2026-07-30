$ErrorActionPreference = 'Stop'

function Get-AlwaysPresetCaptureMatrix {
    param(
        [Parameter(Mandatory)]
        [string]$Workspace
    )

    $root = Join-Path $Workspace '.local\captures\presets'
    return @(
        [pscustomobject]@{
            Name = 'Always Capsules'
            Slug = 'always-capsules'
            Mode = 'capsules'
            ModeId = 0
            Scenes = @(
                [pscustomobject]@{
                    Name = 'desktop'
                    SceneId = 0
                    Path = Join-Path $root `
                        'always-capsules\desktop.png'
                }
                [pscustomobject]@{
                    Name = 'windowed'
                    SceneId = 1
                    Path = Join-Path $root `
                        'always-capsules\windowed.png'
                }
                [pscustomobject]@{
                    Name = 'maximized'
                    SceneId = 2
                    Path = Join-Path $root `
                        'always-capsules\maximized.png'
                }
            )
        }
        [pscustomobject]@{
            Name = 'Always Full bar'
            Slug = 'always-full-bar'
            Mode = 'fullBar'
            ModeId = 1
            Scenes = @(
                [pscustomobject]@{
                    Name = 'desktop'
                    SceneId = 0
                    Path = Join-Path $root `
                        'always-full-bar\desktop.png'
                }
                [pscustomobject]@{
                    Name = 'windowed'
                    SceneId = 1
                    Path = Join-Path $root `
                        'always-full-bar\windowed.png'
                }
                [pscustomobject]@{
                    Name = 'maximized'
                    SceneId = 2
                    Path = Join-Path $root `
                        'always-full-bar\maximized.png'
                }
            )
        }
    )
}

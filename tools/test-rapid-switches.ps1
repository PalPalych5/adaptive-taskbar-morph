$ErrorActionPreference = 'Stop'
Add-Type -AssemblyName PresentationFramework

$first = [Windows.Window]::new()
$first.Title = 'Morph rapid switch A'
$first.WindowState = [Windows.WindowState]::Maximized
$first.Background =
    [Windows.Media.BrushConverter]::new().ConvertFromString('#000000')

$second = [Windows.Window]::new()
$second.Title = 'Morph rapid switch B'
$second.WindowState = [Windows.WindowState]::Maximized
$second.Background =
    [Windows.Media.BrushConverter]::new().ConvertFromString('#204080')

$switches = 0
$switchTimer = [Windows.Threading.DispatcherTimer]::new()
$switchTimer.Interval = [TimeSpan]::FromMilliseconds(120)
$closeTimer = [Windows.Threading.DispatcherTimer]::new()
$closeTimer.Interval = [TimeSpan]::FromSeconds(5)
$closeTimer.Add_Tick({
    $script:closeTimer.Stop()
    $script:first.Close()
    $script:second.Close()
    [Windows.Threading.Dispatcher]::CurrentDispatcher.BeginInvokeShutdown(
        [Windows.Threading.DispatcherPriority]::Background)
})
$switchTimer.Add_Tick({
    if (($script:switches % 2) -eq 0) {
        $script:first.Activate() | Out-Null
    } else {
        $script:second.Activate() | Out-Null
    }
    $script:switches++
    if ($script:switches -ge 30) {
        $script:switchTimer.Stop()
        $script:closeTimer.Start()
    }
})

$first.Show()
$second.Show()
$second.Topmost = $true
$second.Activate() | Out-Null
$second.Topmost = $false
$switchTimer.Start()
$first.Dispatcher.InvokeAsync({}) | Out-Null
[Windows.Threading.Dispatcher]::Run()

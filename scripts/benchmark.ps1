param([ValidateSet('active', 'idle')][string]$Mode = 'active')
$ErrorActionPreference = 'Stop'
$root = Split-Path $PSScriptRoot
$env:Path = "C:\msys64\ucrt64\bin;$env:Path"
$env:QT_FORCE_STDERR_LOGGING = '1'
$env:QSG_INFO = '1'
$arguments = @('--benchmark', '--size', '1280x800', '--condition', 'Clouds')
if ($Mode -eq 'idle') { $arguments += '--reduced-motion' }
# The visible foreground window is the measured workload.
$process = Start-Process (Join-Path $root 'build/release/atmos.exe') -ArgumentList $arguments -PassThru -NoNewWindow
try {
    Start-Sleep -Seconds 2
    $process.Refresh()
    $initialCpu = $process.TotalProcessorTime.TotalSeconds
    $elapsed = [Diagnostics.Stopwatch]::StartNew()
    $workingSets = for ($i = 0; $i -lt 9; $i++) {
        Start-Sleep -Seconds 1
        $process.Refresh()
        if ($process.HasExited) { throw "Atmos exited early ($($process.ExitCode))" }
        $process.WorkingSet64
    }
    $cpu = 100 * ($process.TotalProcessorTime.TotalSeconds - $initialCpu) / $elapsed.Elapsed.TotalSeconds
    $peak = ($workingSets | Measure-Object -Maximum).Maximum
    'CPU (one logical core = 100%) {0:F2}% | max sampled working set {1:F1} MB' -f $cpu, ($peak / 1e6)
    if (!$process.WaitForExit(10000)) { throw 'Benchmark timed out' }
    exit $process.ExitCode
} finally {
    if (!$process.HasExited) { $process.Kill() }
    $process.Dispose()
}

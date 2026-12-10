param([Parameter(Mandatory)][string]$Viewer)

$ErrorActionPreference = 'Stop'
$viewerPath = (Resolve-Path -LiteralPath $Viewer).Path
$project = Split-Path $PSScriptRoot -Parent

Add-Type -TypeDefinition @'
using System;
using System.Runtime.InteropServices;

public static class ViewerWindowMessages
{
    [DllImport("user32.dll", EntryPoint = "PostMessageW", ExactSpelling = true, SetLastError = true)]
    [return: MarshalAs(UnmanagedType.Bool)]
    public static extern bool PostMessage(IntPtr handle, uint message, UIntPtr key, IntPtr details);
}
'@

function Test-ViewerClose {
    param([string]$Control)

    $process = Start-Process -FilePath $viewerPath -WorkingDirectory $project -PassThru
    try {
        $deadline = [Diagnostics.Stopwatch]::StartNew()
        do {
            $process.Refresh()
            if ($process.HasExited) {
                throw "Viewer exited before showing its window (exit $($process.ExitCode))."
            }
            $handle = $process.MainWindowHandle
            if ($handle -ne [IntPtr]::Zero -and $process.MainWindowTitle -eq 'Mandelbrot') {
                break
            }
            Start-Sleep -Milliseconds 100
        } while ($deadline.ElapsedMilliseconds -lt 15000)
        if ($handle -eq [IntPtr]::Zero -or $process.MainWindowTitle -ne 'Mandelbrot') {
            throw "Viewer window did not appear before testing $Control."
        }

        if ($Control -eq 'Escape') {
            # WM_KEYDOWN, VK_ESCAPE, repeat count 1 and the Escape scan code.
            if (-not [ViewerWindowMessages]::PostMessage($handle, 0x0100, [UIntPtr]::new([uint32]0x1B), [IntPtr]::new(0x00010001))) {
                throw 'Could not post Escape to the test viewer.'
            }
        } elseif (-not $process.CloseMainWindow()) {
            throw 'Could not send the standard window close message.'
        }

        if (-not $process.WaitForExit(15000)) {
            throw "Viewer did not exit after $Control."
        }
        if ($process.ExitCode -ne 0) {
            throw "Viewer exited with code $($process.ExitCode) after $Control."
        }
        Write-Output "Viewer exited normally after $Control."
    }
    finally {
        if (-not $process.HasExited) {
            $process.Kill()
            $process.WaitForExit()
        }
        $process.Dispose()
    }
}
Test-ViewerClose -Control 'Escape'
Test-ViewerClose -Control 'window close'

param(
    [Parameter(Mandatory)][string]$SfmlRoot,
    [string]$BuildDir
)
$ErrorActionPreference = 'Stop'
$project = Split-Path $PSScriptRoot -Parent
if (-not $BuildDir) { $BuildDir = Join-Path $project 'build-windows' }
if (-not (Get-Command cl.exe -ErrorAction SilentlyContinue)) {
    throw 'Run this script in an x64 Visual Studio Developer PowerShell.'
}
$sfml = (Resolve-Path -LiteralPath $SfmlRoot).Path
$include = Join-Path $sfml 'include'
$lib = Join-Path $sfml 'lib'
$bin = Join-Path $sfml 'bin'
foreach ($module in 'graphics', 'window', 'system') {
    if (-not (Test-Path -LiteralPath (Join-Path $lib "sfml-$module.lib"))) {
        throw "Missing SFML import library: sfml-$module.lib"
    }
    if (-not (Test-Path -LiteralPath (Join-Path $bin "sfml-$module-2.dll"))) {
        throw "Missing SFML 2 runtime: sfml-$module-2.dll"
    }
}
$null = New-Item -ItemType Directory -Force -Path $BuildDir
$build = (Resolve-Path -LiteralPath $BuildDir).Path
Push-Location $build
try {
    $compiler = @('/nologo', '/std:c++17', '/EHsc', '/W4', '/MD')
    $viewer = @(
        "/I$include"
        (Join-Path $project 'main.cpp')
        (Join-Path $project 'ComplexPlane.cpp')
        '/Fe:mandelbrot.exe'
        '/link'
        "/LIBPATH:$lib"
        'sfml-graphics.lib'
        'sfml-window.lib'
        'sfml-system.lib'
    )
    & cl.exe @compiler @viewer
    if ($LASTEXITCODE -ne 0) { throw 'Viewer build failed.' }

    & cl.exe @compiler (Join-Path $project 'tests/fractal_math.cpp') /Fe:fractal-math-test.exe
    if ($LASTEXITCODE -ne 0) { throw 'Math test build failed.' }

    foreach ($module in 'graphics', 'window', 'system') {
        Copy-Item -LiteralPath (Join-Path $bin "sfml-$module-2.dll") -Destination $build
    }
}
finally {
    Pop-Location
}

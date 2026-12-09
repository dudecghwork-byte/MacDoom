# Usage (from this folder, in PowerShell, after running emsdk_env.ps1):
#   .\build.ps1 -Src C:\Users\dudec\doomgeneric\doomgeneric -Wad C:\path\to\DOOM.WAD
param(
  [Parameter(Mandatory=$true)][string]$Src,
  [Parameter(Mandatory=$true)][string]$Wad
)
$ErrorActionPreference = "Stop"
$here = $PSScriptRoot
if (-not (Test-Path $Src)) { throw "doomgeneric source folder not found: $Src" }
if (-not (Test-Path $Wad)) { throw "WAD not found: $Wad" }

# Make sure the WAD sits in this folder as DOOM.WAD so it can be bundled with a simple path
$target = Join-Path $here "DOOM.WAD"
if ((Resolve-Path $Wad).Path -ne $target) { Copy-Item $Wad $target -Force }

$exclude = 'doomgeneric_(xlib|sdl|win|linuxvt|soso|sosox|allegro|emscripten)\.c|i_sdl(sound|music)\.c|i_allegro|mus2mid\.c'
$files = Get-ChildItem "$Src\*.c" | Where-Object { $_.Name -notmatch $exclude } | ForEach-Object { $_.FullName }

Push-Location $here
try {
  emcc -O2 "-I$Src" @files "$here\doomgeneric_wasm.c" `
    -DNORMALUNIX -DLINUX -D_DEFAULT_SOURCE `
    -s ALLOW_MEMORY_GROWTH=1 -s INITIAL_MEMORY=64MB -s ENVIRONMENT=web `
    --preload-file "DOOM.WAD@/DOOM.WAD" `
    -o doom.js
  if ($LASTEXITCODE -ne 0) { throw "emcc failed" }
  Write-Host "Built doom.js / doom.wasm / doom.data in $here"
} finally { Pop-Location }

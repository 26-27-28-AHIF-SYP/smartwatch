# scripts/bootstrap.ps1 - fetch pinned LVGL so the simulator builds from a clean clone.
# Run once after cloning:  powershell -ExecutionPolicy Bypass -File .\scripts\bootstrap.ps1
$ErrorActionPreference = "Stop"
git config --global core.longpaths true   # Windows path-limit safety (see SIMULATOR_SETUP.md)

$ROOT     = Split-Path -Parent $PSScriptRoot          # -> ...\smartwatch
$LVGL_DIR = Join-Path $ROOT "simulator\lvgl"
$LVGL_SHA = "9b8b8f8c98701214651a4648b441f5ed8c79611a"

if (-not (Test-Path (Join-Path $LVGL_DIR ".git"))) {
    git clone https://github.com/lvgl/lvgl.git $LVGL_DIR
}
git -C $LVGL_DIR fetch --all
if ($LVGL_SHA -ne "") {
    git -C $LVGL_DIR checkout $LVGL_SHA
    if ($LASTEXITCODE -ne 0) {
        throw "Pin '$LVGL_SHA' is not fetchable from a clean clone (unreachable commit or typo). Re-pin to a reachable SHA or a release tag."
    }
}
$detected = (git -C $LVGL_DIR rev-parse HEAD).Trim()
if ($LVGL_SHA -eq "") {
    Write-Host "No pin set -> default branch at $detected. Paste $detected into `$LVGL_SHA to lock it." -ForegroundColor Yellow
} else {
    Write-Host "LVGL pinned to $detected" -ForegroundColor Green
}
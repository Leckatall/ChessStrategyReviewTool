<#
.SYNOPSIS
Serves the documentation site with live reload.

.DESCRIPTION
Runs sphinx-autobuild from the repo's .venv. It serves the site at http://127.0.0.1:8000, opens the
browser, and rebuilds and reloads the page when a file in docs/, src/ or tests/ changes (src/ and
tests/ for the code inside [docs: ...] snippet regions). It runs until stopped with Ctrl+C.

A preview, not a check: warnings are shown but do not stop it. Check the docs with
`cmake --build --preset debug --target docs`.

The build output goes to build/docs-live/. Any further arguments are passed on to sphinx-autobuild.

.PARAMETER Port
The port to serve on. Default 8000.

.PARAMETER NoBrowser
Don't open the browser.

.EXAMPLE
./scripts/docs-live.ps1

.EXAMPLE
./scripts/docs-live.ps1 -Port 8001 -NoBrowser
#>
param(
    [int] $Port = 8000,
    [switch] $NoBrowser,
    [Parameter(ValueFromRemainingArguments)] [string[]] $ExtraArgs
)

$ErrorActionPreference = 'Stop'
$root = Split-Path -Parent $PSScriptRoot

$autobuild = @(
    (Join-Path $root '.venv/Scripts/sphinx-autobuild.exe'),
    (Join-Path $root '.venv/bin/sphinx-autobuild')
) | Where-Object { Test-Path $_ } | Select-Object -First 1

if (-not $autobuild) {
    Write-Error ("sphinx-autobuild not found in $root/.venv. Create it with:`n" +
        "  uv venv .venv`n  uv pip install --python .venv -r docs/requirements.txt")
}

$autobuildArgs = @(
    (Join-Path $root 'docs'),
    (Join-Path $root 'build/docs-live'),
    '--watch', (Join-Path $root 'src'),
    '--watch', (Join-Path $root 'tests'),
    '--port', $Port
)
if (-not $NoBrowser) { $autobuildArgs += '--open-browser' }
if ($ExtraArgs) { $autobuildArgs += $ExtraArgs }

& $autobuild @autobuildArgs
exit $LASTEXITCODE

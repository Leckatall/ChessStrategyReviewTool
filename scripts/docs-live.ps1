<#
.SYNOPSIS
Serves the documentation site with live reload.

.DESCRIPTION
Runs sphinx-autobuild through uv, from the repo's uv project (pyproject.toml, uv.lock). It serves the site at http://127.0.0.1:8000, opens the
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

if (-not (Get-Command uv -ErrorAction SilentlyContinue)) {
    Write-Error 'uv is not on PATH. Install it: https://docs.astral.sh/uv/'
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

& uv run --project $root --locked sphinx-autobuild @autobuildArgs
exit $LASTEXITCODE

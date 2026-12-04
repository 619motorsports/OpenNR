$ErrorActionPreference = 'Stop'
$root = Split-Path $PSScriptRoot -Parent
$project = Join-Path $root 'analysis-local\main'
$output = Join-Path $root '.local\main\exports'
$binary = Join-Path $root 'NR_stock\Papyrus\NASCAR Racing 2003 Season\NR2003.exe'
$headless = 'H:\ghidra_12.1.4_PUBLIC\support\analyzeHeadless.bat'
if (!(Test-Path -LiteralPath $binary -PathType Leaf)) { throw 'The game executable is missing.' }
if (!(Test-Path -LiteralPath $headless -PathType Leaf)) { throw 'Ghidra is missing.' }
New-Item -ItemType Directory -Force $project, $output | Out-Null
$mode = @('-import', $binary)
if (Test-Path -LiteralPath (Join-Path $project 'NR2003.gpr')) {
    $mode = @('-process', 'NR2003.exe', '-noanalysis')
}
& $headless $project NR2003 @mode -scriptPath (Join-Path $PSScriptRoot 'ghidra') -postScript ExportRecovery.java $output -max-cpu 4 -log (Join-Path $root '.local\main\analysis.log')
if ($LASTEXITCODE -ne 0) { throw "Ghidra failed with exit code $LASTEXITCODE." }

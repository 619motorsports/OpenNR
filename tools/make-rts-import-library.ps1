$ErrorActionPreference = 'Stop'
$root = Split-Path $PSScriptRoot -Parent
$binary = Join-Path $root 'NR_stock\Papyrus\NASCAR Racing 2003 Season\rts.dll'
$output = Join-Path $root '.local\runtime'
if (!(Test-Path -LiteralPath $binary -PathType Leaf)) { throw 'The runtime library is missing.' }
New-Item -ItemType Directory -Force $output | Out-Null
$listing = & llvm-readobj --coff-exports $binary
if ($LASTEXITCODE -ne 0) { throw 'Runtime export inspection failed.' }
$exports = @($listing | ForEach-Object {
    if ($_ -match '^\s*Name: (.+)$') { '  "' + $Matches[1] + '"' }
})
if ($exports.Count -eq 0) { throw 'The runtime has no named exports.' }
$definition = Join-Path $output 'rts.def'
[IO.File]::WriteAllLines($definition, @('LIBRARY rts.dll', 'EXPORTS') + $exports)
& llvm-dlltool -m i386 -d $definition -l (Join-Path $output 'rts.lib')
if ($LASTEXITCODE -ne 0) { throw 'Import library generation failed.' }

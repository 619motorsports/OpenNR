param(
    [string]$Original = (Join-Path $PSScriptRoot '../../NR_stock/Papyrus/NASCAR Racing 2003 Season/NR2003.exe'),
    [string]$Object = (Join-Path $PSScriptRoot '../../build/nr2003_recovered.dir/Debug/bff_draw.obj')
)
$ErrorActionPreference = 'Stop'
$originalBytes = [IO.File]::ReadAllBytes((Resolve-Path -LiteralPath $Original))
$disassembly = & llvm-objdump -d --x86-asm-syntax=intel $Object
if ($LASTEXITCODE -ne 0) { throw 'Object disassembly failed.' }
$objectBytes = @{}
$starts = @{}
foreach ($line in $disassembly) {
    if ($line -match '^([0-9a-f]+) <\?(draw_bff_\w+)_([0-9a-f]{8})@') {
        $starts[[Convert]::ToUInt32($Matches[3], 16)] = [Convert]::ToUInt32($Matches[1], 16)
    }
    if ($line -match '^\s*([0-9a-f]+):\s+((?:[0-9a-f]{2} )+)') {
        $address = [Convert]::ToUInt32($Matches[1], 16)
        foreach ($hex in $Matches[2].Trim().Split(' ')) {
            $objectBytes[$address] = [Convert]::ToByte($hex, 16)
            $address++
        }
    }
}
$relocations = & llvm-readobj --relocations $Object
if ($LASTEXITCODE -ne 0) { throw 'Object relocation read failed.' }
$calls = @{}
$inCode = $false
foreach ($line in $relocations) {
    if ($line -match '^  Section ') { $inCode = $line.Contains('.text$mn') }
    if ($inCode -and $line -match '^\s+0x([0-9A-F]+) IMAGE_REL_I386_REL32 .*_([0-9a-f]{8})@') {
        $calls[[Convert]::ToUInt32($Matches[1], 16)] = [Convert]::ToUInt32($Matches[2], 16)
    }
}
$functions = @(@{ Address = [uint32]0x5FA2B0; Length = 136; Calls = 4 },
               @{ Address = [uint32]0x5FA340; Length = 307; Calls = 6 })
foreach ($function in $functions) {
    $base = $starts[$function.Address]
    if ($null -eq $base) { throw 'Recovered function symbol missing.' }
    $fileOffset = $function.Address - 0x400000
    $masked = @{}
    $callCount = 0
    foreach ($offset in $calls.Keys) {
        if ($offset -ge $base -and $offset -lt $base + $function.Length) {
            $relative = $offset - $base
            if ($originalBytes[$fileOffset + $relative - 1] -ne 0xE8) { throw 'Original call opcode mismatch.' }
            $target = $function.Address + $relative + 4 + [BitConverter]::ToInt32($originalBytes, $fileOffset + $relative)
            if ($target -ne $calls[$offset]) { throw 'Recovered call target mismatch.' }
            for ($i = 0; $i -lt 4; $i++) { $masked[[int]($relative + $i)] = $true }
            $callCount++
        }
    }
    if ($callCount -ne $function.Calls) { throw 'Recovered call count mismatch.' }
    for ($i = 0; $i -lt $function.Length; $i++) {
        if (-not $masked.ContainsKey($i)) {
            $actual = $objectBytes[[uint32]($base + $i)]
            if ($null -eq $actual -or $actual -ne $originalBytes[$fileOffset + $i]) {
                throw ('Instruction byte mismatch at 0x{0:X8}.' -f ($function.Address + $i))
            }
        }
    }
    '0x{0:X8}: {1} bytes match, with {2} checked call relocations.' -f $function.Address, $function.Length, $callCount
}

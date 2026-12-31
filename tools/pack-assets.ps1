$ErrorActionPreference = 'Stop'
Add-Type -AssemblyName System.Drawing
$root = Split-Path $PSScriptRoot -Parent
$out = Join-Path $root 'build\tiles.bin'
$stream = [IO.File]::Create($out)
$writer = New-Object IO.BinaryWriter($stream)
function Write-Tile($bmp, [int]$ox, [int]$oy) {
    for ($y=0;$y -lt 16;$y++) {
        for ($x=0;$x -lt 16;$x++) {
            $writer.Write([int]$bmp.GetPixel(($ox+$x),($oy+$y)).ToArgb())
        }
    }
}
try {
    $atlas = New-Object Drawing.Bitmap((Join-Path $root 'assets\original\tiny-dungeon\tilesheet.png'))
    try {
        if ($atlas.Width -ne 192 -or $atlas.Height -ne 176) { throw 'Unexpected atlas dimensions' }
        for ($i=0;$i -lt 132;$i++) { Write-Tile $atlas (($i % 12)*16) ([int][Math]::Floor($i/12)*16) }
    } finally { $atlas.Dispose() }
    for ($i=0;$i -lt 132;$i++) {
        $p = Join-Path $root ('assets\original\tiny-farm\tile_{0:D4}.png' -f $i)
        if (Test-Path $p) {
            $bmp = New-Object Drawing.Bitmap($p)
            try { Write-Tile $bmp 0 0 } finally { $bmp.Dispose() }
        } else { $writer.Write([byte[]]::new(1024)) }
    }
    # Full ground tile from the original farm terrain palette (tile 24, centre pixel).
    $source = New-Object Drawing.Bitmap((Join-Path $root 'assets\original\tiny-farm\tile_0024.png'))
    try {
        $ground = $source.GetPixel(8,8).ToArgb()
        for ($i=0;$i -lt 256;$i++) { $writer.Write([int]$ground) }
    } finally { $source.Dispose() }
} finally { $writer.Dispose() }
if ((Get-Item $out).Length -ne 271360) { throw 'Invalid tile pack size' }

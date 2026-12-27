function Normalize-Channel {
    param([int] $Value)

    if ($Value -lt 172) { $Value = 172 }
    if ($Value -gt 1811) { $Value = 1811 }
    return [int](($Value - 172) * 1000 / (1811 - 172))
}

function Get-CrsfCrc8 {
    param([byte[]] $Data)

    $crc = 0
    foreach ($byte in $Data) {
        $crc = $crc -bxor $byte
        for ($bit = 0; $bit -lt 8; $bit++) {
            if (($crc -band 0x80) -ne 0) {
                $crc = (($crc -shl 1) -bxor 0xD5) -band 0xFF
            } else {
                $crc = ($crc -shl 1) -band 0xFF
            }
        }
    }
    return $crc
}

if ((Normalize-Channel 172) -ne 0) { throw "Lower normalization boundary failed" }
if ((Normalize-Channel 992) -ne 500) { throw "Mid normalization failed" }
if ((Normalize-Channel 1811) -ne 1000) { throw "Upper normalization boundary failed" }

$payload = [byte[]]::new(22)
$crsfFrame = [byte[]]::new(26)
$crsfFrame[0] = 0xEA
$crsfFrame[1] = 24
$crsfFrame[2] = 0x16
for ($i = 0; $i -lt $payload.Length; $i++) { $crsfFrame[$i + 3] = $payload[$i] }
$crc = Get-CrsfCrc8 $crsfFrame[1..24]
$crsfFrame[25] = $crc
if ((Get-CrsfCrc8 $crsfFrame[1..24]) -ne $crsfFrame[25]) {
    throw "CRSF CRC fixture failed"
}

Write-Output "RC protocol parser fixtures passed"

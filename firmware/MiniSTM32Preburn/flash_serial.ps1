$ErrorActionPreference = "Stop"

$Port = if ($args.Count -ge 1) { $args[0] } else { "COM3" }
$Firmware = Join-Path $PSScriptRoot "build\MiniSTM32Preburn.bin"

if (!(Test-Path $Firmware)) {
    throw "Firmware not found: $Firmware. Run .\build.ps1 first."
}

stm32loader -p $Port -b 115200 -R -B -e -w -v -g 0x08000000 $Firmware

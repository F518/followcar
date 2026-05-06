$ErrorActionPreference = "Stop"

$Project = "MiniSTM32Preburn"
$BuildDir = Join-Path $PSScriptRoot "build"
$ToolchainBin = "C:\Program Files (x86)\Arm GNU Toolchain arm-none-eabi\12.2 mpacbti-rel1\bin"
$Cc = Join-Path $ToolchainBin "arm-none-eabi-gcc.exe"
$Objcopy = Join-Path $ToolchainBin "arm-none-eabi-objcopy.exe"
$Size = Join-Path $ToolchainBin "arm-none-eabi-size.exe"

if (!(Test-Path $Cc)) {
    throw "arm-none-eabi-gcc.exe not found at $Cc"
}

New-Item -ItemType Directory -Force -Path $BuildDir | Out-Null

$CpuFlags = @("-mcpu=cortex-m3", "-mthumb")
$CommonCFlags = @(
    "-std=c11",
    "-Wall",
    "-Wextra",
    "-Werror",
    "-Os",
    "-ffunction-sections",
    "-fdata-sections",
    "-Isrc",
    "-DSTM32F103RCT6"
)

$Sources = @(
    "src/startup_stm32f103rctx.s",
    "src/main.c",
    "src/board.c",
    "src/protocol.c",
    "src/actuator.c",
    "src/rc_input.c",
    "src/driver_control.c",
    "src/throttle_adc.c"
)

$Objects = @()
foreach ($Source in $Sources) {
    $ObjName = [IO.Path]::GetFileNameWithoutExtension($Source) + ".o"
    $Object = Join-Path $BuildDir $ObjName
    $Objects += $Object
    if ($Source.EndsWith(".s")) {
        & $Cc @CpuFlags "-x" "assembler-with-cpp" "-c" $Source "-o" $Object
    } else {
        & $Cc @CpuFlags @CommonCFlags "-c" $Source "-o" $Object
    }
}

$Elf = Join-Path $BuildDir "$Project.elf"
$Bin = Join-Path $BuildDir "$Project.bin"
$Hex = Join-Path $BuildDir "$Project.hex"
$Map = Join-Path $BuildDir "$Project.map"

$LdFlags = @(
    "-TSTM32F103RCT6_FLASH.ld",
    "-Wl,--gc-sections",
    "-Wl,-Map=$Map",
    "-nostartfiles",
    "-specs=nano.specs",
    "-specs=nosys.specs"
)

& $Cc @CpuFlags @Objects @LdFlags "-o" $Elf
& $Objcopy "-O" "binary" $Elf $Bin
& $Objcopy "-O" "ihex" $Elf $Hex
& $Size $Elf

Write-Host "Built:"
Write-Host "  $Elf"
Write-Host "  $Bin"
Write-Host "  $Hex"

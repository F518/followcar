# followcar

MiniSTM32 V4 firmware workspace for reproducing the DaliangAuto vision-follow-car control path.

## Current Version

- Version: `drive-rc-v0.2.0`
- Target board: ALIENTEK / OpenEDV MiniSTM32 V4
- Driver board observed: `QC-PHC01-A-V12.2` balance-car controller
- Scope: low-speed bench-safe RC/UART drive output; steering is not enabled yet.

## Repository Layout

- `firmware/MiniSTM32Preburn/`: STM32F103RCT6 bare-metal firmware, build scripts, serial flash script, and PC test tools.
- `docs/ROLLBACK.md`: how to roll the repository back to a known version.
- `VERSION.md`: version history and rollback branch names.

## Quick Start

```powershell
cd firmware/MiniSTM32Preburn
.\build.ps1
.\flash_serial.ps1 COM3
python .\tools\protocol_test.py --port COM3
```

## Safety Note

This version can output low-voltage driver-control PWM and stop/reverse lines. Keep wheels off the ground for first tests, confirm the balance-car-driver control connector before wiring, and do not connect STM32 pins to battery, motor phase, or other high-power terminals.

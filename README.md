# followcar

MiniSTM32 V4 firmware workspace for reproducing the DaliangAuto vision-follow-car control path.

## Current Version

- Version: `throttle-monitor-v0.3.0`
- Target board: ALIENTEK / OpenEDV MiniSTM32 V4
- Driver board observed: `QC-PHC01-A-V12.2` balance-car controller
- Scope: passive throttle-pedal monitoring only; STM32 does not control the driver yet.

## Repository Layout

- `firmware/MiniSTM32Preburn/`: STM32F103RCT6 bare-metal firmware, build scripts, serial flash script, and PC test tools.
- `docs/ROLLBACK.md`: how to roll the repository back to a known version.
- `VERSION.md`: version history and rollback branch names.

## Quick Start

```powershell
cd firmware/MiniSTM32Preburn
.\build.ps1
.\flash_serial.ps1 COM3
python .\tools\throttle_monitor.py --port COM3
```

## Safety Note

This version only reads the real pedal signal on PA1 and prints it over USART1. It does not output throttle, PWM, stop, reverse, brake, CAN, or motor-control signals. Keep wheels off the ground while adding STM32 wiring, and connect only driver GND plus the pedal signal through a 4.7k/10k resistor.

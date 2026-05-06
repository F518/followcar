# followcar

MiniSTM32 V4 safety preburn firmware for reproducing the vision-follow-car UART control protocol.

## Current Version

- Version: `preburn-v0.1.0`
- Target board: ALIENTEK / OpenEDV MiniSTM32 V4
- MCU: STM32F103RCT6
- Scope: safe UART protocol validation only; no motor, brake, relay, CAN, or vehicle actuator output is enabled.

## Repository Layout

- `firmware/MiniSTM32Preburn/`: STM32F103RCT6 bare-metal firmware, build scripts, serial flash script, and PC protocol test.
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

This firmware intentionally proves only the host-to-MCU protocol. Real lower-controller or driver output must be added later after the vehicle IO map is confirmed.

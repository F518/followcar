# MiniSTM32Preburn

Safe preburn firmware for an ALIENTEK / OpenEDV MiniSTM32 V4 board with
STM32F103RCT6.

This project intentionally does not drive motors, brakes, servos, relays, CAN,
or any vehicle actuator. It only validates the UART protocol used by
`DaliangAuto/vision-follow-car` so the board can act as a safe middle-controller
prototype before real vehicle IO is mapped.

## Hardware Target

- Board: ALIENTEK / OpenEDV MiniSTM32 V4
- MCU: STM32F103RCT6
- Clock: external 8 MHz HSE, PLL x9, 72 MHz SYSCLK
- UART: USART1 on PA9/PA10, 115200 8N1
- LEDs: PA8 and PD2, active-low by default in `src/board.h`
- Mode buttons: PC5 active-low and PA0 active-high

## Protocol

The frame format follows the reference project:

- Fixed length: 22 bytes
- SOF: `0xAA 0x55`
- Version: `0x01`
- CRC: CRC16-MODBUS over bytes 2..19
- MCU -> Host:
  - `TYPE=0x01`: training/status frame, sent at 50 Hz in training mode
  - `TYPE=0x02`: follow-ready frame, sent at 10 Hz in follow mode
- Host -> MCU:
  - `TYPE=0x10`: follow command frame with `STEER`, `THR_REF`, `BRAKE`

## Build

On this Windows machine, run:

```powershell
.\build.ps1
```

On a machine with GNU Make installed, you can also run:

```powershell
make
```

Expected outputs:

- `build/MiniSTM32Preburn.elf`
- `build/MiniSTM32Preburn.bin`
- `build/MiniSTM32Preburn.hex`

## Flash Over CH340 Serial ISP

1. Set `BOOT0=1`, `BOOT1=0`.
2. Press reset so the STM32 enters the ROM bootloader.
3. Flash. This MiniSTM32 V4 board was verified with `stm32loader -R -B`, which
   matches its one-key CH340 download circuit:

```powershell
.\flash_serial.ps1 COM3
```

4. Set `BOOT0=0`.
5. Press reset again to run from Flash.

If you want the raw command:

```powershell
stm32loader -p COM3 -b 115200 -R -B -e -w -v -g 0x08000000 .\build\MiniSTM32Preburn.bin
```

If serial ISP cannot enter the bootloader, use ST-LINK/SWD and flash the `.hex`
or `.elf` artifact with STM32CubeProgrammer.

## PC Protocol Test

After the firmware is running from Flash:

```powershell
python .\tools\protocol_test.py --port COM3
```

The script listens for MCU frames, sends one valid `TYPE=0x10` command, and
checks whether follow/status frames continue to parse correctly.

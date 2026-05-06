# MiniSTM32Preburn

Firmware for an ALIENTEK / OpenEDV MiniSTM32 V4 board with STM32F103RCT6.

Version `0.2.0` adds a bench-safe low-speed driver-control path for reproducing
the `DaliangAuto/vision-follow-car` scheme without a Jetson/upper computer:
standard RC throttle input or direct UART command goes into STM32, and STM32
outputs low-voltage control signals for the recommended balance-car controller.

This firmware still does not implement steering CAN/servo control. It only
prepares the drive controller side so the chassis can be brought up carefully.

## Hardware Target

- Board: ALIENTEK / OpenEDV MiniSTM32 V4
- MCU: STM32F103RCT6
- Clock: external 8 MHz HSE, PLL x9, 72 MHz SYSCLK
- UART: USART1 on PA9/PA10, 115200 8N1
- LEDs: PA8 and PD2, active-low by default in `src/board.h`
- Arm/disarm buttons: PC5 active-low or PA0 active-high

## Low-Speed Drive IO

These pins follow the reference MCU project's balance-car-driver idea:

- `PA1`: RC throttle PWM input, standard 1000..2000 us pulse, 1500 us neutral
- `PA6`: TIM3_CH1 PWM output, 1 kHz
- `PA7`: TIM3_CH2 PWM output, 1 kHz
- `PB13`: reverse line, open-drain, active-low
- `PB14`: stop line, open-drain, active-low
- `GND`: common signal ground with receiver/driver

Safety defaults:

- Power-on state is disarmed, PWM duty is 0, stop line is asserted.
- Press the board key once to arm; press again to disarm.
- If an RC receiver is connected, arming is allowed only while throttle is near
  neutral.
- RC signal loss stops the driver after about 120 ms.
- UART command loss stops the driver after about 300 ms.
- PWM duty is capped at `DRIVER_SAFE_MAX_DUTY=200`, so 20% maximum by default.

The photographed driver board is marked `QC-PHC01-A-V12.2`. Do not connect STM32
pins to phase/motor/battery terminals. Only connect to known low-voltage control
pins after confirming the connector labels with the reference wiring or a meter.

## UART Protocol

The frame format follows the reference project:

- Fixed length: 22 bytes
- SOF: `0xAA 0x55`
- Version: `0x01`
- CRC: CRC16-MODBUS over bytes 2..19
- MCU -> PC:
  - `TYPE=0x01`: status frame, sent at 10 Hz
- PC -> MCU:
  - `TYPE=0x10`: direct drive command with `THR_REF`, `BRAKE`, and `GEAR`

`GEAR=1` means reverse, `GEAR=2` means neutral/stop, and `GEAR=3` means drive.

## Build

On this Windows machine, run:

```powershell
.\build.ps1
```

Expected outputs:

- `build/MiniSTM32Preburn.elf`
- `build/MiniSTM32Preburn.bin`
- `build/MiniSTM32Preburn.hex`

## Flash Over CH340 Serial ISP

This MiniSTM32 V4 board was verified with `stm32loader -R -B`, which matches its
one-key CH340 download circuit:

```powershell
.\flash_serial.ps1 COM3
```

If serial ISP cannot enter the bootloader, use ST-LINK/SWD and flash the `.hex`
or `.elf` artifact with STM32CubeProgrammer.

## Bench Tests

Keep the wheels off the ground for first tests.

Protocol smoke test:

```powershell
python .\tools\protocol_test.py --port COM3
```

Direct UART drive burst. The board must be armed with the key first:

```powershell
python .\tools\send_drive_command.py --port COM3 --throttle 80 --duration 0.5
```

Reverse burst:

```powershell
python .\tools\send_drive_command.py --port COM3 --reverse --throttle 80 --duration 0.5
```

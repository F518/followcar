# MiniSTM32Preburn

Firmware for an ALIENTEK / OpenEDV MiniSTM32 V4 board with STM32F103RCT6.

Version `0.3.0` is a throttle-monitor firmware. It adds STM32 into the vehicle
only as a passive observer: PA1 reads the real pedal signal through the ADC and
USART1 prints voltage/percentage reports. It does not output throttle, PWM,
stop, reverse, brake, CAN, or motor-control signals.

## Hardware Target

- Board: ALIENTEK / OpenEDV MiniSTM32 V4
- MCU: STM32F103RCT6
- Clock: external 8 MHz HSE, PLL x9, 72 MHz SYSCLK
- UART: USART1 on PA9/PA10, 115200 8N1
- ADC input: PA1 / ADC1_IN1
- LEDs: PA8 and PD2, active-low by default in `src/board.h`

## Throttle Monitor Wiring

Keep the pedal connected to the balance-car controller exactly as it was when
the bottom layer ran successfully. Add STM32 as a parallel high-impedance
listener only:

```text
Balance-car controller GND  -> MiniSTM32 GND
Pedal throttle SIG          -> 4.7k or 10k resistor -> MiniSTM32 PA1
```

Do not connect MiniSTM32 5V/3V3 to the throttle line. Do not disconnect the
pedal from the controller for this test.

Measured calibration on this vehicle:

```text
Pedal released: 0.89 V
Pedal fully pressed: 2.58 V
```

The firmware maps this range to `0.0%..100.0%`.

## Serial Output

After flashing, run:

```powershell
python .\tools\throttle_monitor.py --port COM3
```

Example:

```text
THR raw=1104 mv=889 pct=0.0 idle_mv=890 full_mv=2580
THR raw=2150 mv=1732 pct=49.8 idle_mv=890 full_mv=2580
THR raw=3198 mv=2576 pct=99.7 idle_mv=890 full_mv=2580
```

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

## Safety

- Wheels should stay off the ground while testing.
- STM32 GND must be common with the balance-car controller GND.
- PA1 must see only the pedal signal range, currently about `0.89V..2.58V`.
- This version cannot move the car by itself; it only reports what the pedal is
  doing.

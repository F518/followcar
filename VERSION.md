# Version History

## throttle-monitor-v0.3.0

- Replaces the active drive test loop with a passive PA1/ADC throttle monitor.
- Uses the measured pedal calibration: released `0.89V`, fully pressed `2.58V`.
- Prints ASCII throttle reports over USART1 at 115200 baud.
- Adds `tools/throttle_monitor.py`.
- Does not initialize driver output pins or command the vehicle.

Rollback branch after deployment: `rollback/throttle-monitor-v0.3.0`.

## drive-rc-v0.2.0

- Adds low-speed RC/UART driver-control firmware for MiniSTM32 V4.
- Adds RC throttle input on PA1 with neutral arming and signal-loss stop.
- Adds 1 kHz TIM3 PWM output on PA6/PA7 with a 20% default safety cap.
- Adds PB13 reverse and PB14 stop open-drain control lines following the reference project style.
- Adds direct UART drive command tool `tools/send_drive_command.py`.
- Keeps power-on disarmed and requires the board key to arm before motion commands are applied.

Rollback branch after deployment: `rollback/drive-rc-v0.2.0`.

## preburn-v0.1.0

- Adds safe MiniSTM32 V4 preburn firmware for STM32F103RCT6.
- Implements the DaliangAuto vision-follow-car UART frame shape: 22 bytes, `0xAA55`, version `0x01`, CRC16-MODBUS, `TYPE=0x01`, `TYPE=0x02`, and `TYPE=0x10`.
- Uses USART1 PA9/PA10 at 115200 8N1.
- Uses board LEDs only for heartbeat and command-parse status.
- Keeps `actuator_apply()` as a safety placeholder with no real vehicle output.

Rollback branch after deployment: `rollback/preburn-v0.1.0`.

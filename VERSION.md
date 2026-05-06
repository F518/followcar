# Version History

## preburn-v0.1.0

- Adds safe MiniSTM32 V4 preburn firmware for STM32F103RCT6.
- Implements the DaliangAuto vision-follow-car UART frame shape: 22 bytes, `0xAA55`, version `0x01`, CRC16-MODBUS, `TYPE=0x01`, `TYPE=0x02`, and `TYPE=0x10`.
- Uses USART1 PA9/PA10 at 115200 8N1.
- Uses board LEDs only for heartbeat and command-parse status.
- Keeps `actuator_apply()` as a safety placeholder with no real vehicle output.

Rollback branch after deployment: `rollback/preburn-v0.1.0`.

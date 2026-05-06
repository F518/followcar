# Rollback Guide

This repository is versioned through GitHub commits plus stable rollback branches.

## Known Rollback Points

- `rollback/throttle-monitor-v0.3.0`: MiniSTM32 V4 passive pedal ADC monitor.
- `rollback/drive-rc-v0.2.0`: MiniSTM32 V4 low-speed RC/UART driver-control version.
- `rollback/preburn-v0.1.0`: first safe MiniSTM32 V4 protocol-only preburn firmware.

## Roll Back in GitHub UI

1. Open the target rollback branch listed above.
2. Use GitHub compare/revert if you want a normal revert commit.
3. If you need to hard-reset `main`, move `main` back to the rollback commit using an admin-safe ref update.

## Roll Back with Git CLI

```bash
git fetch origin
git checkout main
git reset --hard origin/rollback/throttle-monitor-v0.3.0
git push --force-with-lease origin main
```

Use `--force-with-lease`, not plain `--force`, so Git refuses the push if someone else advanced `main`.

## Firmware Rollback

After checking out the target version, rebuild and reflash:

```powershell
cd firmware/MiniSTM32Preburn
.\build.ps1
.\flash_serial.ps1 COM3
python .\tools\throttle_monitor.py --port COM3
```

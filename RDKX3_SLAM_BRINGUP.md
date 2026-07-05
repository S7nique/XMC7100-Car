# RDK X3 SLAM Bringup Notes

This project ports the OriginBot lower controller role from STM32 to XMC7100.
The RDK X3 talks to the XMC7100 through one UART link and runs the ROS 2 SLAM
stack with the lidar connected directly to the RDK X3.

## Git Rollback Points

- Baseline tag: `backup-before-slam-uart-imu`
- Development branch: `feature/xmc7100-rdkx3-slam`
- Pre-work checkpoint commit: `backup: mark pre-slam baseline`

To return to the original firmware state, switch back to `main` or inspect the
baseline tag. Avoid destructive resets unless the current work has been copied
or committed.

## UART Wiring

- XMC7100 UART TX -> RDK X3 `ttyS3` RX
- XMC7100 UART RX -> RDK X3 `ttyS3` TX
- XMC7100 GND -> RDK X3 GND
- Use 3.3 V TTL level signaling.
- Use 8 data bits, no parity, 1 stop bit, and no hardware flow control.

The XMC7100 firmware uses the `Con_UART` channel for this link. The generated
configuration maps it to `SCB2`.

## Protocol Frames

All frames use the existing OriginBot-style format:

```text
0x55, func_id, payload_len, payload..., checksum, 0xBB
```

The checksum is the low 8 bits of the payload byte sum.

### RDK X3 to XMC7100

- `0x01`: wheel speed command
  - payload: `left_dir, left_l, left_h, right_dir, right_l, right_h`
  - direction byte `0x00` means negative, any non-zero value means positive.
  - speed values are unsigned magnitudes in mm/s and are clamped by firmware.

### XMC7100 to RDK X3

- `0x02`: wheel speed feedback
  - payload: `left_dir, left_l, left_h, right_dir, right_l, right_h`
  - speed values are unsigned magnitudes in mm/s.
- `0x03`: accelerometer raw values
  - payload: `ax_l, ax_h, ay_l, ay_h, az_l, az_h`
- `0x04`: gyroscope raw values
  - payload: `gx_l, gx_h, gy_l, gy_h, gz_l, gz_h`
- `0x05`: angle frame
  - currently sent as zeros; do not use it as a trusted orientation source.
- `0x06`: battery/status frame
  - payload includes battery/status bytes and compact IMU diagnostic status.

The extended `0x0A` IMU diagnostic frame is disabled by default in firmware
(`ENABLE_IMU_DIAG_FRAME=0`). Keep it disabled when using the stock
`originbot_base` driver because the driver expects the compatible 11-byte
upload frames above and can report frame-tail errors if long debug frames are
mixed into the same UART stream.

## ROS 2 Bringup Checklist

1. Configure the RDK X3 base driver to open `/dev/ttyS3`.
2. Confirm the driver subscribes to `/cmd_vel` and sends `0x01` speed frames.
3. Confirm the driver parses `0x02` and publishes `/odom`.
4. Confirm the driver parses `0x03` and `0x04` and publishes `/imu`.
5. Start the lidar on the RDK X3 and confirm `/scan`.
6. Start the base with IMU enabled, matching the OriginBot SLAM flow.
7. Start Cartographer and inspect `/map` in RViz.
8. Drive slowly with keyboard teleop and save the map after coverage is enough.

Expected topic set:

```text
/cmd_vel
/odom
/imu
/scan
/tf
/map
```

Expected TF chain:

```text
map -> odom -> base_footprint/base_link -> laser
```

## Field Checks

- If forward/backward motion is reversed, check motor direction bytes and wheel
  encoder signs before changing SLAM settings.
- If rotation drifts badly, check the gyroscope z-axis sign and unit conversion
  on the RDK X3 driver.
- If map scale is wrong, check wheel diameter, encoder count, and wheel-speed
  conversion before tuning Cartographer.
- If TF jumps or duplicates appear, ensure either raw odom or EKF publishes the
  odom transform, not both.

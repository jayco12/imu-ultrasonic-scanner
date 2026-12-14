# IMU + Ultrasonic Spatial Scanner

A handheld prototype that streams orientation estimates and ultrasonic
range measurements for 3D visualization.

## How it works

- The firmware reads accelerometer and gyroscope data from an MPU6050 over I²C.
- A complementary filter combines accelerometer and gyroscope readings
  to estimate roll and pitch. Yaw is estimated by integrating the gyroscope.
- An ultrasonic sensor measures distance along its beam. The firmware
  outputs one CSV row roughly every 100 ms.

## Serial output

`roll_deg,pitch_deg,yaw_deg,distance_cm`

A distance of `-1` means the ultrasonic sensor returned no echo before
the timeout.

## Limitations

Yaw drifts over time because the prototype has no absolute heading
reference. Each range reading measures distance along one beam direction,
and translating the scanner introduces position error because the firmware
tracks orientation only.
# ESP32 Robot Car

![robot](docs/robot.jpg)

A four-wheel Wi-Fi robot car built for the MEAM 5100 (Design of Mechatronic Systems) final competition at the University of Pennsylvania, 2025, by a team of three. It drives under manual control from a laptop browser, follows walls with ToF sensors, and navigates to field targets with Vive localization.

Project page: [wangcy0928.github.io/posts/car](https://wangcy0928.github.io/posts/car/)

**My role:** mechanical design and CAD (chassis, decks, attack mechanism) and the control software; I also helped with the wiring and soldering.

## Hardware (V2)

| CAD model | Front | Bottom |
|---|---|---|
| ![CAD](hardware/v2-cad.jpg) | ![front](hardware/v2-front.jpg) | ![bottom](hardware/v2-bottom.jpg) |

- Three plates stacked on standoffs: motors on the bottom plate, motor drivers between the plates, controller and Vive circuits on top.
- Four DC gear motors with quadrature encoders, skid steering.
- Free-spinning rollers on corner arms, outside the wheels, so the robot meets a wall with a roller rather than a tire.
- Front and left VL53L1X ToF sensors for wall following; two Vive photodiode circuits for position and heading.
- A servo-driven arm for pressing tower buttons; a TopHat board reports health to the referee over I2C.

## Firmware

[`firmware/robot_car`](firmware/robot_car) is the competition firmware for an ESP32-S3 with seven reliability fixes. Its four modes, switched from a browser:

- **WEB**: manual driving (buttons, keys, joystick) and live tuning of each wheel's PI gains
- **NAV**: drive to a Vive coordinate, or along a preset route to the towers and the opponent's base
- **WALL**: follow the left wall with the two ToF sensors
- **STOP**: stop all motors, also forced when the TopHat reports zero health

Low level: the ESP32's PCNT units count the encoders, each wheel runs a PI speed loop at 50 Hz, and MCPWM drives the motors.

The fixes: a Wi-Fi watchdog, non-blocking Vive re-sync and attack, Vive and ToF filters that can no longer lock up, encoder counter wrap, and a rate-limited joystick. See [CHANGES.md](firmware/CHANGES.md). The game charges 1 HP for every Wi-Fi packet, so none of them add traffic: the watchdog checks whether a client is still connected to the access point instead of sending heartbeats, and the joystick sends only when its value changes, at most five times a second.

The robot is driven from this page, served by the ESP32 over its own Wi-Fi access point:

![control page](docs/control-page.png)

## Tests

`tests/run_tests.sh` compiles the firmware on a PC against stub ESP32 headers and replays the scenarios behind the fixes; all eleven checks pass. These tests cover the logic only: this version has not yet been run on the robot.

```sh
sh tests/run_tests.sh
```

## Building

Open `firmware/robot_car/robot_car.ino` in the Arduino IDE with the ESP32 core, board ESP32-S3. Libraries: Pololu `VL53L1X`, and the course-provided `vive510.h/.cpp` (not included here). Set your own access-point password (`AP_PSWD`) before flashing.

## Credits

Team project of three; the firmware builds on the team's competition code. The Vive decoding library is by Mark Yim for MEAM 510 and is not included or covered by this license.

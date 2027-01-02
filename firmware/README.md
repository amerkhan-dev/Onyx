# Firmware (C++)

The code that will run on the robot. So far:

- `lib/pid/`: a PID controller. P and D are tested on a laptop; I has no test yet.
- `src/main.cpp`: a board test that prints an "alive" message once a second.

`platformio.ini` still targets an ESP32 from an earlier plan. It hasn't been
switched to the Pololu 3pi+ 2040 yet, so `pio run` does not build for the robot.

Install [PlatformIO](https://platformio.org/install), then from this folder:

```sh
pio test -e native      # unit tests, no board needed
pio run                 # build the board test (ESP32 only for now)
```

Put logic with no hardware calls (such as PID math) in `lib/<name>/`, so the
unit tests can run it on a laptop. Code that touches pins goes in `src/`.

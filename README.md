# Onyx

A small warehouse-style robot that will follow taped floor lanes, drive to
stations, and detect and recover from its own failures. Built over winter break
2026–27.

**Status: early.** The steering controller (PID) is written, and its P and D
parts are tested on a laptop. The robot is on backorder, so nothing has run on hardware yet.

## What works today

| Piece | State | Where |
| --- | --- | --- |
| PID controller: P and D | Written, 5 unit tests pass on a laptop | [`firmware/lib/pid/`](firmware/lib/pid) |
| PID controller: I | Written, no test of its own yet | [`firmware/lib/pid/`](firmware/lib/pid) |

The tests check that the controller steers back when the robot is right of the
line, steers back the other way when it is left of the line, does nothing when
it is on the line, eases off the turn as the robot closes in on the line, and
skips D when no time has passed. They are in
[`test_pid.cpp`](firmware/test/test_pid/test_pid.cpp), and GitHub runs them on
every push.

### The controller so far

```
error  = target - measurement
P      = Kp × error
D      = Kd × (error - previous error) / dt
I      = Ki × (running total of error × dt)
output = P + I + D
```

- **P** turns harder the further the robot is from the line.
- **D** looks at how fast the error is changing. As the robot closes in on the
  line, D pushes against P, so the turn softens. This is meant to reduce
  overshoot. On the first update there is no previous error, so D is zero.
- **I** adds up the error over time, so a small error that never goes away builds
  into a stronger correction. The total has no limit yet, so a long error could
  make it grow too large.

`Kp`, `Ki` and `Kd` are the gains: they set how strongly each part acts. `dt` is the
time since the last update, in seconds.

### Run the tests

No robot needed. Install [PlatformIO](https://platformio.org/install), then:

```sh
cd firmware
pio test -e native
```

## What's next

Everything below is planned, not built.

**Before the robot arrives**

- [ ] Finish the PID controller: test I, and limit how far its total can build up
- [ ] Line position: turn five line-sensor readings into one "how far off the line" number
- [ ] Python simulator of the robot following a line
- [ ] Weak-motor test: weaken one motor mid-run and compare PID with an adaptive controller, with plots

**On the real robot**

- [ ] Drive, and follow a taped line
- [ ] Stations, state machine, watchdog, and lost-line recovery
- [ ] Log every run, and train a model to predict failures before they happen

## The robot

Onyx uses a pre-built [Pololu 3pi+ 2040](https://www.pololu.com/product/5001)
(Standard Edition), so the work here is the software. It has an RP2040
microcontroller, wheel encoders, five line sensors, front bump sensors, and a
motion sensor (IMU). It has no distance sensor, so it will stop when it bumps
something, not before.

## Planned design

```mermaid
flowchart TB
    L["Laptop: Python<br/>logging, failure prediction, ROS 2"]
    R["Robot (RP2040): C++<br/>PID, line following, state machine, watchdog, recovery"]
    H["Motors, encoders, line sensors, bumpers, IMU"]
    R -- "USB: sensor data" --> L
    L -- "USB: commands" --> R
    R <--> H
```

Anything that has to react quickly runs on the robot, so it can still stop
itself if the laptop disconnects.

## Layout

| Folder | What it's for | Now |
| --- | --- | --- |
| [`firmware/`](firmware) | Robot code (C++, PlatformIO) | PID controller and tests. The board settings and test program are still for an ESP32, from an earlier plan. |
| [`ros2_ws/`](ros2_ws) | Laptop code (Python, ROS 2) | Empty package |
| [`tools/`](tools) | Logging and plotting scripts | Empty |
| [`ml/`](ml) | Failure prediction | Empty |
| [`hardware/`](hardware) | Parts list | Empty |
| [`docs/`](docs) | Course layout, plots | Empty |

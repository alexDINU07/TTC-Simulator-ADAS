# TTC-Simulator-ADAS

A modular C++ command-line simulator for Autonomous Emergency Braking (AEB) and Time-to-Collision (TTC) evaluation. The program reads vehicle telemetry from a CSV file, evaluates collision risk frame by frame using basic kinematic thresholds, and logs critical braking activations into a fixed-capacity dynamic buffer.

## Module Architecture

The codebase is split into three modules orchestrated by `main.cpp`:

- **telemetry** (`telemetry.h`, `telemetry.cpp`): Parses CSV sensor logs (timestamp, ego speed, target speed, distance) into a heap-allocated `TelemetryFrame` array. It performs a two-pass file read (counting valid entries first to allocate the exact required array size before reading the values) and resets pointers to nullptr on cleanup.
- **aeb_engine** (`aeb_engine.h`, `aeb_engine.cpp`): Stateless physics evaluation module. It takes a read-only `TelemetryFrame` pointer, checks input bounds, computes kinematic metrics, and returns an `AebResult` containing the evaluated state (SAFE, WARNING, or AEB_ACTIVE).
- **event_logger** (`event_logger.h`, `event_logger.cpp`): Manages an `EventLogger` buffer that records `AebEvent` entries only when AEB_ACTIVE is triggered, then prints a summary table at the end of the simulation.

## Physics and Decision Model

Each telemetry frame is evaluated assuming a constant maximum deceleration of a_max = 8.0 m/s^2:

- **Relative Speed:** v_rel = v_ego - v_target
- **Minimum Braking Distance:** d_brake = v_ego^2 / (2 * a_max)
- **Time-to-Collision (TTC):** TTC = d / v_rel for v_rel > 0. When v_rel <= 0 (target vehicle moving at equal or higher speed), TTC is set to -1.0 to indicate no closing rate.

State transitions are resolved in the following priority order:

1. **AEB_ACTIVE:** Triggered when 0 <= TTC < 2.0 s, or when the ego vehicle is moving (v_ego > 0) and current distance falls within the stopping limit (d <= d_brake).
2. **WARNING:** Triggered when 2.0 s <= TTC <= 5.0 s and the physical braking distance is not yet breached.
3. **SAFE:** All other valid telemetry frames.

Frames containing negative speed, timestamp, or distance values are flagged (brakingDistance = -1.0) and skipped during execution.

## Memory Management

Memory allocation and cleanup are handled manually across all modules:

- Dynamic allocations use `new (nothrow)` with explicit nullptr checks and rollback cleanup if a subsequent allocation fails.
- `EventLogger` allocates its buffer once before the simulation loop using the worst-case capacity (equal to the total frame count), avoiding reallocations during frame processing and preventing buffer overflows via index bounds checks.
- Read-only parameters are passed via const pointers across module boundaries.

## Input Data Format

The simulator reads `data/telemetry.csv` using SI units (s, m/s, m):

```csv
timeStamp,egoSpeed,targetSpeed,distance
0.0,20.0,25.0,45.0
0.5,22.0,22.0,42.0
1.0,25.0,20.0,50.0
1.5,25.0,15.0,35.0
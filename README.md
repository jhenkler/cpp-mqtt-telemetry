# C++ MQTT Telemetry Publisher

## Overview
A C++ MQTT-based telemetry service that publishes structured JSON sensor data
with graceful shutdown, non-blocking reconnect logic, and runtime configuration.

## Features
- libmosquitto client with background network loop
- Non-blocking reconnect with exponential backoff
- Graceful shutdown via SIGINT/SIGTERM
- Versioned JSON telemetry schema
- Runtime configuration via JSON
- Thread-safe logging with runtime log level

## Architecture
main() -> MqttClient -> Mosquitto broker (Docker)
           |
           -> JSON schema v1

## How to Run
1. Start broker (Docker)
2. Build with CMake
3. Run publisher
4. Subscribe with mosquitto_sub

## Failure Handling
- Broker restart
- Network loss
- Clean shutdown

## Failure Scenarios
- Broker restart: client reconnects automatically
- Network loss: non-blocking retry with backoff
- SIGINT/SIGTERM: clean disconnect and shutdown
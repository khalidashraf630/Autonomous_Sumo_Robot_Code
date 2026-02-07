# Autonomous Sumo Robot
## Robotics Championship

## Abstract
This project presents a fully autonomous sumo robot designed and implemented for participation in the Robotics Championship. The robot is capable of detecting opponents, avoiding arena boundaries, and executing adaptive strategies based on the opponent’s behavior. Multiple sensors and actuators are integrated to ensure fast response, accurate detection, and effective attack or defense during the match.

## System Overview
The robot is built around an Arduino Mega microcontroller, selected for its high number of I/O pins and suitability for multi-sensor systems. The mechanical and control design focuses on stability, fast reaction, and robustness in a competitive sumo environment.

## Hardware Components
- **Microcontroller:** Arduino Mega
- **Drive System:** Two brushed DC motors (differential drive)
- **Motor Drivers:** As implemented in code
- **Sensors:**
  - Four IR sensors for edge (white line) detection
  - Five ultrasonic sensors:
    - Two front sensors (opponent angle estimation)
    - One left sensor
    - One right sensor
    - One rear sensor
- **Actuators:** Two servo motors for offensive/defensive arms

## Control Strategies
The robot operates in fully autonomous mode and supports two distinct control programs selected according to the opponent.

### Offensive Mode
- Activated at the start of the round
- Servo arms open immediately
- Robot attacks the opponent aggressively

### Strategic / Defensive Mode
- High-speed movement and turning
- Avoids direct attacks
- Aims to force the opponent outside the arena

## Navigation Logic
- **Search Behavior:** Robot rotates when no opponent is detected
- **Edge Detection:** Immediate turning when the arena edge is detected
- **Priority:** Edge avoidance has higher priority than attack

## Platform
- **Controller:** Arduino Mega
- **Language:** Arduino C/C++
- **Mode:** Fully autonomous

## License
MIT License

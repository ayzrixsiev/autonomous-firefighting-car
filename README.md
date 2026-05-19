# FireCar R4

Autonomous fire-fighting robot car built with Arduino UNO R4 WiFi.

FireCar R4 can detect fire and smoke, navigate toward the source, and automatically extinguish flames using a water pump system. The robot can operate in two modes:

* Autonomous fire-fighting mode
* Manual Wi-Fi control from a phone

## Features

* Flame detection using 3 flame sensors
* Smoke detection using MQ sensor
* Autonomous navigation toward fire
* Automatic fire extinguishing system
* Wi-Fi remote control interface
* Servo-controlled water spraying
* Differential drive motor control
* Real-time monitoring through Serial output

## How It Works

1. Sensors continuously scan for flame and smoke.
2. The robot determines the fire direction.
3. The car moves toward the fire source.
4. When the fire is close enough, the robot:

   * stops,
   * activates the pump,
   * sprays water using a sweeping servo motion.

## Why It Is Useful

This project demonstrates practical applications of:

* Embedded systems
* Robotics
* Autonomous navigation
* Sensor fusion
* IoT and Wi-Fi communication
* Real-time decision making

It can be used as:

## Hardware

* Arduino UNO R4 WiFi
* L298N Motor Driver
* Flame Sensors ×3
* MQ Smoke Sensor
* Servo Motor
* Water Pump + Relay
* DC Motors + Chassis
* Li-ion Battery Pack

## Modes

### Autonomous Mode

The robot automatically detects and extinguishes fire.

### Manual Mode

The robot can be controlled from a phone over Wi-Fi.

## Demo

![FireCar](/imgs/IMG_7432.JPG)
![FireCar](/imgs/IMG_7433.JPG)

## Future Improvements

* Computer vision fire detection
* Obstacle avoidance
* Mobile application
* Battery monitoring
* Mapping and path planning
* AI-based fire classification

## License

MIT License
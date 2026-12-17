# Arduino-Based Robot Car: Ultrasonic Sensing for Dynamic Path Replanning

A robot car that detects obstacles with an ultrasonic sensor and chooses a new path. A GPS module reports its location on the Serial Monitor.

## Components
| Component | Purpose |
|---|---|
| Arduino Uno | Controls the robot |
| L293D motor driver | Drives the DC motors |
| HC-SR04 sensor | Measures distance |
| SG90 servo motor | Turns the sensor |
| NEO-6M GPS module | Reports location |
| 4 DC gear motors | Move the robot |
| 2-cell Li-ion battery | Supplies power |

## Connections
| From | To |
|---|---|
| L293D IN1, IN2 (left) | D2, D3 |
| L293D IN3, IN4 (right) | D4, D5 |
| Left motor pair / right motor pair | L293D output 1 / output 2 |
| Servo signal | D10 |
| HC-SR04 TRIG, ECHO | A0, A1 |
| GPS TX, RX | A2, A3 |
| Battery | L293D motor supply |
| Battery, L293D, Arduino, sensors | Common GND |

Enable both L293D channels. The Arduino needs its own supply connection (USB or the battery through VIN/DC jack).

## Flowchart
```mermaid
flowchart TD
  A([Start]) --> B[Measure distance ahead]
  B --> C{More than 25 cm?}
  C -- Yes --> D[Move forward]
  D --> B
  C -- No --> E[Stop and scan left and right]
  E --> F{Both blocked?}
  F -- Yes --> G[Reverse]
  F -- No --> H[Turn to the clearer side]
  G --> H
  H --> B
```

## Setup
1. Install the Arduino IDE.
2. In Library Manager, install **Servo** and **TinyGPSPlus**.
3. Open `code/robot_car/robot_car.ino`, select **Arduino Uno** and the port, then upload.
4. Open the Serial Monitor at 9600 baud to see GPS coordinates (outdoors).

## Future Scope
Bluetooth or Wi-Fi control, more sensors and GPS waypoint navigation.

## Author
Paghadar Preet, ICT Engineering, Marwadi University
Guide: Prof. Vishal Solanki

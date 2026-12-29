# Smart Automatic Door System

An Arduino Uno-based touchless door prototype that detects a nearby person using an HC-SR04 ultrasonic sensor and operates an SG90 servo motor to open and close a model door.

## Project overview

The ultrasonic sensor measures the distance between the door and an approaching person. When an object is detected at **20 cm or less**, the Arduino commands the servo motor to rotate to the open position (**90°**). The door remains open while an object continues to be detected and closes after **4 seconds** without a new detection.

## Components

- Arduino Uno R3
- HC-SR04 ultrasonic distance sensor
- SG90 micro servo motor
- Breadboard and jumper wires
- USB cable / suitable 5 V power source
- Optional buzzer (see pin note below)

## Pin connections

| Component | Component pin | Arduino Uno |
|---|---|---|
| HC-SR04 | VCC | 5V |
| HC-SR04 | GND | GND |
| HC-SR04 | TRIG | D11 |
| HC-SR04 | ECHO | D12 |
| SG90 servo | Signal (orange) | D9 (PWM-capable pin) |
| SG90 servo | VCC (red) | 5V supply |
| SG90 servo | GND (brown) | GND |
| Optional buzzer | Positive | D8* |
| Optional buzzer | Negative | GND |

\* **Important:** The project presentation specifies the sensor and servo pins, but does not state the buzzer pin. The sketch uses D8 as a configurable example. Check your actual Tinkercad circuit before enabling the buzzer. To run without a buzzer, set `USE_BUZZER` to `false` in the sketch.

All components must share a common ground. If the servo causes the Arduino to reset or behave erratically, power the servo from a suitable regulated 5 V supply and connect that supply's GND to Arduino GND. Do not connect a servo to an unsuitable high-current source.

## Working principle

1. The Arduino sends a 10-microsecond trigger pulse to the HC-SR04.
2. The sensor emits an ultrasonic burst and receives its echo.
3. The Arduino calculates the one-way distance using the echo time and speed of sound.
4. If the measured distance is greater than 0 cm and at most 20 cm, the servo rotates to 90° to open the door.
5. The door closes to 0° after 4 seconds without another detection.

Distance calculation:

```text
Distance (cm) = Echo duration (µs) × 0.0343 / 2
```

## Software requirements

- Arduino IDE
- Arduino Uno board support
- `Servo` library (included with the standard Arduino AVR board package)

## Upload instructions

1. Download or clone this repository.
2. Open `Smart_Automatic_Door.ino` in Arduino IDE.
3. Connect the Arduino Uno to your computer using USB.
4. Select **Tools → Board → Arduino Uno**.
5. Select the correct serial port under **Tools → Port**.
6. Click **Upload**.
7. Open **Tools → Serial Monitor** and set the baud rate to **9600** to view distance readings and door status.

## Configuration

The main settings are near the top of the sketch:

- `DETECTION_DISTANCE_CM` — detection threshold (default: 20 cm)
- `DOOR_OPEN_TIME_MS` — time before closing after the last detection (default: 4000 ms)
- `DOOR_CLOSED_ANGLE` — closed servo angle (default: 0°)
- `DOOR_OPEN_ANGLE` — open servo angle (default: 90°)
- `USE_BUZZER` — enable or disable the optional buzzer

Adjust the servo angles to suit the mechanical arrangement of your prototype. Keep hands clear of the mechanism while testing.

## Project status

Prototype and simulation project. The code is intended for the Arduino Uno, HC-SR04 and SG90 arrangement described in the project presentation. Confirm the physical wiring and test the servo movement safely before using the system on a real door. This prototype is not a certified safety-rated access-control system.

## License

No license has been assigned yet. Add a license file if you want others to reuse, modify or distribute this project under explicit terms.

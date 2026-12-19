# Line-Following-Robot
# Line-Following Robot

## Project Overview

The goal of this project was to design, build, and program a robot that could follow a line on its own. The robot uses photoresistors to detect the line and a PID controller to correct its position while navigating the track. This project allowed us to apply our knowledge of PCB design, sensors, actuators, programming, and control systems.

This project was completed in a team of three as part of EE 201 at the University of Washington.

## Features

- Photoresistor-based line detection
- PID feedback control for error correction
- Adjustable speed and PID values using potentiometers
- Custom 3D-printed chassis and accessories
- Custom-designed PCB
- Light source and shield for improved sensor accuracy
- Black and white surface calibration

## Hardware Components

- Arduino Mega
- Adafruit Motor Shield
- Two DC motors
- Seven photoresistors
- Four potentiometers
- LEDs and resistors
- Custom PCB
- 3D-printed chassis
- Battery supply
- Power switch
- Two wheels and one caster wheel

## System Design and Implementation

We began by building the potentiometer circuit using four potentiometers, each controlling a different variable: speed (S), proportional (P), integral (I), and derivative (D). This allowed us to adjust the control parameters without modifying and re-uploading the Arduino code.

We then built the photoresistor circuit using seven photoresistors and resistors. We tested the sensors over black and white surfaces and experimented with different sensor heights to improve the accuracy of the readings.

After testing each component individually, we assembled the chassis and connected the potentiometer circuit, photoresistor circuit, motor shield, and Arduino Mega.

## Hardware Design

### 3D-Printed Chassis

We designed and 3D printed our own chassis, which included a built-in light shield, PCB holder, and Arduino holder. This allowed us to customize the layout of our robot and better organize the placement of each component.

Our original chassis lacked several important features, including a built-in light shield and a dimensionally accurate PCB holder. After encountering design and printing issues, we redesigned and reprinted the chassis to create a more organized and compact layout.

### Printed Circuit Board (PCB)

We designed our own PCB for the photoresistor circuit to replace the original breadboard circuit. The photoresistors, resistors, and header pins were soldered onto the PCB.

Using a PCB reduced wiring clutter, freed up space on the chassis, and made it easier to arrange the other components of our robot.

### Light Source and Light Shield

We added LEDs near the photoresistors to provide more consistent lighting. We also designed a light shield attached to the chassis to reduce interference from surrounding light and shadows.

These modifications improved sensor accuracy and helped the robot better distinguish between black and white surfaces.

### Power Supply

We increased the battery supply to improve power reliability and reduce potential interruptions during operation.

## Sensor Calibration

Before running the robot, we calibrated the seven photoresistors by placing them over white and black reference surfaces. These readings were used to map the sensor values and help determine the robot's position relative to the line.

Through testing, we found that positioning the photoresistors approximately 5 mm above the ground provided better sensor accuracy.

## PID Control

The PID controller was implemented to correct the robot's position whenever it moved away from the line.

- **Proportional (P):** Accounts for the current error.
- **Integral (I):** Accounts for accumulated past errors.
- **Derivative (D):** Accounts for changes in error.

The combined PID output adjusts the left and right motors to steer the robot back toward the line. We repeatedly tested the robot and adjusted the PID values using the potentiometers to improve its error correction and ability to navigate turns.

### Final PID Values

| Parameter | Value |
|---|---:|
| Proportional (P) | 60 |
| Integral (I) | 0 |
| Derivative (D) | 4 |

## Testing and Results

We tested each component individually before testing the complete robot. This included verifying motor direction, potentiometer functionality, photoresistor sensitivity, and PID error correction.

| Metric | Result |
|---|---|
| Optimal sensor height | Approximately 5 mm |
| Black surface readings | 150 to 250 |
| White surface readings | -60 to -30 |
| Calibration time | Approximately 30 seconds |
| Track completion time | 2 minutes and 5 seconds |

Our robot successfully completed the track with little difficulty. Although its completion time was slower than the leaderboard times, the robot demonstrated functional line detection and error correction.

## Future Improvements

- Integrate LEDs directly into the PCB to improve lighting reliability.
- Improve the placement and spacing of LEDs within the light shield.
- Further optimize PID values to improve navigation and error correction.
- Reduce calibration time and improve overall track completion time.

## Tools and Technologies

- Arduino Mega
- Arduino IDE
- C/C++
- KiCad
- Fusion 360
- PCB Design
- 3D Printing
- PID Control

## Skills Developed

Throughout this project, we gained hands-on experience with circuit design, soldering, PCB design, 3D modeling, Arduino programming, and feedback control systems. We also improved our testing, troubleshooting, teamwork, communication, and problem-solving skills.

## Acknowledgments

This project was completed as part of EE 201 at the University of Washington. The custom chassis, PCB, and final implementation were developed by our team using course-provided materials, resources, and starter code.

# Introduction
This repository is part of **Systems Engineering Project 1 (SEP1)**, the first module in a three-trimester **Systems Engineering Project (SEP)** series.  

Each SEP combines **Mechanical** and **Electrical & Computer Engineering (ECE)** aspects. For SEP1, the **Mechanical** goal was to build a system capable of **360° rotation** and **90° tilting** for a drone-jamming gun. You can read more about it on my [blog](https://hafeez.dev).  

This repository documents the **ECE** aspect, specifically the code my team developed to meet the requirements set by our professors.

# Problem Statement
The misuse of drones in sensitive areas poses serious safety and security risks, while current countermeasures rely on costly equipment and human operators. Autonomous robots offer a safer, more efficient alternative, but require a robust navigation system to operate effectively. In this project, we developed a wall-hugging navigation system as a foundation for more advanced autonomous navigation in the future.

# SEP1 Requirements
<img src="./.github/images/maze.png" alt="Maze Diagram" width="300" style="display:block; margin: 10px auto;">

1. Autonomously traverse the walled circuit at least once clockwise and counter-clockwise at 25 ticks/100ms.
2. Showcase "Remote Telemetry" of all sensor data at a refresh rate of 2 Hz on a PuTTY terminal.
3. Blink both light modules at 2 Hz while the robot moves; turn them off when stationary.
4. Output appropriate warnings via the MP3 module when sensors detect a nearby wall.
5. Additional features, e.g., LCD display and buzzer.

# System Overview

<img src="./.github/images/system_overview.png" alt="System Overview Diagram" width="500" style="display:block; margin: 10px auto;">

The robot's components are coordinated by the **Microcontroller Unit (MCU)**:

- **GPIO-controlled modules:** The buzzer, light modules, ultrasonic sensors, and MP3 module are controlled directly by the MCU using GPIO pins.  
- **Motor Control:** The MCU communicates with the Motor Control Board (MCB) via **UART** to control the robot's movement.  
- **Remote Telemetry:** Sensor data is sent to an ESP32 module over **UART**, allowing real-time monitoring on a PuTTY terminal.  
- **Peripheral Interfaces:**  
  - The **LCD screen** communicates with the MCU over **SPI**.  
  - The **Time-of-Flight (ToF) sensors** use **I2C** for distance measurements.

This setup enables coordinated navigation, sensor feedback, and real-time telemetry while keeping the hardware and software modular and manageable.  

# Detailed Breakdown
A detailed breakdown of the entire three-month development cycle is available on my [blog](https://hafeez.dev), including design choices, challenges, and insights from the project.


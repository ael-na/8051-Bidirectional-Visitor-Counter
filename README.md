# 8051-Based Bidirectional Visitor Counter

An 8051 microcontroller-based visitor monitoring system that tracks people entering and leaving a room using two IR sensors. The system displays entry count, exit count and current occupancy on a 16×2 LCD and automatically controls room lighting based on the number of occupants.

## Project Overview

The Bidirectional Visitor Counter is designed to monitor room occupancy without requiring manual counting. Two IR sensors are positioned at the entrance to detect the sequence in which a person crosses them.

Based on the detection sequence, the system determines whether a person is entering or leaving and updates the corresponding counters. The current occupancy is displayed on the LCD, while a relay-based switching circuit controls the room light.

## Key Features

- **Bidirectional Counting:** Detects both entry and exit using two IR sensors.
- **Real-Time Occupancy Monitoring:** Displays the number of people currently inside the room.
- **LCD Interface:** Shows total entries, total exits and current occupancy on a 16×2 LCD.
- **Automatic Lighting Control:** Switches the connected light ON when occupancy is greater than zero and OFF when the room becomes empty.
- **Microcontroller-Based Operation:** Uses an AT89C52 (8051 family) microcontroller.
- **Simulation and Hardware Demonstration:** Developed and simulated using Keil µVision and Proteus, with a physical demonstration.

## Hardware Components

| Component | Purpose |
|---|---|
| AT89C52 Microcontroller | Main processing and control unit |
| IR Sensor 1 | Detects the first stage of movement |
| IR Sensor 2 | Detects the second stage of movement |
| 16×2 LCD | Displays entry, exit and occupancy counts |
| 5V Relay | Controls the lighting circuit |
| BC547 Transistor | Drives the relay |
| 1N4007 Diode | Provides flyback protection for the relay coil |
| LEDs | Visual indication |
| Crystal Oscillator | Provides the microcontroller clock |
| Resistors and Capacitors | Supporting circuit components |
| 5V Power Supply | Powers the circuit |

## Software and Tools

- **Programming Language:** Embedded C
- **Microcontroller:** AT89C52
- **IDE:** Keil µVision
- **Simulation:** Proteus Design Suite
- **Firmware Format:** Intel HEX

## Working Principle

The system uses two IR sensors placed sequentially at the entrance.

1. **Entry Detection:** When Sensor 1 is activated before Sensor 2, the controller identifies an entering person. The total entry count and current occupancy are incremented.

2. **Exit Detection:** When Sensor 2 is activated before Sensor 1, the controller identifies an exiting person. The total exit count is incremented and current occupancy is decremented, provided that the occupancy is greater than zero.

3. **LCD Display:** The system continuously displays the total number of entries, exits and current occupants.

4. **Automatic Lighting:** When at least one person is inside, the relay is activated to switch ON the connected light. When occupancy reaches zero, the relay switches the light OFF.

5. **Sensor Reset:** The controller waits for both sensors to return to their inactive state before accepting the next counting sequence.

## Simulation Results

The circuit was designed and simulated using Proteus. The simulation demonstrates the operation of the bidirectional counting mechanism, LCD output and relay-based lighting control.

### Circuit Overview

![Proteus Circuit](proteus/screenshots/circuit_overview.png)

### Entry Detection

![Entry Detection](proteus/screenshots/entry_detection.png)

### Occupancy Display

![Occupancy Display](proteus/screenshots/occupancy_display.png)

## Physical Demonstration

The project was also demonstrated using the assembled hardware setup, showing visitor detection, LCD count updates and automatic lighting control.

[View Project Demonstration](demo/batch18_project.mp4)

## Repository Structure

```text
8051-Bidirectional-Visitor-Counter/
│
├── src/
│   └── visitor_counter.c
│
├── proteus/
│   ├── README.md
│   ├── Proteus project files
│   └── screenshots/
│       ├── README.md
│       ├── circuit_overview.png
│       ├── entry_detection.png
│       └── occupancy_display.png
│
├── firmware/
│   ├── README.md
│   └── visitor_counter.hex
│
├── demo/
│   ├── README.md
│   └── batch18_project.mp4
│
└── README.md
```

## Running the Simulation

1. Open the Proteus project using Proteus Design Suite.
2. Load the compiled `visitor_counter.hex` firmware into the AT89C52 microcontroller.
3. Run the simulation.
4. Activate the two IR sensors in sequence to simulate entry and exit.
5. Observe the updated counts on the LCD and the corresponding relay operation.

The embedded C source code is available in the `src/` directory, and the compiled HEX firmware is available in `firmware/`.

## Project Outcome

The project demonstrates the application of an 8051 microcontroller in an automated room occupancy monitoring system. It combines IR-based sensing, sequential logic, LCD interfacing and relay control to provide bidirectional visitor counting and automatic lighting functionality.

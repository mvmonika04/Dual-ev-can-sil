# Dual EV BMS–VCU CAN Communication Simulator (SIL)

## Overview

This project implements a dual-node Electric Vehicle (EV) communication simulator featuring a Battery Management System (BMS) and Vehicle Control Unit (VCU).

The two virtual STM32-based ECUs communicate through a shared virtual CAN bus configured in Renode.

The objective is to demonstrate automotive embedded firmware development, CAN communication, data serialization, and remote debugging without requiring physical hardware.

### BMS ECU (Transmitter)
- Generates battery telemetry data.
- Packs telemetry into an 8-byte CAN data frame.
- Includes pack voltage, maximum temperature, fault flags, and sequence counter.
- Transmits CAN frames through the shared virtual CAN bus.

### VCU ECU (Receiver)
- Receives CAN telemetry from the BMS.
- Unpacks and validates received data.
- Updates the latest telemetry structure stored in SRAM (`g_latest_bms`).
- Makes battery information available for vehicle-level processing.

---

## System Architecture

```text
       BMS ECU                         VCU ECU
   (STM32 Transmitter)             (STM32 Receiver)
          |                               ^
          |                               |
          |        Virtual CAN Bus        |
          +---------- canHub -------------+
                                          |
                                          |
                                    g_latest_bms
                                      (SRAM)
                                          |
                                          v
                                     GDB Debugger
                                     (Port 3333)
```

---

## CAN Communication Protocol

The project uses a custom 8-byte CAN payload for battery telemetry.

| Field | Description |
|---|---|
| Pack Voltage | Battery pack voltage |
| Maximum Temperature | Highest battery temperature |
| Fault Flags | Battery fault indicators |
| Sequence Counter | Message sequence tracking |

Compile-time validation using C++ `static_assert` helps verify protocol-related assumptions.

---

## Technology Stack

| Category | Technology |
|---|---|
| Programming Languages | Embedded C, C++ |
| Target Architecture | STM32F4 |
| Firmware Development | STM32CubeIDE |
| Compiler | ARM GCC Toolchain |
| Simulation | Renode 1.17.1 |
| Debugging | GDB Multiarch |
| Communication | CAN |
| Environment | WSL / Ubuntu |

---

## Repository Structure

```text
dual-ev-can/
│
├── bms_ecu/
│   ├── Inc/
│   └── Src/
│
├── vcu_ecu/
│   ├── Inc/
│   │   ├── can_protocol.hpp
│   │   └── app_can.cpp
│   └── Src/
│       └── main.c
│
├── scripts/
│   └── dual_ev.resc
│
├── docs/
│   ├── renode_monitor.png
│   └── gdb_verification.png
│
├── .gitignore
└── README.md
```

---

## Simulation and Debugging

Renode provides a virtual embedded environment containing two STM32 ECU nodes connected through a shared CAN hub.

### Verification
- Executes both ECU firmware applications in Renode.
- Establishes inter-ECU communication through the virtual CAN bus.
- Uses GDB Multiarch for remote debugging.
- Inspects `g_latest_bms` in SRAM through the GDB remote interface on port `3333`.

### Simulation Evidence

**Renode Monitor Output**

![Renode Monitor](docs/renode_monitor.png)

**GDB SRAM Verification**

![GDB Verification](docs/gdb_verification.png)

---

## Key Learning Outcomes

- Automotive inter-ECU communication.
- CAN frame construction and data serialization.
- Embedded C and C++ integration.
- STM32 firmware development.
- Software-in-the-Loop testing using Renode.
- Remote debugging and SRAM inspection using GDB.

---

## Future Enhancements

- CAN message timeout detection.
- Communication error handling.
- CRC and message integrity validation.
- BMS fault injection and VCU response testing.
- CAN bus load and communication reliability analysis.
- Integration of additional vehicle ECUs.

---

## Project Information

- **Project Type:** Software-in-the-Loop (SIL) Simulation
- **Domain:** Automotive Embedded Systems
- **Application:** EV BMS–VCU Communication
- **Hardware Dependency:** No physical ECU hardware required.

---

### Developed by Monika M V

*Embedded Systems | Automotive Firmware | Electric Vehicle Technology*

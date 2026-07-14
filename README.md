# FAC: Filament Automation Controller

## Overview
**FAC (Filament Automation Controller)** is an enterprise-grade control system designed for high-performance 4-to-1 filament changing hardware. Built on an Object-Oriented architecture, FAC provides reliable, intelligent, and scalable management of multi-material printing workflows.

FAC integrates advanced load sensing, automated calibration, and real-time telemetry to ensure seamless filament transitions and proactive error management.

## Key Features
*   **Intelligent Motor Control**: Leverages TMC2209 driver capabilities for StallGuard/CoolStep, providing real-time load feedback for block detection and automated recovery.
*   **Precision Workflow**: Accurate, configurable distance management for transitions between the switcher, filament sensors, and the extruder.
*   **Enterprise Architecture**: A modular, decoupled design (HAL, Service Layer, API) that ensures long-term maintainability and codebase extensibility.
*   **Calibration Wizard**: Automated routines to minimize manual setup and maximize operational precision.
*   **Predictive Maintenance**: Telemetry-driven logging of motor load values to identify Bowden tube degradation before failures occur.
*   **Virtual Inventory**: Comprehensive tracking of filament usage per spool to alert users before exhaustion.

## Architecture
FAC is built using the following core modules:
1.  **Hardware Abstraction Layer (HAL)**: Direct interface for hardware components (TMC2209, GPIO sensors).
2.  **Controller Service**: The core business logic and state machine (Loading/Unloading/Switching).
3.  **Communication & Persistence**: REST/WebSocket API and JSON-based configuration management.

## Technical Specifications
*   **Microcontroller**: ESP32-C3-Zero
*   **Driver Interface**: TMC2209 (Serial configuration)
*   **Connectivity**: Local Wi-Fi Network
*   **Configuration**: Persistent JSON filesystem

---

## English Version

# FAC: Filament Automation Controller

## Overview
**FAC (Filament Automation Controller)** is an enterprise-grade control system designed for high-performance 4-to-1 filament changing hardware. Built on an Object-Oriented architecture, FAC provides reliable, intelligent, and scalable management of multi-material printing workflows.

FAC integrates advanced load sensing, automated calibration, and real-time telemetry to ensure seamless filament transitions and proactive error management.

## Key Features
*   **Intelligent Motor Control**: Leverages TMC2209 driver capabilities for StallGuard/CoolStep, providing real-time load feedback for block detection and automated recovery.
*   **Precision Workflow**: Accurate, configurable distance management for transitions between the switcher, filament sensors, and the extruder.
*   **Enterprise Architecture**: A modular, decoupled design (HAL, Service Layer, API) that ensures long-term maintainability and codebase extensibility.
*   **Calibration Wizard**: Automated routines to minimize manual setup and maximize operational precision.
*   **Predictive Maintenance**: Telemetry-driven logging of motor load values to identify Bowden tube degradation before failures occur.
*   **Virtual Inventory**: Comprehensive tracking of filament usage per spool to alert users before exhaustion.

## Architecture
FAC is built using the following core modules:
1.  **Hardware Abstraction Layer (HAL)**: Direct interface for hardware components (TMC2209, GPIO sensors).
2.  **Controller Service**: The core business logic and state machine (Loading/Unloading/Switching).
3.  **Communication & Persistence**: REST/WebSocket API and JSON-based configuration management.

## Technical Specifications
*   **Microcontroller**: ESP32-C3-Zero
*   **Driver Interface**: TMC2209 (Serial configuration)
*   **Connectivity**: Local Wi-Fi Network
*   **Configuration**: Persistent JSON filesystem

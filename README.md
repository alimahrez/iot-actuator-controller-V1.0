# IoT Actuator Controller V1.0

> Industrial-grade 8-channel Wi-Fi MQTT actuator controller powered by
> **ESP-WROOM-32**.

<p align="center">
    <img src="assets/03_cover.png" width="900">
</p>

------------------------------------------------------------------------

## Table of Contents

-   Overview
-   Features
-   Applications
-   Block Diagram
-   Hardware Layout
-   Firmware Architecture
-   Demo

------------------------------------------------------------------------

## Overview

IoT Actuator Controller is an IoT-enabled 8-channel actuator designed
for industrial Iot, The device is powered by an ESP-WROOM-32 module and
operates over 2.4 GHz Wi-Fi, enabling seamless integration with IoT
platforms and direct communication through MQTT. The board provides 8
independent output channels, each driven through an electronic switching
stage with protection and isolation to ensure reliable operation in
industrial and smart building environments.

A dedicated channel control interface manages signal routing to each
actuator output. In addition, the design supports sensor connectivity,
allowing the device to function not only as an actuator but also as an
intelligent data and control node. The power input section is built with
a regulated DC supply stage and protection circuitry to guarantee stable
operation and safeguard against voltage surges and transients. Visual
status LEDs provide clear indication of device operating states, Wi-Fi
connectivity, and MQTT communication status.

------------------------------------------------------------------------

## Features

-   esp-WROOM-32 With Xtensa dual-core 32-bit LX6 (up to 240 MHz)
-   WiFi IEEE 802.11 b/g/n (2.4 GHz)
-   8 independent relay channels
-   5 V DC nominal
-   All relay COM terminals grouped for shared supply
-   Screw terminal connectors
-   Digital Temp. & Humidity sensor
-   Multi-color LED for device state indication
-   Stable, industrial-oriented PCB layout
-   Proper separation between control and power domains
-   Full support for MQTT protocol

------------------------------------------------------------------------

## Applications

### Primary Applications

-   Smart Home/Building Automation
-   Lighting control
-   Access control systems

### IoT Platforms Integration

-   Cloud IoT ecosystems
-   Local MQTT servers

### Industrial Automation

-   Machine control
-   Panel integration
-   Process switching

### Energy & Utilities Control

-   Load switching and scheduling
-   Power management systems

------------------------------------------------------------------------

## Block Diagram

<p align="center">
    <img src="assets/01_block_digram.png" width="900">
</p>

## Hardware Layout

<p align="center">
    <img src="assets/02_layout.png" width="900">
</p>

|   #    | Port / Section                              | Description                                                                                                                          | Notes                                                          |
| :----: | ------------------------------------------- | ------------------------------------------------------------------------------------------------------------------------------------ | -------------------------------------------------------------- |
| **1**  | **ESP32 Mini White Board Module**           | The primary processing and communication unit responsible for **Wi-Fi**, **MQTT communication**, and overall system control.         | Based on **ESP-WROOM-32**.                                     |
| **2**  | **Connection & Status Indicators**          | Status LEDs indicating power state, connectivity status, and operating conditions.                                                   | Useful for quick diagnostics.                                  |
| **3**  | **Power Switch**                            | Main ON/OFF switch controlling the device power input.                                                                               | Controls complete system power.                                |
| **4**  | **Power Input (+5V DC)**                    | Main DC power input supplying the entire device.                                                                                     | Operates at **+5V DC**.                                        |
| **5**  | **Common Output Supply Terminal (COM)**     | Shared supply terminal providing a common power source to all relay channels.                                                        | Simplifies wiring and load supply.                             |
| **6**  | **Relay Output Terminal Block (OUT1–OUT8)** | Output terminals for the **8 relay channels**. Each channel provides **A/B contacts** for external loads.                            | Used for connecting external loads.                            |
| **7**  | **Power Relay – DC5V 8A (8-Pin)**           | DC 5V coil relay module with **8-pin** configuration.                                                                                | Dual changeover contacts rated up to **8A** switching current. |
| **8**  | **Relay Channel Indicators (CH1–CH8)**      | Dedicated LED indicator for each relay channel showing **ON/OFF** status.                                                            | Provides visual monitoring of relay operation.                 |
| **9**  | **Mode / Configuration Interface**          | Hardware interface dedicated for configuration and setup mode access.                                                                | Hardware available; firmware feature under development.        |
| **10** | **Sensor Interface (TEMP, LDR, DOOR)**      | Interface for external sensors including **Temperature/Humidity**, **Light (LDR)**, and **Door magnetic sensor** via JST connectors. | Supports sensor monitoring and MQTT data publishing.           |

------------------------------------------------------------------------

## Firmware Architecture

> \[!NOTE\] Detailed firmware documentation is available in **[Firmware
> Documentation](firmware/README.md)**.

------------------------------------------------------------------------

## Demo

<p align="center">
    <img src="assets/demo_02.GIF" width="900">
</p>

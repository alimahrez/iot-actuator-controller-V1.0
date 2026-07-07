# LoLWB Firmware

> Firmware for the **LoLWB (Local over LAN WiFi & Broker)** Smart Relay
> Controller.

------------------------------------------------------------------------

------------------------------------------------------------------------

## Overview

------------------------------------------------------------------------

## Table of Contents

-   Overview
-   Quick Start
-   Firmware Architecture
-   ESP32 SoC (Hardware Layer)
-   ESP-IDF Drivers Layer
-   FreeRTOS Layer
-   Hardware Abstraction Layer (HAL)
-   Middleware Layer
-   Core Custom Modules
-   LoLWB Application Layer
-   Application Lifecycle
-   App Main Entry Point
-   Task Architecture Diagram
-   Events
-   Tasks Overview
-   Wi-Fi Connection Task
-   Internet Check Task
-   MQTT Task
-   Sensor Pub Task

------------------------------------------------------------------------

# Quick Start

This firmware is developed using **ESP-IDF** for ESP32 and provides
industrial-grade relay control over MQTT while supporting local and
cloud deployment.

### Main Features

-   ESP32 / ESP-IDF
-   Wi-Fi Connectivity
-   MQTT Communication
-   Static IP Support
-   Relay Control
-   DHT22 Sensor Publishing
-   RGB Status Indicator
-   NVS Persistent Storage
-   FreeRTOS Multi-tasking

## Build

``` bash
idf.py build
```

## Flash

``` bash
idf.py -p /dev/ttyUSB0 flash
```

## Monitor

``` bash
idf.py monitor
```

# Firmware Architecture

The LoLWB firmware follows a **layered architecture** designed to
improve modularity, maintainability, and scalability. Each layer has a
clearly defined responsibility, allowing the application logic to remain
independent of the underlying hardware implementation.

<p align="center">
    <img src="../assets/04_firmware_arch.png" width="400">
</p>

The architecture illustrates how the application, middleware, operating
system, and hardware interact to provide the following core
functionalities:

-   Wi-Fi connectivity
-   MQTT communication
-   Relay control
-   RGB status indication
-   Temperature and humidity monitoring

------------------------------------------------------------------------

## ESP32 SoC (Hardware Layer)

The **ESP32 System-on-Chip (SoC)** forms the foundation of the firmware
stack. It represents the physical hardware platform on which the entire
application is executed.

### Hardware Components

The hardware layer provides access to the following resources:

-   ESP32 microcontroller
-   Dual-core CPU
-   Integrated 2.4 GHz Wi-Fi radio
-   Internal Flash memory
-   Internal RAM
-   Hardware peripherals
    -   GPIO
    -   UART
    -   Timers
    -   PWM
    -   SPI
    -   I²C
    -   ADC (when required)

All higher software layers rely on the capabilities provided by the
ESP32 hardware platform.

## ESP-IDF Drivers Layer

The **ESP-IDF Drivers Layer** provides low-level hardware drivers that
directly interface with the ESP32 peripherals and hardware registers.
These drivers expose standardized APIs that allow upper software layers
to interact with the hardware without manipulating registers directly.

Typical drivers used in the LoLWB firmware include:

-   **GPIO Driver** -- Controls digital input/output peripherals such as
    relays, LEDs, and buttons.
-   **UART Driver** -- Provides serial communication for debugging,
    logging, and firmware flashing.
-   **Optional Drivers**
    -   I²C
    -   SPI
    -   ADC

The availability of optional drivers depends on the hardware
configuration and future feature requirements.

------------------------------------------------------------------------

## FreeRTOS Layer

The **FreeRTOS Layer** is the real-time operating system (RTOS)
responsible for task scheduling and system resource management.

It enables the firmware to execute multiple operations concurrently
while maintaining deterministic behavior.

### Responsibilities

-   Task and thread management
-   Scheduler
-   Event Groups
-   Queues
-   Synchronization primitives
-   Software Timers

Using FreeRTOS allows the firmware to run several independent services
simultaneously, including:

-   Wi-Fi management
-   MQTT communication
-   Sensor acquisition
-   Relay control
-   Status indication

This modular task-based architecture improves responsiveness, simplifies
maintenance, and enhances system scalability.

------------------------------------------------------------------------

## Hardware Abstraction Layer (HAL)

The **Hardware Abstraction Layer (HAL)** isolates the application logic
from hardware-specific implementations.

Instead of accessing hardware registers directly, higher software layers
communicate with standardized HAL APIs.

### Benefits

-   Hardware-independent application code
-   Easier maintenance
-   Improved portability
-   Simplified hardware migration
-   Cleaner software architecture

This abstraction allows future hardware revisions with minimal impact on
the application layer.

------------------------------------------------------------------------

## Middleware Layer

The **Middleware Layer** provides networking services and protocol
implementations required by the application.

Typical middleware components include:

-   Wi-Fi Stack
-   TCP/IP Stack
-   BLE Stack *(optional)*

### Responsibilities

-   Network initialization
-   IP address management
-   Internet connectivity
-   Transport protocol support
-   Network communication services

This layer provides the communication infrastructure required for MQTT
messaging and cloud connectivity.

------------------------------------------------------------------------

## Core Custom Modules

The LoLWB firmware is built around a collection of modular components,
each responsible for a specific subsystem.

  -----------------------------------------------------------------------
  Module                              Purpose
  ----------------------------------- -----------------------------------
  **MQTT**                            Manages broker connectivity,
                                      publishes telemetry, and processes
                                      incoming control commands.

  **NVS_DATA**                        Stores and restores persistent
                                      configuration from non-volatile
                                      flash memory.

  **RGB**                             Controls the RGB status indicator
                                      to reflect the current device
                                      state.

  **WIFI**                            Handles Wi-Fi initialization,
                                      connection management, and
                                      automatic reconnection.

  **RELAY**                           Controls individual relays as well
                                      as grouped relay operations.

  **JSON**                            Parses and validates MQTT JSON
                                      payloads.

  **DHT22**                           Reads temperature and humidity
                                      sensor data.
  -----------------------------------------------------------------------

The modular architecture allows each component to be developed, tested,
and maintained independently.

------------------------------------------------------------------------

## LoLWB Application Layer

The **Application Layer** is the highest layer of the firmware
architecture and coordinates the entire system.

It initializes all software modules and orchestrates communication
between the underlying layers.

### Main Responsibilities

-   Initialize hardware and firmware modules
-   Establish Wi-Fi connectivity
-   Validate Internet availability
-   Initialize MQTT communication
-   Subscribe to MQTT control topics
-   Execute received control commands
-   Publish sensor telemetry periodically
-   Update RGB status indicators
-   Control relay outputs
-   Manage application tasks using FreeRTOS

> **Design Philosophy**
>
> The application layer contains only the system orchestration logic.
> Hardware access, networking, storage, and peripheral control are
> delegated to lower layers, resulting in a clean, modular, and
> maintainable firmware architecture.

## Application Lifecycle

<p align="center">
    <img src="../assets/05_app_lifecycle.png"  width="600">
</p>

## App main entry point (Main app Function Call)

<p align="center">
    <img src="../assets/06_app_main_enty_pint.png"  width="600">
</p>


## Task Architecture Diagram

<p align="center">
    <img src="../assets/07_task_arch.png" width="600">
</p>

## Events

The LoLWB firmware uses **FreeRTOS Event Groups** to synchronize tasks
and coordinate the system startup sequence.

Instead of continuously polling for system states, tasks wait for
specific event bits to be set. This event-driven approach reduces CPU
usage, eliminates unnecessary polling, and ensures that each task starts
only when its required dependencies are satisfied.

------------------------------------------------------------------------

## Event Group Declaration

``` c
static EventGroupHandle_t app_event_group;
```

------------------------------------------------------------------------

## Event Bits

``` c
#define WIFI_CONNECTED_BIT    BIT0
#define INTERNET_OK_BIT       BIT1
#define MQTT_CONNECTED_BIT    BIT2
```

  -----------------------------------------------------------------------
  Event Bit                        Description
  -------------------------------- --------------------------------------
  **WIFI_CONNECTED_BIT**           Set when the ESP32 successfully
                                   connects to a Wi-Fi network and
                                   obtains a valid IP address.

  **INTERNET_OK_BIT**              Indicates that Internet connectivity
                                   has been verified successfully.

  **MQTT_CONNECTED_BIT**           Indicates that a successful connection
                                   to the MQTT broker has been
                                   established.
  -----------------------------------------------------------------------

------------------------------------------------------------------------

## Event-Driven Synchronization

Each firmware task waits for the required event before continuing its
execution.

For example, the Internet validation task will not start until the Wi-Fi
connection has been established.

``` c
xEventGroupWaitBits(
    app_event_group,
    WIFI_CONNECTED_BIT,
    false,
    true,
    portMAX_DELAY
);
```

The `WIFI_CONNECTED_BIT` is set by the `wifi_event_handler()` after the
ESP32 successfully connects to the configured Wi-Fi network and receives
a valid IP address.

As a result:

-   Internet validation starts only after Wi-Fi is available.
-   MQTT initialization starts only after Internet connectivity is
    confirmed.
-   Sensor publishing begins only after the MQTT connection is
    established.

This dependency chain guarantees a deterministic and predictable startup
sequence.

> **Design Philosophy**
>
> Using FreeRTOS Event Groups provides efficient task synchronization,
> minimizes CPU overhead, avoids race conditions, and ensures that each
> subsystem is initialized only when all required prerequisites have
> been satisfied.

------------------------------------------------------------------------

# Tasks Overview

The firmware is divided into independent FreeRTOS tasks, where each task
is responsible for a single subsystem.

  --------------------------------------------------------------------------------------
  Task                       Responsibility                   Description
  -------------------------- -------------------------------- --------------------------
  **wifi_connection_task**   Wi-Fi Initialization             Restores Wi-Fi credentials
                                                              from NVS, configures the
                                                              static IP, initializes the
                                                              Wi-Fi driver, connects to
                                                              the network, and registers
                                                              Wi-Fi/IP event handlers.

  **internet_check_task**    Internet Validation              Verifies Internet
                                                              availability when
                                                              operating in Global MQTT
                                                              mode.

  **mqtt_task**              MQTT Bootstrap                   Restores MQTT
                                                              configuration from NVS,
                                                              initializes the MQTT
                                                              client, and establishes
                                                              the broker connection.

  **sensor_pub_task**        Sensor Telemetry                 Periodically reads the
                                                              DHT22 sensor and publishes
                                                              temperature and humidity
                                                              values through MQTT.
  --------------------------------------------------------------------------------------

## Tasks Overview

The firmware is organized into multiple FreeRTOS tasks, where each task
is responsible for a dedicated subsystem. This modular design improves
maintainability, simplifies debugging, and enables concurrent execution.

  -----------------------------------------------------------------------------------
  Task                       Function                 Description
  -------------------------- ------------------------ -------------------------------
  **wifi_connection_task**   Wi-Fi Initialization     Loads Wi-Fi credentials from
                                                      NVS, configures the static IP
                                                      (if enabled), initializes the
                                                      Wi-Fi driver, connects to the
                                                      configured access point, and
                                                      registers Wi-Fi/IP event
                                                      handlers.

  **internet_check_task**    Internet Validation      Verifies Internet connectivity
                                                      when the device is operating in
                                                      **Global MQTT Mode** before
                                                      allowing cloud communication.

  **mqtt_task**              MQTT Bootstrap           Restores MQTT configuration
                                                      parameters from NVS,
                                                      initializes the MQTT client,
                                                      and establishes a connection
                                                      with the configured broker.

  **sensor_pub_task**        Telemetry Publishing     Periodically reads sensor data
                                                      (temperature and humidity) and
                                                      publishes telemetry messages to
                                                      the configured MQTT topics.
  -----------------------------------------------------------------------------------

## WIFI Connection Task

<p align="center">
    <img src="../assets/08_wifi_connection_task.png" width="700">
</p>

## Internet Check Task

<p align="center">
    <img src="../assets/09_internet_check_task.png" width="400">
</p>


## MQTT Task

<p align="center">
    <img src="../assets/10_mqtt_task.png" width="600">
</p>

## Sensor Pub Task

<p align="center">
    <img src="../assets/11_sensor_pub_task.png" width="400">
</p>
# Sensor Data Interface Design

## Problem Statement
Design and implement firmware for **MCU 1** to efficiently handle and transmit data from multiple sensors to **MCU 2**. The system must adhere to specific constraints and optimize performance.

### System Overview
- **MCU 1** collects data from multiple sensors, which can connect or disconnect dynamically.
- Maximum number of sensors connected at a time can be **10 Nos**;
- Sensor data is sent at varying intervals (**5 ms to 1000 ms**) and sizes (**2 to 6 bytes**).
- **MCU 1** transmits the collected data to **MCU 2** over a wireless communication protocol with the following constraints:
  - **Packet Size Limit**: Maximum 200 bytes per packet.
  - **Transmission Interval**: Minimum delay of 10 ms between consecutive transmissions.

![System Diagram](system_diagram.png)

### Requirements
1. Receive sensor data through callback functions.
2. Store the sensor data and prepare packets for transmission.
3. Transmit data to **MCU 2** using a given function.
4. Ensure:
   - Data includes sensor identification and timestamp.
   - Optimized latency and throughput.
   - Minimal power consumption and memory usage.

---

## Assumptions
- Sensor data is provided via a callback function (`sensor_data_callback`) that you do not need to implement.
- A function for sending data to **MCU 2** (`send_data_to_mcu2`) is provided and does not need implementation.

---

## Provided Header Files

- `sensor_interface.h`
- `communication_interface.h`

---

## Task
- Implement firmware to:
  - Receive data through `sensor_data_callback`.
  - Store and process the data.
  - Transmit the processed data to **MCU 2** using `send_data_to_mcu2`.
- Satisfy all given constraints and optimize performance metrics:
  - Minimize latency and power consumption.
  - Maximize throughput.
  - Minimize memory usage.

---

## Deliverables
- Complete firmware implementation for **MCU 1**. 
- Ensure the solution adheres to the problem statement and utilizes the provided header files.

--- 

## Note:
If you proceed to the technical interview stage, this problem will be discussed for 3-4 minutes to understand your approach and thought process in solving it.

--- 

Feel free to reach out for clarifications if needed. Happy coding! 🎉

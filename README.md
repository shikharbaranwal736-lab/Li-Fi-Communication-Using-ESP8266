# Li-Fi Communication System Using ESP8266

## Project Overview

This project implements a low-cost Li-Fi communication system
using On-Off Keying (OOK) modulation. It investigates the
effect of transmission distance and ambient light on the
received optical signal and bit error rate (BER).

## Hardware Components

- ESP8266 NodeMCU
- BPW34 photodiode
- White LED
- BC547 transistor
- LDR
- Resistors

## Software and Technologies

- Arduino IDE
- Embedded C/C++
- HTML and JavaScript
- Wi-Fi Web Server
- On-Off Keying (OOK)

## Features

- Optical data transmission using an LED
- Photodiode-based signal reception
- Real-time bit error rate calculation
- Ambient light monitoring
- Mobile-based live monitoring dashboard

## Hardware Connections

| Component | NodeMCU Pin |
|---|---|
| LED Transmitter | D5 |
| BPW34 Receiver | A0 |
| LDR Sensor | D2 |

## System Architecture

The NodeMCU transmits binary data by switching an LED.
The BPW34 photodiode detects the optical signal, and the
received data is compared with the transmitted data to
calculate BER.

The NodeMCU hosts a local Wi-Fi dashboard for monitoring.

## Project Files

- Arduino source code
- Project report
- Hardware setup
- Dashboard screenshots
- Experimental results

## Project Report

[View Project Report](LI-FI_Project_Report.pdf)

## Author

Shikhar Baranwal

B.Tech Electronics and Communication Engineering
## Hardware Setup

![Hardware Setup](Results/Hardware_Setup.jpeg)

## Connection Diagram

![Connection Diagram](Results/connection%20diagram.png)

## Internal Hardware Connections

![Internal Connections](Results/internal%20connection.jpeg)

## Live Monitoring Dashboard

### Dashboard View 1

![Dashboard 1](Results/dashboard%201.jpeg)

### Dashboard View 2

![Dashboard 2](Results/dashboard%202.jpeg)

### Dashboard View 3

![Dashboard 3](Results/dashboard%203.jpeg)

## Project Report

[View Complete Li-Fi Project Report](LI-FI_Project_Report.pdf)

## Source Code

[View Arduino Source Code](LiFi_OOK/)

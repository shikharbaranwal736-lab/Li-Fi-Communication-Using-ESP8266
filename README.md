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

# RTCom — Real-Time UDP/TCP Communication Middleware for Embedded Systems

## Overview
RTCom is a C++17 project demonstrating low-level networking and middleware design for embedded systems.
It simulates sensor nodes (clients) that transmit readings to a central server via UDP (unreliable, low-latency)
or TCP (reliable). The server validates packets, logs them, and acknowledges TCP sends.

This project maps directly to Embedded Software Developer responsibilities:
- C++ / Linux development
- Networking (L2/L3) — TCP/UDP sockets
- Middleware & application layer design
- Multithreading and synchronization
- Logging, validation and real-time-friendly design

## Features
- Binary packet format: seq, sensor_id, timestamp, float value, checksum
- UDP client: fire-and-forget sensor data
- TCP client: reliable send with ACK/NACK
- Server with UDP listener + TCP acceptor + worker threads
- Checksum verification and logging
- Clean separation of protocol & transport

## Build
```bash
sudo apt update
sudo apt install build-essential cmake
mkdir build && cd build
cmake ..
make

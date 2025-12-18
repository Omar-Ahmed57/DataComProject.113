# Secure Communication System Simulation (C Socket Programming)

A robust simulation of a client-server-receiver network architecture implemented in C using Winsock API. This project demonstrates data transmission, error detection algorithms, and man-in-the-middle data corruption simulation with a real-time console UI.

## 🚀 Features

* **Three-Node Architecture:**
    * **Sender (Client 1):** Encrypts and sends messages.
    * **Server (Router/MITM):** Intercepts packets, visualizes binary data, and simulates data corruption (Bit Flipping).
    * **Receiver (Client 2):** Receives packets, recalculates hashes, and validates data integrity.

* **Error Detection Algorithms:**
    1.  **Parity Bit:** Simple error detection (Implemented with Random Corruption Mode).
    2.  **CRC-16:** Robust cyclic redundancy check (Implemented with "Always Error" Mode for demo).
    3.  **Checksum:** Mathematical sum check (Implemented as "Always Safe" Mode).

* **Interactive Console UI:**
    * Color-coded terminals for each node (Green, Purple, Blue).
    * Real-time binary analysis of data traffic.
    * Visual alerts for data corruption and verification status.

## 🛠️ Installation & Compilation

### Prerequisites
* Windows OS (Required for `winsock2`).
* GCC Compiler (MinGW).

### Build Commands
Run the following commands in your terminal to compile the source code:

## 🚀 How to Run

Ensure all .exe files are in the same folder.

Double-click the run_system.bat script.

Three windows will launch automatically.

Go to the Sender (Green Window) and start sending messages!

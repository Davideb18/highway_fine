# Highway Tutor System 🚀

![C++](https://img.shields.io/badge/Language-C++11-blue.svg)
![Build](https://img.shields.io/badge/Build-CMake-green.svg)
![Optimization](https://img.shields.io/badge/Optimization-Extreme-red.svg)
![Status](https://img.shields.io/badge/Score-Top%20Class-gold.svg)

**A high-performance simulation and monitoring system for highway traffic control.**

This project implements a sophisticated simulation engine and a "Tutor" monitoring system capable of handling **extreme workloads**. It was developed as a final project for the "Laboratorio di Programmazione" course, achieving the **maximum possible score** (top 3 groups out of the entire class).

---

## 🔥 Key Performance Metrics

Engineered for raw speed and efficiency, this system handles **massive datasets** effortlessly.

- **Scale**: Simulates and processes **1,000,000+ vehicles** in a single run.
- **Throughput**: Processes **~3,000,000 gate passages** instantly.
- **Optimizations**:
  - **O(1) Access**: Constant-time data access patterns using `std::vector` and direct indexing.
  - **Zero-Copy I/O**: Custom I/O handling with disabled synchronization (`std::ios::sync_with_stdio(false)`) for blazing fast file parsing.
  - **Memory Management**: Pre-allocated memory blocks (`reserve`) to eliminate reallocation overhead during runtime.
  - **Compiler Tuning**: Built with `-O3` and `-march=native` for processor-specific instruction set exploitation.

> _"The system generates 1 million vehicle trajectories and processes their fines in mere seconds."_

---

## 🛠 Project Structure

The project is divided into two main components:

### 1. The Simulator (`test_simulatore`)

A powerful engine that generates realistic traffic data.

- **Traffic Generation**: Creates millions of vehicles with unique license plates, departure times, and speed profiles.
- **Physics Engine**: Calculates precise passage times at various highway gates based on variable speed profiles.
- **Output**: Generates `Runs.txt` (vehicle manifests) and `Passages.txt` (gate transit logs).

### 2. The Tutor (`test_tutor`)

An analysis tool that processes the generated data to detect speed limit violations.

- **Data Ingestion**: Rapidly parses millions of lines of transit data.
- **Analysis Logic**: Tracks vehicles across gates, calculates average speeds between segments, and flags violations (>130 km/h).
- **Interactive Shell**: specific commands to control time (`set_time`), analyze statistics (`stats`), and reset the system.

---

## 💻 Tech Stack

- **Language**: C++11 (Strict Standard)
- **Build System**: CMake (Modular Architecture)
- **Core Concepts**: OOP, Polymorphism, Exception Handling, STL (Vectors, Maps, Sets), File I/O.

---

## 🚀 Getting Started

### Prerequisites

- C++ Compiler (Clang/GCC)
- CMake (Version 3.10+)

### Build & Run

```bash
# 1. Clone and Navigate
git clone <repository-url>
cd HighwayTutor/build

# 2. Build with Optimizations
cmake ..
make

# 3. run the Simulator (Generates Data)
./test_simulatore
# Output: Generating 1,000,000 vehicles... Done.

# 4. run the Tutor (Analyze Data)
./test_tutor
```

### Example Usage (Tutor Shell)

```text
---- SISTEMA TUTOR ----
> set_time 5000m
> stats

----------  STATISTICS  -----------
GATE: 1
number of vehicles = 967    average per minute = 0.967
...
AVERAGE TRAFFIC SPEED = 132.582km/h
NUMBER OF FINED VEHICLES: 7786
-----------------------------------
```

---

## 👨‍💻 Authors

- **Davide Berno** - _Lead Developer & Optimization Specialist_
- Marco Marzari
- Giovanni Bordignon

---

_This project is a showcase of high-performance C++ programming, demonstrating how standard library tools can be pushed to handle industrial-scale data processing._

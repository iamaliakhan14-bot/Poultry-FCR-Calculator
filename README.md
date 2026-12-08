# Poultry-FCR-Calculator
C++ Poultry Feed Conversion Ratio Calculator
# Poultry Feed Conversion Ratio (FCR) Calculator

## Project Overview

The Poultry Feed Conversion Ratio (FCR) Calculator is a C++ console-based application designed to help monitor feed efficiency in poultry farming.

It calculates how efficiently poultry birds convert the feed they consume into live body weight. It also considers bird mortality to provide a more realistic feed conversion ratio.

## Real-World Problem

Poultry farmers need to monitor feed consumption, bird weight and mortality to understand farm performance. Managing these calculations manually can be time-consuming and may lead to mistakes.

This application makes the process easier by calculating FCR, managing poultry batches and generating a detailed farm performance report.

## Main Features

1. **FCR Calculation:** Calculates the Feed Conversion Ratio for individual poultry batches.
2. **Batch Management:** Allows users to add new poultry batches and manage their information.
3. **Mortality Impact Simulation:** Shows how bird mortality affects the FCR of a selected batch.
4. **Farm Performance Report:** Displays batch-wise and overall farm performance, including feed consumption, live weight, FCR and mortality rate.
5. **Efficiency Comparison:** Compares the calculated FCR with a standard benchmark of 1.65 and displays whether performance is better, worse or on target.
6. **Sample Data:** Provides sample poultry batches for testing.
7. **Input Validation:** Checks invalid values and handles errors using exception handling.

## Formula Used

**Feed Conversion Ratio (FCR):**

FCR = Total Feed Consumed (kg) / Total Live Weight (kg)

The program also calculates an adjusted FCR by considering the number of surviving birds after mortality.

A lower FCR generally indicates better feed efficiency.

## OOP Concepts Implemented

- Classes and Objects
- Structures
- Constructors
- Function Overloading
- Inheritance
- Constant Data Members and Member Functions
- Static Data Members
- Exception Handling

## Technologies Used

- Programming Language: C++
- Standard Library: C++ STL
- Interface: Console-based application

## How to Run

1. Install a C++ compiler such as GCC.
2. Download or clone this repository.
3. Open the project folder in a terminal.
4. Compile the source file:

```bash
g++ -std=c++17 poultry_fcr_no_comments.cpp -o poultry.exe
```

5. Run the application on Windows:

```bash
.\poultry.exe
```

## Application Menu

The program provides these options:

1. Print FCR Report
2. Add New Batch
3. Simulate Mortality Impact on a Batch
4. Reload Sample Data
5. Run Exception Validation Tests
6. Exit

## Project Type

Individual Academic Project

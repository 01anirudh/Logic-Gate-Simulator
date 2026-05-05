# Logic Gate Simulator

A C++17 command-line simulator for combinational digital circuits. Designed to
mimic core concepts used in EDA (Electronic Design Automation) tools — the
foundation of products built by companies like Cadence, Synopsys, and Mentor.

---

## Features

| Feature | Description |
|---|---|
| **Gate Types** | AND, OR, NOT, NAND, NOR, XOR, XNOR, BUF |
| **Netlist Parser** | Read circuits from plain-text `.netlist` files |
| **Topological Evaluation** | Kahn's algorithm ensures correct gate ordering |
| **Timing Analysis** | Propagation-delay tracking and critical path report |
| **Truth Table Generation** | Auto-enumerates all input combinations |
| **Interactive Menu** | 4 built-in demo circuits + load your own |

---

## Built-in Demo Circuits

1. **1-bit Full Adder** — XOR/AND/OR, 3 inputs, 2 outputs (Sum, Carry)
2. **2-to-1 Multiplexer** — Select between two data lines
3. **2-bit Equality Comparator** — XNOR-based bit comparison
4. **4-bit AND Bus** — Parallel bitwise AND

---

## Netlist Format

```
# Comments start with #

INPUT  wire_name
OUTPUT wire_name

# GATE  name  type  [delay_ps]  output  input1  [input2 ...]
GATE g1 AND  40  Y  A  B
GATE g2 NOT  20  nA A
```

### Example — Half Adder

```
INPUT  A
INPUT  B
OUTPUT Sum
OUTPUT Carry

GATE xor1  XOR  50  Sum    A  B
GATE and1  AND  40  Carry  A  B
```

---

## Build & Run

### With g++
```bash
g++ -std=c++17 -Wall -O2 -Iinclude \
    src/gate.cpp src/circuit.cpp src/parser.cpp src/main.cpp \
    -o simulator

./simulator                        # interactive menu
./simulator netlists/half_adder.netlist   # direct file mode
```

### With CMake
```bash
mkdir build && cd build
cmake .. -DCMAKE_BUILD_TYPE=Release
make -j$(nproc)
./simulator
```

---

## Architecture

```
include/
  gate.h       — Gate struct, GateType enum, evaluateGate()
  circuit.h    — Circuit class (simulate, truth table, timing)
  parser.h     — NetlistParser class

src/
  gate.cpp     — Gate evaluation logic for all 8 gate types
  circuit.cpp  — Topological sort (Kahn's), simulation engine,
                 timing propagation, truth table generation
  parser.cpp   — Line-by-line netlist parser
  main.cpp     — Interactive CLI with 4 built-in demos

netlists/
  half_adder.netlist
  xor_from_nand.netlist   — XOR built from 4 NAND gates
```

---

## Key C++ Concepts Used

- **OOP** — `Circuit`, `Gate`, `NetlistParser` classes with clear separation of concerns
- **STL** — `unordered_map`, `vector`, `string`, `stringstream`
- **Graph Algorithms** — Kahn's topological sort for dependency resolution
- **Exception Handling** — Custom error messages for cycle detection, missing wires
- **File I/O** — `ifstream` + stream parsing
- **Templates / Lambdas** — Used in gate evaluation and wire lookup

---

## Sample Output

```
=== Circuit Summary ===
  Gates          : 10
  Primary Inputs : A B Cin
  Primary Outputs: Sum Cout

--- Truth Table ---
       A     B   Cin |   Sum  Cout
  --------------------------------
       0     0     0 |     0     0
       0     0     1 |     1     0
       0     1     0 |     1     0
       0     1     1 |     0     1
       1     0     0 |     1     0
       1     0     1 |     0     1
       1     1     0 |     0     1
       1     1     1 |     1     1

--- Timing Report ---
  Output Sum    arrival = 100 ps
  Output Cout   arrival = 125 ps
  Critical Path : 125 ps (at output Cout)
```

---

## What This Simulates (EDA Context)

Real EDA tools like Cadence Virtuoso and Genus perform the same core steps:
1. Parse a gate-level netlist
2. Build a directed acyclic graph (DAG) of dependencies
3. Propagate signal values using topological traversal
4. Report timing (Static Timing Analysis — STA)

This project implements a simplified but structurally faithful version of that pipeline.

---

## Author

Anirudh Kandwal  
M.Tech CSE, IIT Patna  

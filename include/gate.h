#pragma once
#include <string>
#include <vector>
#include <unordered_map>
#include <functional>
#include <stdexcept>

enum class GateType {
    AND, OR, NOT, NAND, NOR, XOR, XNOR, BUFFER, INPUT, OUTPUT
};

struct Gate {
    std::string name;
    GateType type;
    std::vector<std::string> inputs;   // input wire names
    std::string output;                // output wire name
    int delay_ps = 0;                  // propagation delay in picoseconds

    Gate() = default;
    Gate(const std::string& name, GateType type,
         const std::vector<std::string>& inputs,
         const std::string& output, int delay = 0)
        : name(name), type(type), inputs(inputs), output(output), delay_ps(delay) {}
};

// Evaluate a single gate given input values
bool evaluateGate(const Gate& gate, const std::unordered_map<std::string, bool>& wireValues);

// Convert string to GateType
GateType stringToGateType(const std::string& s);

// Convert GateType to string
std::string gateTypeToString(GateType t);

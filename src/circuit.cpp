#include "circuit.h"
#include "parser.h"
#include <iostream>
#include <iomanip>
#include <algorithm>
#include <stdexcept>
#include <cmath>

void Circuit::addGate(const Gate& gate) {
    gates_.push_back(gate);

    if (gate.type == GateType::INPUT) {
        primaryInputs_.push_back(gate.output);
    } else if (gate.type == GateType::OUTPUT) {
        primaryOutputs_.push_back(gate.output);
    }
}

void Circuit::setInput(const std::string& wire, bool value) {
    wireValues_[wire] = value;
}

bool Circuit::isWireKnown(const std::string& wire) const {
    return wireValues_.count(wire) > 0;
}

// Kahn's algorithm for topological sort
std::vector<Gate> Circuit::topologicalSort() const {
    // Build dependency map: gate index -> set of gate indices it depends on
    std::unordered_map<std::string, int> wireProducedBy; // wire -> gate index
    for (int i = 0; i < (int)gates_.size(); ++i) {
        if (gates_[i].type != GateType::INPUT) {
            wireProducedBy[gates_[i].output] = i;
        }
    }

    std::vector<int> inDegree(gates_.size(), 0);
    std::unordered_map<std::string, std::vector<int>> wireConsumers;

    for (int i = 0; i < (int)gates_.size(); ++i) {
        const Gate& g = gates_[i];
        if (g.type == GateType::INPUT) continue;
        for (const auto& inp : g.inputs) {
            auto it = wireProducedBy.find(inp);
            if (it != wireProducedBy.end()) {
                inDegree[i]++;
                wireConsumers[inp].push_back(i);
            }
        }
    }

    std::vector<int> queue;
    for (int i = 0; i < (int)gates_.size(); ++i) {
        if (inDegree[i] == 0) queue.push_back(i);
    }

    std::vector<Gate> sorted;
    int head = 0;
    while (head < (int)queue.size()) {
        int idx = queue[head++];
        sorted.push_back(gates_[idx]);

        const std::string& outWire = gates_[idx].output;
        for (int consumer : wireConsumers[outWire]) {
            if (--inDegree[consumer] == 0) {
                queue.push_back(consumer);
            }
        }
    }

    if ((int)sorted.size() != (int)gates_.size()) {
        throw std::runtime_error("Cycle detected in circuit netlist!");
    }

    return sorted;
}

void Circuit::simulate() {
    auto sortedGates = topologicalSort();
    wireArrivalTime_.clear();

    // Initialize arrival times for primary inputs to 0
    for (const auto& pi : primaryInputs_) {
        wireArrivalTime_[pi] = 0;
    }

    for (const auto& gate : sortedGates) {
        if (gate.type == GateType::INPUT) continue; // already set

        // Compute output wire value
        bool result = evaluateGate(gate, wireValues_);
        wireValues_[gate.output] = result;

        // Compute arrival time (max of input arrival times + gate delay)
        int maxInputArrival = 0;
        for (const auto& inp : gate.inputs) {
            auto it = wireArrivalTime_.find(inp);
            if (it != wireArrivalTime_.end()) {
                maxInputArrival = std::max(maxInputArrival, it->second);
            }
        }
        wireArrivalTime_[gate.output] = maxInputArrival + gate.delay_ps;
    }
}

bool Circuit::getWireValue(const std::string& wire) const {
    auto it = wireValues_.find(wire);
    if (it == wireValues_.end())
        throw std::runtime_error("Wire not found: " + wire);
    return it->second;
}

void Circuit::printWireValues() const {
    std::cout << "\n--- Wire Values ---\n";
    for (const auto& pair : wireValues_) {
        std::cout << "  " << std::setw(12) << std::left << pair.first
                  << " = " << pair.second << "\n";
    }
}

void Circuit::printSummary() const {
    std::cout << "\n=== Circuit Summary ===\n";
    std::cout << "  Gates       : " << gates_.size() << "\n";
    std::cout << "  Primary Inputs : ";
    for (const auto& pi : primaryInputs_) std::cout << pi << " ";
    std::cout << "\n  Primary Outputs: ";
    for (const auto& po : primaryOutputs_) std::cout << po << " ";
    std::cout << "\n";
}

void Circuit::printTimingReport() const {
    std::cout << "\n--- Timing Report ---\n";
    int criticalPath = 0;
    std::string criticalWire;

    for (const auto& po : primaryOutputs_) {
        auto it = wireArrivalTime_.find(po);
        if (it != wireArrivalTime_.end()) {
            std::cout << "  Output " << std::setw(10) << std::left << po
                      << " arrival = " << it->second << " ps\n";
            if (it->second > criticalPath) {
                criticalPath = it->second;
                criticalWire = po;
            }
        }
    }
    std::cout << "  Critical Path  : " << criticalPath << " ps"
              << " (at output " << criticalWire << ")\n";
}

void Circuit::reset() {
    wireValues_.clear();
    wireArrivalTime_.clear();
}

bool Circuit::loadFromFile(const std::string& filename) {
    return NetlistParser::parse(filename, *this);
}

std::vector<std::string> Circuit::getPrimaryInputs() const { return primaryInputs_; }
std::vector<std::string> Circuit::getPrimaryOutputs() const { return primaryOutputs_; }

void Circuit::runTruthTable() {
    auto inputs = getPrimaryInputs();
    auto outputs = getPrimaryOutputs();
    int n = inputs.size();

    // Print header
    std::cout << "\n--- Truth Table ---\n  ";
    for (const auto& i : inputs)  std::cout << std::setw(6) << i;
    std::cout << " |";
    for (const auto& o : outputs) std::cout << std::setw(6) << o;
    std::cout << "\n  " << std::string(6 * n + 2 + 6 * outputs.size(), '-') << "\n";

    int rows = 1 << n;
    for (int mask = 0; mask < rows; ++mask) {
        reset();
        std::cout << "  ";
        for (int bit = n - 1; bit >= 0; --bit) {
            bool val = (mask >> bit) & 1;
            setInput(inputs[n - 1 - bit], val);
            std::cout << std::setw(6) << val;
        }
        simulate();
        std::cout << " |";
        for (const auto& o : outputs) {
            std::cout << std::setw(6) << getWireValue(o);
        }
        std::cout << "\n";
    }
}

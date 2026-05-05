#pragma once
#include "gate.h"
#include <string>
#include <vector>
#include <unordered_map>
#include <unordered_set>

class Circuit {
public:
    // Add a gate to the circuit
    void addGate(const Gate& gate);

    // Set a primary input wire value
    void setInput(const std::string& wire, bool value);

    // Simulate the entire circuit (topological evaluation)
    void simulate();

    // Get the value of any wire after simulation
    bool getWireValue(const std::string& wire) const;

    // Print all wire values
    void printWireValues() const;

    // Print circuit summary
    void printSummary() const;

    // Print timing report (critical path delay)
    void printTimingReport() const;

    // Reset all wire values (keep gates)
    void reset();

    // Load circuit from a netlist file
    bool loadFromFile(const std::string& filename);

    // Run truth table for all primary inputs
    void runTruthTable();

    // Get primary input names
    std::vector<std::string> getPrimaryInputs() const;

    // Get primary output names
    std::vector<std::string> getPrimaryOutputs() const;

private:
    std::vector<Gate> gates_;
    std::unordered_map<std::string, bool> wireValues_;
    std::unordered_map<std::string, int> wireArrivalTime_; // for timing
    std::vector<std::string> primaryInputs_;
    std::vector<std::string> primaryOutputs_;

    // Topological sort of gates
    std::vector<Gate> topologicalSort() const;

    // Check if a wire value is known
    bool isWireKnown(const std::string& wire) const;
};

#pragma once
#include "circuit.h"
#include <string>

// Parses a simple netlist format:
//
// # Comment lines start with #
//
// INPUT  wire_name
// OUTPUT wire_name
//
// GATE gate_name gate_type [delay_ps] output_wire input_wire1 [input_wire2 ...]
//
// Example:
//   INPUT  A
//   INPUT  B
//   OUTPUT Y
//   GATE g1 AND 50 Y A B

class NetlistParser {
public:
    // Parse a netlist file and populate the given circuit
    // Returns true on success, false on parse error
    static bool parse(const std::string& filename, Circuit& circuit);

    // Parse from a string (useful for testing)
    static bool parseString(const std::string& content, Circuit& circuit);

private:
    static bool parseLine(const std::string& line, Circuit& circuit, int lineNum);
};

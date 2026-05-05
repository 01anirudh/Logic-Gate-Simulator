#include "parser.h"
#include <fstream>
#include <sstream>
#include <iostream>
#include <algorithm>
#include <cctype>

static std::string trim(const std::string& s) {
    auto start = s.begin();
    while (start != s.end() && std::isspace(*start)) ++start;
    auto end = s.end();
    while (end != start && std::isspace(*(end - 1))) --end;
    return std::string(start, end);
}

bool NetlistParser::parseLine(const std::string& rawLine, Circuit& circuit, int lineNum) {
    std::string line = trim(rawLine);
    if (line.empty() || line[0] == '#') return true; // skip comments and blanks

    std::istringstream iss(line);
    std::string keyword;
    iss >> keyword;

    // Convert keyword to uppercase
    std::transform(keyword.begin(), keyword.end(), keyword.begin(), ::toupper);

    if (keyword == "INPUT") {
        std::string wire;
        if (!(iss >> wire)) {
            std::cerr << "Line " << lineNum << ": INPUT missing wire name\n";
            return false;
        }
        Gate g;
        g.name  = "input_" + wire;
        g.type  = GateType::INPUT;
        g.output = wire;
        circuit.addGate(g);
        return true;
    }

    if (keyword == "OUTPUT") {
        std::string wire;
        if (!(iss >> wire)) {
            std::cerr << "Line " << lineNum << ": OUTPUT missing wire name\n";
            return false;
        }
        // Record primary output; the wire itself is driven by another gate
        Gate g;
        g.name   = "output_" + wire;
        g.type   = GateType::OUTPUT;
        g.output = wire;
        g.inputs = {wire}; // output gate just reads the wire
        circuit.addGate(g);
        return true;
    }

    if (keyword == "GATE") {
        // Format: GATE gate_name gate_type [delay_ps] output_wire input1 [input2 ...]
        std::string gateName, gateTypeStr;
        if (!(iss >> gateName >> gateTypeStr)) {
            std::cerr << "Line " << lineNum << ": GATE missing name or type\n";
            return false;
        }

        // Try to read optional delay (integer)
        int delay = 0;
        std::string nextToken;
        if (!(iss >> nextToken)) {
            std::cerr << "Line " << lineNum << ": GATE missing output wire\n";
            return false;
        }

        std::string outputWire;
        // Check if nextToken is a number (delay) or a wire name
        bool isNum = !nextToken.empty() &&
                     std::all_of(nextToken.begin(), nextToken.end(), ::isdigit);
        if (isNum) {
            delay = std::stoi(nextToken);
            if (!(iss >> outputWire)) {
                std::cerr << "Line " << lineNum << ": GATE missing output wire after delay\n";
                return false;
            }
        } else {
            outputWire = nextToken;
        }

        std::vector<std::string> inputs;
        std::string inp;
        while (iss >> inp) inputs.push_back(inp);

        if (inputs.empty()) {
            std::cerr << "Line " << lineNum << ": GATE '" << gateName << "' has no inputs\n";
            return false;
        }

        try {
            GateType gtype = stringToGateType(gateTypeStr);
            Gate g(gateName, gtype, inputs, outputWire, delay);
            circuit.addGate(g);
        } catch (const std::invalid_argument& e) {
            std::cerr << "Line " << lineNum << ": " << e.what() << "\n";
            return false;
        }
        return true;
    }

    std::cerr << "Line " << lineNum << ": Unknown keyword '" << keyword << "'\n";
    return false;
}

bool NetlistParser::parse(const std::string& filename, Circuit& circuit) {
    std::ifstream file(filename);
    if (!file.is_open()) {
        std::cerr << "Error: Cannot open file '" << filename << "'\n";
        return false;
    }
    std::string content((std::istreambuf_iterator<char>(file)),
                         std::istreambuf_iterator<char>());
    return parseString(content, circuit);
}

bool NetlistParser::parseString(const std::string& content, Circuit& circuit) {
    std::istringstream iss(content);
    std::string line;
    int lineNum = 0;
    bool ok = true;
    while (std::getline(iss, line)) {
        ++lineNum;
        if (!parseLine(line, circuit, lineNum)) ok = false;
    }
    return ok;
}

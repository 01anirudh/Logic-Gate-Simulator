#include "gate.h"
#include <stdexcept>
#include <algorithm>
#include <cctype>

GateType stringToGateType(const std::string& s) {
    std::string upper = s;
    std::transform(upper.begin(), upper.end(), upper.begin(), ::toupper);

    if (upper == "AND")    return GateType::AND;
    if (upper == "OR")     return GateType::OR;
    if (upper == "NOT")    return GateType::NOT;
    if (upper == "NAND")   return GateType::NAND;
    if (upper == "NOR")    return GateType::NOR;
    if (upper == "XOR")    return GateType::XOR;
    if (upper == "XNOR")   return GateType::XNOR;
    if (upper == "BUF" || upper == "BUFFER") return GateType::BUFFER;
    if (upper == "INPUT")  return GateType::INPUT;
    if (upper == "OUTPUT") return GateType::OUTPUT;

    throw std::invalid_argument("Unknown gate type: " + s);
}

std::string gateTypeToString(GateType t) {
    switch (t) {
        case GateType::AND:    return "AND";
        case GateType::OR:     return "OR";
        case GateType::NOT:    return "NOT";
        case GateType::NAND:   return "NAND";
        case GateType::NOR:    return "NOR";
        case GateType::XOR:    return "XOR";
        case GateType::XNOR:   return "XNOR";
        case GateType::BUFFER: return "BUF";
        case GateType::INPUT:  return "INPUT";
        case GateType::OUTPUT: return "OUTPUT";
    }
    return "UNKNOWN";
}

bool evaluateGate(const Gate& gate, const std::unordered_map<std::string, bool>& wireValues) {
    auto getVal = [&](const std::string& w) -> bool {
        auto it = wireValues.find(w);
        if (it == wireValues.end())
            throw std::runtime_error("Wire not found: " + w);
        return it->second;
    };

    switch (gate.type) {
        case GateType::AND: {
            bool result = true;
            for (const auto& inp : gate.inputs) result = result && getVal(inp);
            return result;
        }
        case GateType::OR: {
            bool result = false;
            for (const auto& inp : gate.inputs) result = result || getVal(inp);
            return result;
        }
        case GateType::NOT: {
            if (gate.inputs.size() != 1)
                throw std::runtime_error("NOT gate requires exactly 1 input");
            return !getVal(gate.inputs[0]);
        }
        case GateType::NAND: {
            bool result = true;
            for (const auto& inp : gate.inputs) result = result && getVal(inp);
            return !result;
        }
        case GateType::NOR: {
            bool result = false;
            for (const auto& inp : gate.inputs) result = result || getVal(inp);
            return !result;
        }
        case GateType::XOR: {
            bool result = false;
            for (const auto& inp : gate.inputs) result = result ^ getVal(inp);
            return result;
        }
        case GateType::XNOR: {
            bool result = false;
            for (const auto& inp : gate.inputs) result = result ^ getVal(inp);
            return !result;
        }
        case GateType::BUFFER:
        case GateType::OUTPUT: {
            if (gate.inputs.empty())
                throw std::runtime_error("Buffer/Output gate has no inputs");
            return getVal(gate.inputs[0]);
        }
        case GateType::INPUT: {
            // INPUT "gates" just expose the wire directly
            return getVal(gate.output);
        }
    }
    throw std::runtime_error("Unhandled gate type");
}

#include <iostream>
#include <string>
#include <sstream>
#include "circuit.h"
#include "parser.h"

// ──────────────────────────────────────────────
//  Built-in demo netlists
// ──────────────────────────────────────────────

// 1-bit Full Adder
static const std::string FULL_ADDER_NETLIST = R"(
# 1-bit Full Adder
# Inputs: A, B, Cin
# Outputs: Sum, Cout

INPUT  A
INPUT  B
INPUT  Cin
OUTPUT Sum
OUTPUT Cout

GATE xor1  XOR  50  w1    A    B
GATE xor2  XOR  50  Sum   w1   Cin
GATE and1  AND  40  w2    A    B
GATE and2  AND  40  w3    w1   Cin
GATE or1   OR   35  Cout  w2   w3
)";

// 2-to-1 Multiplexer
static const std::string MUX_NETLIST = R"(
# 2-to-1 Multiplexer
# Y = S ? B : A

INPUT  A
INPUT  B
INPUT  S
OUTPUT Y

GATE not1  NOT  20  nS   S
GATE and1  AND  40  w1   A  nS
GATE and2  AND  40  w2   B  S
GATE or1   OR   35  Y    w1 w2
)";

// 2-bit equality comparator
static const std::string COMPARATOR_NETLIST = R"(
# 2-bit Equality Comparator
# EQ = 1 iff A1A0 == B1B0

INPUT  A0
INPUT  A1
INPUT  B0
INPUT  B1
OUTPUT EQ

GATE xnor0  XNOR  40  eq0  A0  B0
GATE xnor1  XNOR  40  eq1  A1  B1
GATE and1   AND   35  EQ   eq0 eq1
)";

// 4-bit AND bus
static const std::string AND4_NETLIST = R"(
# 4-bit AND
INPUT  A0
INPUT  A1
INPUT  A2
INPUT  A3
INPUT  B0
INPUT  B1
INPUT  B2
INPUT  B3
OUTPUT Y0
OUTPUT Y1
OUTPUT Y2
OUTPUT Y3

GATE g0 AND 40 Y0 A0 B0
GATE g1 AND 40 Y1 A1 B1
GATE g2 AND 40 Y2 A2 B2
GATE g3 AND 40 Y3 A3 B3
)";

// ──────────────────────────────────────────────
//  Interactive simulation helpers
// ──────────────────────────────────────────────

static void runDemo(const std::string& netlist, const std::string& title) {
    std::cout << "\n+==================================+\n";
    std::cout << "|  " << title << "\n";
    std::cout << "+==================================+\n";

    Circuit c;
    NetlistParser::parseString(netlist, c);
    c.printSummary();
    c.runTruthTable();
}

static void runInteractive() {
    std::cout << "\n=== Interactive Mode ===\n";
    std::cout << "Enter netlist file path: ";
    std::string path;
    std::getline(std::cin, path);

    Circuit c;
    if (!c.loadFromFile(path)) {
        std::cerr << "Failed to load netlist.\n";
        return;
    }
    c.printSummary();

    auto inputs = c.getPrimaryInputs();
    std::cout << "\nSet input values (0 or 1) for each primary input:\n";
    for (const auto& inp : inputs) {
        int val;
        bool validInput = false;
        while (!validInput) {
            std::cout << "  " << inp << " = ";
            if (std::cin >> val && (val == 0 || val == 1)) {
                validInput = true;
            } else {
                std::cin.clear();
                std::cin.ignore(10000, '\n');
                std::cout << "    Invalid input. Please enter 0 or 1.\n";
            }
        }
        c.setInput(inp, val != 0);
    }
    std::cin.ignore();

    c.simulate();
    c.printWireValues();
    c.printTimingReport();
}

// ──────────────────────────────────────────────
//  Main
// ──────────────────────────────────────────────

int main(int argc, char* argv[]) {
    std::cout << "+=============================================+\n";
    std::cout << "|     Logic Gate Simulator v1.0             |\n";
    std::cout << "|     Built with C++17                      |\n";
    std::cout << "+=============================================+\n";

    // If a netlist file is passed as argument, simulate it directly
    if (argc == 2) {
        Circuit c;
        if (!c.loadFromFile(argv[1])) return 1;
        c.printSummary();
        c.runTruthTable();
        c.printTimingReport();
        return 0;
    }

    while (true) {
        std::cout << "\n+- Menu ------------------------------------------+\n";
        std::cout << "|  1. Full Adder (truth table)            |\n";
        std::cout << "|  2. 2-to-1 Multiplexer (truth table)   |\n";
        std::cout << "|  3. 2-bit Equality Comparator           |\n";
        std::cout << "|  4. 4-bit AND bus (truth table)         |\n";
        std::cout << "|  5. Load your own netlist file          |\n";
        std::cout << "|  0. Exit                                |\n";
        std::cout << "+--------------------------------------------+\n";
        std::cout << "Choice: ";

        int choice;
        if (!(std::cin >> choice)) {
            std::cin.clear();
            std::cin.ignore(10000, '\n');
            std::cout << "Invalid input. Please enter a number (0-5).\n";
            continue;
        }
        std::cin.ignore();

        switch (choice) {
            case 1: runDemo(FULL_ADDER_NETLIST,   "1-bit Full Adder"); break;
            case 2: runDemo(MUX_NETLIST,           "2-to-1 Multiplexer"); break;
            case 3: runDemo(COMPARATOR_NETLIST,    "2-bit Equality Comparator"); break;
            case 4: runDemo(AND4_NETLIST,          "4-bit AND Bus"); break;
            case 5: runInteractive(); break;
            case 0: std::cout << "Goodbye!\n"; return 0;
            default: std::cout << "Invalid choice. Please enter 0-5.\n"; break;
        }
    }

    return 0;
}

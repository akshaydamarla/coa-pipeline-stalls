#pragma once
#include <algorithm>
#include <array>
#include <istream>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

namespace pipeline {
struct Instruction {
    std::string op;
    int dest, lhs, rhs;
};

struct Timing {
    int fetch, decode, execute;
    int stalls() const { return execute - decode - 1; }
    int writeback() const { return execute + 2; }
};

inline std::vector<Instruction> read(std::istream& source) {
    std::vector<Instruction> code;
    std::string line;
    while (std::getline(source, line)) {
        std::istringstream row(line.substr(0, line.find('#')));
        Instruction ins{"", 0, 0, 0};
        if (!(row >> ins.op)) continue;
        bool load = ins.op == "LD";
        if (!load && ins.op != "ADD" && ins.op != "SUB" && ins.op != "XOR")
            throw std::invalid_argument("unsupported opcode: " + ins.op);
        std::string extra;
        if (!(row >> ins.dest >> ins.lhs) || (!load && !(row >> ins.rhs)) || row >> extra)
            throw std::invalid_argument("bad operands: " + line);
        for (int reg : {ins.dest, ins.lhs, ins.rhs})
            if (reg < 0 || reg > 31) throw std::invalid_argument("register outside 0..31");
        code.push_back(ins);
    }
    return code;
}

inline std::vector<Timing> schedule(const std::vector<Instruction>& code, bool forwarding) {
    // Earliest EX cycle at which each register can be consumed.
    std::array<int, 32> available{};
    int fetch = 1, decode = 2;
    std::vector<Timing> out;
    for (const auto& ins : code) {
        int execute = std::max({decode + 1, available.at(ins.lhs), available.at(ins.rhs)});
        out.push_back({fetch, decode, execute});
        if (ins.dest != 0) {
            // Without forwarding the consumer reads during WB, then executes.
            int delay = forwarding ? (ins.op == "LD" ? 2 : 1) : 3;
            available.at(ins.dest) = execute + delay;
        }
        fetch = decode;
        decode = execute;
    }
    return out;
}
}

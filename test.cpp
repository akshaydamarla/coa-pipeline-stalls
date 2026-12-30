#include "pipeline.hpp"
#include <cassert>
#include <iostream>

int cycles(std::string program, bool bypass) {
    std::istringstream input(program);
    auto code = pipeline::read(input);
    auto rows = pipeline::schedule(code, bypass);
    int stalls = 0;
    for (auto row : rows) stalls += row.stalls();
    assert(rows.back().writeback() == int(code.size()) + 4 + stalls);
    return rows.back().writeback();
}

int main() {
    assert(cycles("ADD 1 2 3\nSUB 4 1 5", true) == 6);
    assert(cycles("ADD 1 2 3\nSUB 4 1 5", false) == 8);
    assert(cycles("LD 1 2\nADD 3 1 4", true) == 7);
    assert(cycles("LD 1 2\nXOR 7 8 9\nADD 3 1 4", true) == 7);
    assert(cycles("LD 0 1\nADD 2 0 3", false) == 6);
    assert(cycles("LD 1 2\nADD 1 5 6\nSUB 4 1 3", false) == 9);
    for (auto bad : {"LD 32 1", "ADD 2 3", "DIV 1 2 3", "LD 1 2 3"}) {
        try {
            cycles(bad, true);
            return 1;
        } catch (const std::invalid_argument&) {}
    }
    std::cout << "Pipeline checks passed\n";
}

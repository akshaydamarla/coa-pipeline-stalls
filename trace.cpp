#include "pipeline.hpp"
#include <fstream>
#include <iostream>

int main(int argc, char** argv) {
    if (argc != 2) {
        std::cerr << "usage: trace program.txt\n";
        return 2;
    }
    try {
        std::ifstream file(argv[1]);
        if (!file) throw std::runtime_error("cannot open input");
        auto code = pipeline::read(file);
        if (code.empty()) throw std::invalid_argument("empty program");
        for (bool bypass : {false, true}) {
            auto timeline = pipeline::schedule(code, bypass);
            std::cout << (bypass ? "With" : "Without") << " forwarding\n";
            std::cout << "Op\tIF\tID\tEX\tMEM\tWB\tStalls\n";
            int stalls = 0;
            for (std::size_t i = 0; i < code.size(); ++i) {
                const auto& t = timeline[i];
                std::cout << code[i].op << '\t' << t.fetch << '\t' << t.decode << '\t'
                          << t.execute << '\t' << t.execute + 1 << '\t'
                          << t.writeback() << '\t' << t.stalls() << '\n';
                stalls += t.stalls();
            }
            std::cout << timeline.back().writeback() << " cycles, "
                      << stalls << " stalls\n\n";
        }
    } catch (const std::exception& err) {
        std::cerr << err.what() << '\n';
        return 2;
    }
}

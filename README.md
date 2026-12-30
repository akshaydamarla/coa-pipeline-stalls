# Computer Architecture · Pipeline stalls

A load is immediately followed by an instruction that needs its result. Forwarding helps, but the data still arrives one cycle too late. Move an independent XOR between the two and the final stall disappears.

## Run the trace

Use a C++17 compiler. Stage columns report the first cycle in each stage. An instruction can stay in fetch or decode for multiple cycles when an older instruction blocks it.

```sh
g++ -std=c++17 -Wall -Wextra trace.cpp -o trace
./trace program.txt
g++ -std=c++17 -Wall -Wextra test.cpp -o test-pipeline
./test-pipeline
```

| Program order | Forwarding | Stalls | Total cycles |
| --- | --- | ---: | ---: |
| Original | Off | 6 | 15 |
| Original | On | 1 | 10 |
| XOR immediately after LD | Off | 5 | 14 |
| XOR immediately after LD | On | 0 | 9 |

Try moving the XOR line in program.txt. It uses registers 8 and 9 and writes register 7, which only the last ADD needs. The three earlier instructions can run with the same inputs after the move.

## Timing rules

Each instruction passes through fetch, decode, execute, memory and writeback. Instructions issue in order. The register file supports a write and subsequent read within the same cycle. With forwarding, an ALU result can feed the very next execute stage. A load result is available only after the memory stage.

The model tracks the earliest legal execute cycle for each source. For a nonempty trace, total cycles equal instruction count plus four pipeline fill and drain cycles plus data stalls.

Use decimal register IDs 0–31, with register 0 fixed at zero. LD takes a destination and address register. ADD, SUB and XOR take a destination and two sources. A # starts a comment. This timing model excludes branches, cache misses and structural hazards. It does not evaluate register values.

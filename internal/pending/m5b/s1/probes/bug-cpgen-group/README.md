The C++-generating back end leaves a `[[...]]` group open when it ends in a registered attribute (fork defect since
ae98d79a22; `gen_attributes_full` in cp_gen_be.c: `if (ap->kind == ak_registered) continue;` runs before the group end
is written). Only cpfe-cp. group.cpp with `cpfe-cp --c++20 group.cpp` (build of c7c4769bca; same at today's tip)
writes written.txt; should.txt is what it should write (registered attributes are not rendered).

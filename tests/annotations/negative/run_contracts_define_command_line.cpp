// expect: frontend-refused -D of CERASTES_RUN_CONTRACTS is not supported
// cerastes-fe-options: --c++20 -DCERASTES_RUN_CONTRACTS=1
// twin: tests/annotations/contracts/requires_decl.cpp
// Pins: record 0008, "Amended by S17", item 2: `-DCERASTES_RUN_CONTRACTS` is refused on the command line of the front end too (0011
// item 2), so the verifier never reads the run-time forms.
#include <cerastes.h>

int half(int x) CERASTES_REQUIRES(x >= 0);

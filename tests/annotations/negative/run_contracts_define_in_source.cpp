// expect: rejected cerastes-annotation_macro_changed @ L5
// twin: tests/annotations/contracts/requires_decl.cpp
// Pins: record 0008, "Amended by S17", item 2: the opt-in of contracts that also run belongs on the ordinary compiler's command line; a
// define in the source is refused, so what `cerastes verify` verified is never the program built with it.
#define CERASTES_RUN_CONTRACTS 1
#include <cerastes.h>

int half(int x) CERASTES_REQUIRES(x >= 0);

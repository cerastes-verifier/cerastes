// expect: rejected cerastes-unsupported_type @ L9
// mode: c23, c++20
// twin: tests/memory/const_array_global_int.c
// Pins: M8: a const volatile element type is refused by the volatile row (row 0 of the gate, first, unchanged)
// Pre-registered from record 0075 item 11 (a) (Part C2), before any run: rejected cerastes-unsupported_type at the declaration
// Corrected after its first run (question 160): the first run's header check wanted both modes (`mode: c23, c++20`) or a c-only reason; the same refusal at the same line holds in C++ (probed on frozen/c2b: unsupported_type at the declaration, no other diagnostic), so the pin runs in both modes
#include <cerastes.h>
#include <stddef.h>
const volatile int V[2] = {1, 2};  // <- here

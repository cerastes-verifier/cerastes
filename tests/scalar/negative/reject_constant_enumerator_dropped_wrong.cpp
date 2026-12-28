// expect: rejected cerastes-unsupported_declaration @ L11
// expect: rejected cerastes-unsupported_declaration @ L12
// expect: rejected cerastes-unsupported_declaration @ L13
// twin: tests/scalar/constant_written_forms.cpp
// Pins: record 0084 C1 (d), (f) and T-O: a written enumerator whose expression the front end drops (an enumerator over a static local) is refused, as is the enumerator counted from it (the values are true: fail closed)
// Pre-registered from record 0084 (C1, C3, C6) and table T-W before half B's encoder exists
#include <cerastes.h>

// An enumeration in a block is refused (decision 0018 item 2), and at file scope no expression is dropped: clause (d)'s predecessor has no program today.
// `B` is written and its expression dropped; its value is `A + 1`, so clause (d) may not take it
int d1() CERASTES_ENSURES(r, r == 1) { static constexpr int s = 1; enum { A, B = s * 1 }; return B; }  // <- here
int d2() CERASTES_ENSURES(r, r == 24) { static constexpr int s = 3; enum { L = s * 8 }; return L; }  // <- here
int d3() CERASTES_ENSURES(r, r == 25) { static constexpr int s = 3; enum { L = s * 8, M }; return M; }  // <- here

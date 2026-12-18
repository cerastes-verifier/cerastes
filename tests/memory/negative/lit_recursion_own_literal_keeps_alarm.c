// expect: error permission @ L16
// mode: c23, c++20
// twin: tests/memory/lit_recursion_own_literal.c
// Pins: UNCERTAIN, a documented false alarm: f(const char *s, size_t n) holds a string atom on its parameter in its contract (the callee KEEPS the atom: requires and ensures), names "abc" and calls f("abc", n - 1) itself. The call lends the literal's share to f's atom for s, and f (a holder of "abc" too) must also be given its own group: the fixed share write / (L + 1) cannot cover both the group f needs back and the atom, so the run is expected to report `permission` at the recursive call; if it verifies the test moves to a positive under question 160 with the reason in the header
// Pre-registered from record 0075 item 9 (go-c1.md section 2: the false alarm it meant) (Part C1), before any run: permission at the marked line (a false alarm, fail closed; UNCERTAIN until run)
#include <cerastes.h>
#include <stddef.h>
size_t f(const char *s, size_t n)
    CERASTES_REQUIRES(cerastes_string(s))
    CERASTES_ENSURES(r, cerastes_string(s))
    CERASTES_DECREASES(n)
{
  if (n == 0) {
    return 0;
  }
  return f("abc", n - 1);  // <- here
}

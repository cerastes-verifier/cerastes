// expect: error permission @ L14
// mode: c23, c++20
// twin: tests/memory/lit_keeping_callee_main.c
// Pins: the same non-entry holder with a main that calls it: the error stays at f's return, main's call of f is fine (main holds every literal): a holder that lends its literal to a callee that CONSUMES the string atom (requires cerastes_string, no ensures) cannot give its group back: the holder's `ensures` group row has a mapped text ("the function does not give back the share of the string literal \"abc\" it holds", record 0075 item 10 (i)); on frozen/c1 it was `internal check ... postcondition of f` exit 3 (Audit C1 should-fix 2, k/t1.c). From main (an entry with no ensures) the same call verifies (k/t2.c, lit_keeping_callee_main.c)
// Pre-registered from record 0075 item 10 (i) (Audit C1's k/t1.c with a main that calls f) (Part C1), before any run: permission at the marked line, f's return (UNCERTAIN: as lit_keeping_callee_holder.c)
#include <cerastes.h>
#include <stddef.h>
void eat(const char *s)
    CERASTES_REQUIRES(cerastes_string(s));

void f(void)
{
  eat("abc");
  return;  // <- here
}

int main(void)
{
  f();
  return 0;
}

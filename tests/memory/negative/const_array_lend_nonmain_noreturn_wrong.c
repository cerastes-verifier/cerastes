// expect: error permission @ L18
// mode: c23, c++20
// twin: tests/memory/const_array_range_arg.c
// Pins: a holder other than main (f holds K because it lends it) calls a callee that takes reads_range in its requires and does not give it back: f cannot give back its share of K, and the mapped row says so at f's return (Silicon's group row on the postcondition, not an internal error)
// Pre-registered from record 0075 item 11 (c) and item 9 (Audit C2's should-fix 3, probe e04_lend_nonmain_noreturn.c) (Part C2), before any run: permission at f's return, the row's own text: `f` does not give back the share of the read-only array `K` it holds
#include <cerastes.h>
#include <stddef.h>
static const int K[4] = {1, 2, 3, 4};

int peek(const int *p)
    CERASTES_REQUIRES(cerastes_reads_range(p, 4))
{
  return p[0];
}

int f(void)
{
  return peek(K);  // <- here
}

int main(void)
{
  int v = f();
  (void)v;
  return 0;
}

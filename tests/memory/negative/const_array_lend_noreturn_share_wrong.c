// expect: error permission @ L25
// mode: c23, c++20
// twin: tests/memory/const_array_range_arg.c
// Pins: main lends K to a callee that takes reads_range in its requires and does not give it back, then calls a holder: the holder's call needs the share the first callee may have kept, and the mapped row says so at that call
// Pre-registered from record 0075 item 11 (c) and item 9 (Audit C2's should-fix 3, probe c15_lend_noreturn_share.c) (Part C2), before any run: permission at the call of first, the row's own text: the call of `first` needs the share of the read-only array `K` that `main` holds, but a callee may have kept part of it
#include <cerastes.h>
#include <stddef.h>
static const int K[4] = {1, 2, 3, 4};

int peek(const int *p)
    CERASTES_REQUIRES(cerastes_reads_range(p, 4))
{
  return p[0];
}

int first(size_t k)
    CERASTES_REQUIRES(k < 4)
{
  return K[k];
}

int main(void)
{
  int a = peek(K);
  int b = first(1);  // <- here
  CERASTES_CHECK(a == 1 && b == 2);
  return 0;
}

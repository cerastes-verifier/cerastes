// expect: rejected cerastes-unsupported_annotation @ L9
// mode: c23, c++20
// twin: tests/memory/const_array_global_int.c
// Pins: a callee that would own a range of const ints is refused where it is declared (the existing rule, 0040 item 2 and 0060 item 3: a const pointee takes reads_range); so no owning parameter can receive K
// Pre-registered from record 0075 item 11 (c) (Part C2), before any run: rejected cerastes-unsupported_annotation at the clause
#include <cerastes.h>
#include <stddef.h>
void clear(const int *p, int n)
    CERASTES_REQUIRES(cerastes_owns_range(p, n))  // <- here
{
  (void)p;
  (void)n;
}

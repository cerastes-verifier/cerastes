// expect: error uninitialized @ L23
// mode: c23, c++20
// twin: tests/memory/main_args_pass_reads_range.c
// Pins: 0075 item 17 (S7 test-mutator-m3), the flag row of a `reads_range` call over `char *` cells (`forall k :: loc(a, k).d_ptr_schar` at the call): the second element of the local array has no value, so the callee's "every element has a value" fails: one uninitialized error at the call, the shares being held the other rows pass
// Pre-registered from record 0075 item 17 (Part M), before any run: uninitialized at the marked line
#include <cerastes.h>
#include <stddef.h>

int look(char **v, int n)
    CERASTES_REQUIRES(n == 2 && cerastes_reads_range(v, n))
    CERASTES_ENSURES(r, cerastes_reads_range(v, n))
{
  (void)v;
  return n;
}

int main(int argc, char **argv)
{
  char *a[2];
  a[0] = NULL;
  (void)argc;
  (void)argv;
  return look(a, 2);  // <- here
}

// expect: error permission @ L19
// mode: c23, c++20
// twin: tests/memory/main_args_pass_reads_range.c
// Pins: 0075 item 17 (advisor's pin): argv passed to a callee that needs owns_range(argv, n): main holds only a read share of argv[0 .. argc], the call needs the whole permission: permission at the call
// Pre-registered from record 0075 item 17 (Part M), before any run: permission at the marked line
#include <cerastes.h>
#include <stddef.h>

int pass(char **argv, int n)
    CERASTES_REQUIRES(0 <= n && cerastes_owns_range(argv, n))
    CERASTES_ENSURES(r, cerastes_owns_range(argv, n) && r == n)
{
  (void)argv;
  return n;
}

int main(int argc, char **argv)
{
  int n = pass(argv, argc);  // <- here
  CERASTES_CHECK(n == argc && argv[argc] == NULL);
  return n;
}

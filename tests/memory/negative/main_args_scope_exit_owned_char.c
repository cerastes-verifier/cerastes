// expect: error lifetime @ L23
// mode: c23, c++20
// twin: tests/memory/main_args_local.c
// Pins: 0075 item 17 (S7 test-mutator-m3), the scope-exit exhale of a block-scope `char` local in an entry with arguments: `eat(&c, 1)` takes the whole of `c` (`owns_range`, write) and does not give it back, so at the block's closing brace the check that `c` is still whole (the scope-exit assert before the exhale) fails: one lifetime error at the brace
// Pre-registered from record 0075 item 17 (Part M), before any run: lifetime at the marked line
#include <cerastes.h>
#include <stddef.h>

void eat(char *p, int n)
    CERASTES_REQUIRES(n == 1 && cerastes_owns_range(p, n))
{
  (void)p;
  (void)n;
}

int main(int argc, char **argv)
{
  (void)argc;
  (void)argv;
  {
    char c = 0;
    eat(&c, 1);
  }  // <- here
  return 0;
}

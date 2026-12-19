// expect: error lifetime @ L18
// mode: c23, c++20
// twin: tests/memory/main_args_local.c
// Pins: 0075 item 17 (S7 test-mutator-m3), the use row of a pointer value whose block is a LOCAL of the entry, in the disjunct form `perm(lv) > none || ARGV_LIVE(block)` that an entry with arguments prints: a pointer to a block-scope local that is used after its block ended is not live (ARGV_LIVE is a fact about the argument strings only), so `p + 1 == p` fails with one lifetime error at the use
// Pre-registered from record 0075 item 17 (Part M), before any run: lifetime at the marked line
#include <cerastes.h>
#include <stddef.h>

int main(int argc, char **argv)
{
  char *p = NULL;
  {
    char c = 0;
    p = &c;
  }
  (void)argc;
  (void)argv;
  int same = p + 1 == p;  // <- here
  return same;
}

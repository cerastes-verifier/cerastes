// expect: error invariant-preserved @ L13
// mode: c23, c++20
// twin: tests/memory/main_args_count.c
// Pins: 0075 item 17: an invariant that overstates after an iteration (i <= 1 holds on entry, not once i reaches 2 with argc >= 3): invariant-preserved, and nothing else
// Pre-registered from record 0075 item 17 (Part M), before any run: invariant-preserved at the marked line
#include <cerastes.h>
#include <stddef.h>

int main(int argc, char **argv)
{
  int count = 0;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= argc && count == i && i <= 1)  // <- here
  CERASTES_DECREASES(argc - i)
  while (i < argc) {
    if (argv[i] != NULL) {
      count++;
    }
    i++;
  }
  CERASTES_CHECK(count == argc);
  return count != argc;
}

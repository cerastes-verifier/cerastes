// expect: error invariant-entry @ L13
// mode: c23, c++20
// twin: tests/memory/main_args_count.c
// Pins: 0075 item 17: an invariant that overstates on entry (count >= 1 while count is 0 before the first iteration): invariant-entry at the invariant, and nothing else (the later rows assume it and the result check still holds)
// Pre-registered from record 0075 item 17 (Part M), before any run: invariant-entry at the marked line
#include <cerastes.h>
#include <stddef.h>

int main(int argc, char **argv)
{
  int count = 0;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= argc && count == i && count >= 1)  // <- here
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

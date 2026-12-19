// expect: error check @ L21
// mode: c23, c++20
// twin: tests/memory/main_args_count.c
// Pins: 0075 item 17: a dropped conjunct (count == i weakened to count <= i, which still bounds count++): the loop no longer proves count == argc, so the check fails
// Pre-registered from record 0075 item 17 (Part M), before any run: check at the marked line
#include <cerastes.h>
#include <stddef.h>

int main(int argc, char **argv)
{
  int count = 0;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= argc && count <= i)
  CERASTES_DECREASES(argc - i)
  while (i < argc) {
    if (argv[i] != NULL) {
      count++;
    }
    i++;
  }
  CERASTES_CHECK(count == argc);  // <- here
  return count != argc;
}

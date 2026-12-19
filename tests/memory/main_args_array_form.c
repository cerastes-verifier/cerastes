// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0075 item 17 (`char *argv[]` is the entry as `char **argv` is): a loop up to argc ends at i == argc, where argv[i] is the terminating NULL
// Pre-registered from record 0075 item 17 (Part M), before any run: verifies in both modes
#include <cerastes.h>
#include <stddef.h>

int main(int argc, char *argv[])
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= argc)
  CERASTES_DECREASES(argc - i)
  while (i < argc) {
    i++;
  }
  CERASTES_CHECK(argv[i] == NULL);
  return argv[i] != NULL;
}

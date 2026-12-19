// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0075 item 17: argc as a loop bound (0 <= argc from program_start: the invariant 0 <= n holds on entry) and the result returned
// Pre-registered from record 0075 item 17 (Part M), before any run: verifies in both modes
#include <cerastes.h>
#include <stddef.h>

int main(int argc, char **argv)
{
  int n = 0;
  CERASTES_INVARIANT(0 <= n && n <= argc)
  CERASTES_DECREASES(argc - n)
  while (n < argc) {
    n++;
  }
  CERASTES_CHECK(n == argc && argv[argc] == NULL);
  if (argv[argc] != NULL) {
    return 1;
  }
  return n;
}

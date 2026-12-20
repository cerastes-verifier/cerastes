// expect: verified
// expect: native-ok
// mode: c23, c++20
// What the entry gives: argc is not negative, argv[argc] is null, and every argv[i] below argc is not.
// Derived from tests/memory/main_args_end.c and main_args_count.c.
// tag::source[]
#include <cerastes.h>
#include <stddef.h>

int main(int argc, char **argv)
{
  CERASTES_CHECK(argc >= 0);
  CERASTES_CHECK(argv[argc] == NULL);
  int count = 0;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= argc && count == i)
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
// end::source[]

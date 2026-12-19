// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0075 item 17 (the load of argv[i], question 596): argv[i] loaded into a local and compared with NULL, in a loop (below argc it is never NULL) and argv[argc] loaded into a local (NULL); the loaded pointers' load rows hold through ARGV_LIVE or null
// Pre-registered from record 0075 item 17 (Part M), before any run: verifies in both modes
#include <cerastes.h>
#include <stddef.h>

int main(int argc, char **argv)
{
  int nulls = 0;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= argc && nulls == 0)
  CERASTES_DECREASES(argc - i)
  while (i < argc) {
    char *a = argv[i];
    if (a == NULL) {
      nulls++;
    }
    i++;
  }
  char *end = argv[argc];
  CERASTES_CHECK(nulls == 0 && end == NULL);
  return nulls + (end != NULL);
}

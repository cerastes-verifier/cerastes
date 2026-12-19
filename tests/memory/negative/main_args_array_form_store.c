// expect: error permission @ L18
// mode: c23, c++20
// twin: tests/memory/main_args_array_form.c
// Pins: 0075 item 17: a store to argv[0] in the `char *argv[]` form: the share is a read share (C does not say the array may be written), the store needs the whole permission: permission at the store
// Pre-registered from record 0075 item 17 (Part M), before any run: permission at the marked line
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
  argv[0] = NULL;  // <- here
  return argv[i] != NULL;
}

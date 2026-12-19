// expect: error out-of-bounds @ L29
// expect: error permission @ L29
// mode: c23, c++20
// twin: tests/memory/main_args_local.c
// Pins: 0075 item 17 ("the argument strings are not modelled"): argv[0][0] read after an argc > 0 guard: argv[0] is non-null and its load row holds (ARGV_LIVE), but no permission to its characters and nothing about its block's length is held: out-of-bounds and permission at the read (S61 (e) s61_e_main_argvlive_read_fail: the bound row and the cell row fail)
// Pre-registered from record 0075 item 17 (Part M), before any run: out-of-bounds and permission at the marked line (the record says permission; the fixture also fails the bound row, which the driver names out-of-bounds, as for any read of a pointer whose block is unknown)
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
  if (end != NULL) {
    return 1;
  }
  if (argc > 0) {
    return argv[0][0];  // <- here
  }
  return nulls;
}

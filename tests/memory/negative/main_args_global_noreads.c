// expect: error permission @ L13
// mode: c23, c++20
// twin: tests/memory/main_args_global_reload.c
// Pins: 0075 item 17 (the optional twin of report 5): a function that reads a `char *` global it holds no `reads(saved)` for: the cell's permission fails (permission) and, in a function that is not the entry, the use row of the loaded pointer has no `ARGV_LIVE` disjunct (lifetime), both at the read; main's own reload (main_args_global_reload.c) verifies; the rows are the `char *` cell's global-load rows of report 5's family
// Pre-registered from record 0075 item 17 (Part M), before any run: permission and lifetime at the marked line. FIRST-RUN CORRECTION (question 160): only `permission` prints on frozen/m2 (the loaded pointer's use row is not reached or merges after the failed cell permission), so the `lifetime` expect line is removed; one error at the marked line
#include <cerastes.h>
#include <stddef.h>

static char *saved;

int is_set(void)
{
  return saved != NULL;  // <- here
}

int main(int argc, char **argv)
{
  if (argc > 0) {
    saved = argv[0];
    return is_set();
  }
  return 0;
}

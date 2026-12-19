// expect: rejected cerastes-unsupported_declaration @ L10
// expect: frontend-warning bad_return_type_on_main @ L10
// mode: c23, c++20
// twin: tests/memory/main_args_count.c
// Pins: Audit M0 should-fix 3 (a refusal with no pinned test; a deviation from the record's list, home M8): a non-`int` result of main with parameters (`long main(int, char **)`); EDG's own warning #951 is listed
// Pre-registered from record 0075 item 17 (Part M), before any run: rejected at the marked line plus EDG's warning at the same line (probed on the base in both modes), both modes
#include <cerastes.h>
#include <stddef.h>

long main(int argc, char **argv)  // <- here
{
  return argv[argc] != NULL;
}

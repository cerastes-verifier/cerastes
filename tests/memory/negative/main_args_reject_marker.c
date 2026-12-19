// expect: rejected cerastes-unsupported_declaration @ L9
// mode: c23, c++20
// twin: tests/memory/main_args_count.c
// Pins: Audit M0 should-fix 3 (a refusal with no pinned test; a deviation from the record's list, home M8): a cerastes marker on a parameter (`CERASTES_OWNING char **argv` would be a write share of the array); the base accepts it as an ordinary function
// Pre-registered from record 0075 item 17 (Part M), before any run: rejected at the marked line, both modes
#include <cerastes.h>
#include <stddef.h>

int main(int argc, CERASTES_OWNING char **argv)  // <- here
{
  return argv[argc] != NULL;
}

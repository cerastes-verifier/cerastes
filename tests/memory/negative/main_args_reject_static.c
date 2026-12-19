// expect: rejected cerastes-unsupported_declaration @ L11
// expect: frontend-warning declared_but_not_referenced @ L11
// mode: c23
// c-only: `static main` is an error in C++ (EDG #378)
// twin: tests/memory/main_args_count.c
// Pins: Audit M0 should-fix 3 (a refusal with no pinned test; a deviation from the record's list, home M8): a C `static main` with parameters (the program's entry is not static); EDG's own warning #177 (the function is never referenced) is listed
// Pre-registered from record 0075 item 17 (Part M), before any run: rejected at the marked line plus EDG's warning at the same line (probed on the base: `#177-D`); C only
#include <cerastes.h>
#include <stddef.h>

static int main(int argc, char **argv)  // <- here
{
  return argv[argc] != NULL;
}

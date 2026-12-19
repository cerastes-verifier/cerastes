// expect: rejected cerastes-unsupported_declaration @ L9
// mode: c23, c++20
// twin: tests/memory/main_args_count.c
// Pins: Audit M0 should-fix 3 (a refusal with no pinned test; a deviation from the record's list, home M8): an array bound on argv (`char *argv[5]`: the bound is a claim nobody checks)
// Pre-registered from record 0075 item 17 (Part M), before any run: rejected at the marked line, both modes
#include <cerastes.h>
#include <stddef.h>

int main(int argc, char *argv[5])  // <- here
{
  return argv[argc] != NULL;
}

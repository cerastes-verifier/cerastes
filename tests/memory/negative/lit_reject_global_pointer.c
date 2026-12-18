// expect: rejected cerastes-unsupported_expression @ L8
// mode: c23, c++20
// twin: tests/memory/lit_ptr_local_init.c
// Pins: a file-scope pointer initialized from a literal (the form char_reject_global_string_pointer.c pins; question 638 keeps it refused and its text names M8): the pin's tag and line are the existing ones, this twin adds the use that C1 would accept in a local
// Pre-registered from record 0075 item 10 (question 638: a file-scope pointer's initializer) (Part C1), before any run: rejected cerastes-unsupported_expression at the marked line (calibrated against char_reject_global_string_pointer.c and the base binary)
#include <cerastes.h>
#include <stddef.h>
const char *g = "glob";  // <- here
int first(void)
{
  return 0;
}

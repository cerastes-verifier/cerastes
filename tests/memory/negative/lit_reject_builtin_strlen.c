// expect: rejected cerastes-unsupported_expression @ L10
// mode: c23, c++20
// twin: tests/memory/lit_ptr_local_init.c
// Pins: __builtin_strlen on a literal (the compiler folds it in C++ and in C): refused, M8, in both modes. The C text no longer speaks of C++ folding (record 0075 item 10 (j)); tag and line are unchanged, so the harness checks nothing new: the text is checked by rejtexts.py
// Pre-registered from record 0075 item 10 (D5; Audit C1 should-fix 4) (Part C1), before any run: rejected cerastes-unsupported_expression at the marked line (the tag and line are those of frozen/c1's refusal)
#include <cerastes.h>
#include <stddef.h>
int f(void)
{
  return __builtin_strlen("abc") == 3;  // <- here
}

// expect: rejected cerastes-unsupported_annotation @ L6
// mode: c23, c++20
// verify-options: '-DH=defined(N)'
// twin: tests/annotations/own_text_unused_define.c
// Pins: question 842 (record 0076, "Amended by S18"): a `#define` that a command-line macro's `defined(N)` tests: `N` is in no header's text
#define N  // <- here
#include "../headers/own_text_command.h"

int cap(void)
{
  return 3;
}

int main(void)
{
  [[maybe_unused]] int v = cap();
  CERASTES_CHECK(v == 3);
  return 0;
}

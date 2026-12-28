// expect: rejected cerastes-unsupported_annotation @ L7
// mode: c23
// c-only: which names a system header holds differ in C++, where more are held
// twin: tests/annotations/own_text_system_name_below.c
// Pins: question 842 (record 0076, "Amended by S18"): a `#define N` above a user include in a file that includes <string.h>, whose `memchr` macro has a parameter `N`: refused, though harmless
#include <string.h>
#define N 16  // <- here
#include "../headers/own_text_guarded.h"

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

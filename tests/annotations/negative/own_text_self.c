// expect: rejected cerastes-unsupported_annotation @ L5
// mode: c23, c++20
// twin: tests/annotations/own_text_includes_first.c
// Pins: question 842 (record 0076, "Amended by S18"): a header that includes the primary file again: the file's `#define` is read above the header's contract
#include "../headers/own_text_self.h"  // <- here
#define N 3

#ifdef OWN_TEXT_SELF_DONE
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
#endif

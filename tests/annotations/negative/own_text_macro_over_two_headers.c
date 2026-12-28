// expect: rejected cerastes-unsupported_annotation @ L5
// mode: c23, c++20
// twin: tests/annotations/own_text_alias_across_headers.c
// Pins: question 842 (record 0076, "Amended by S18"): a header ends inside a contract macro's arguments and a second header closes them, the value written between the includes
#include "../headers/own_text_open_first.h"  // <- here
3
#include "../headers/own_text_close_second.h"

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

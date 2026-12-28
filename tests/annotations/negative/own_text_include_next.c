// expect: rejected cerastes-unsupported_annotation @ L7
// expect: rejected cerastes-unsupported_annotation @ L8
// expect: frontend-warning include_next_in_primary_source_file @ L8
// mode: c23, c++20
// twin: tests/annotations/own_text_last_header_body.c
// Pins: question 842 (record 0076, "Amended by S18"): a header opened by `#include_next`: the last include must be an `#include` (and the `#define` above it is refused)
#define N 3  // <- here
#include_next "../headers/own_text_value.h"  // <- here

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

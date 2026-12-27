// expect: rejected cerastes-unsupported_annotation @ L6
// mode: c++20
// twin: tests/annotations/own_text_extern_c_header.c
// Pins: question 842 (record 0076, "Amended by S18"): an include wrapped in `extern "C" {`
#include <cerastes.h>
extern "C" {  // <- here
#include "../headers/own_text_plain_contract.h"
}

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

// expect: rejected cerastes-unsupported_annotation @ L6
// mode: c23
// c-only: strict C23 hides PATH_MAX without _GNU_SOURCE, and C++ always defines it
// twin: tests/annotations/own_text_feature_header.c
// Pins: question 842 (record 0076, "Amended by S18"): a feature-test macro above the include: a system header defines another value under it, and the user header's `#ifndef` keeps it (1721)
#define _GNU_SOURCE  // <- here
#include "../headers/own_text_path_max.h"

int cap(void)
{
  return 4096;
}

int main(void)
{
  [[maybe_unused]] int v = cap();
  CERASTES_CHECK(v == 4096);
  return 0;
}

// expect: rejected cerastes-unsupported_annotation @ L5
// mode: c23, c++20
// twin: tests/annotations/own_text_config_wrapper.c
// Pins: question 842 (record 0076, "Amended by S18"): a `#define` that removes a header's only contract through `#ifndef`: this file verifies a body that another file's caller does not get
#define QUIET  // <- here
#include "../headers/own_text_quiet.h"

int cap(void)
{
  return 4;
}

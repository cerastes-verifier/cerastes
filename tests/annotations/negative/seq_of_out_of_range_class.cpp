// expect: error conversion @ L12
// expect: error postcondition @ L12
// expect: native-ok
// mode: c++20
// twin: tests/annotations/seq_of_boundaries.c
// Pins: 0074 item 12 (the class counterpart of negative/seq_of_out_of_range.c, line for line): the element constructor `cerastes::seq<signed char>(128)`, one past the limit: the element's `conversion` row and the function's implied `ensures` (item 4), both at the return line, as the C spelling's two; Pre-registered from record 0074 (Part X), before any run: conversion and postcondition at the return line (the original's two lines)
#include <cerastes.h>
#include <stddef.h>

CERASTES_PURE cerastes::seq<signed char> too_big(void)
{
  return cerastes::seq<signed char>(128);  // <- here
}

void use_too_big(void)
    CERASTES_REQUIRES(too_big().size() < 10)
{
}

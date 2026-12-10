// expect: error conversion @ L11
// mode: c23, c++20
// twin: tests/annotations/seq_len_arith.c
// Pins: 0074 item 6 (a bound the program does not state), arithmetic: `len(s) / 2` needs "the length fits size_t"; with no `requires` it is a false alarm by design
// Pre-registered from record 0074 (Part A), before any run: conversion at the return line
#include <cerastes.h>
#include <stddef.h>

CERASTES_PURE size_t half(cerastes_seq(int) s)
{
  return cerastes_seq_len(s) / 2;  // <- here
}

void use_half(void)
{
  CERASTES_CHECK(half(cerastes_seq_empty(int)) == 0);
}

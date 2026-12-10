// expect: error conversion @ L11
// mode: c23, c++20
// twin: tests/annotations/seq_len_return.c
// Pins: 0074 item 6, a `return`: as seq_len_arith_unbounded.c
// Pre-registered from record 0074 (Part A), before any run: conversion at the return line
#include <cerastes.h>
#include <stddef.h>

CERASTES_PURE size_t length_of(cerastes_seq(int) s)
{
  return cerastes_seq_len(s);  // <- here
}

void use_length(void)
{
  CERASTES_CHECK(length_of(cerastes_seq_empty(int)) == 0);
}

// expect: error conversion @ L17
// mode: c23, c++20
// twin: tests/annotations/seq_len_argument.c
// Pins: 0074 item 6, an argument: as seq_len_arith_unbounded.c
// Pre-registered from record 0074 (Part A), before any run: conversion at the return line (the call)
#include <cerastes.h>
#include <stddef.h>

CERASTES_PURE size_t same(size_t n)
    CERASTES_ENSURES(r, r == n)
{
  return n;
}

CERASTES_PURE size_t through(cerastes_seq(int) s)
{
  return same(cerastes_seq_len(s));  // <- here
}

void use_through(void)
{
  CERASTES_CHECK(through(cerastes_seq_empty(int)) == 0);
}

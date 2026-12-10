// expect: error conversion @ L11
// mode: c23, c++20
// twin: tests/annotations/seq_len_cast.c
// Pins: 0074 item 6, a conversion: `(unsigned long long)len(s)` (no second narrowing: one row)
// Pre-registered from record 0074 (Part A), before any run: conversion at the return line
#include <cerastes.h>
#include <stddef.h>

CERASTES_PURE unsigned long long wide(cerastes_seq(int) s)
{
  return (unsigned long long)cerastes_seq_len(s);  // <- here
}

void use_wide(void)
{
  CERASTES_CHECK(wide(cerastes_seq_empty(int)) == 0);
}

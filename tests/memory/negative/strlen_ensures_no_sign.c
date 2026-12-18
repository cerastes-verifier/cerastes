// expect: error conversion @ L12
// mode: c23, c++20
// twin: tests/memory/verifast/strlen.c
// Pins: strlen.c (Audit P S3), a dropped conjunct: without `0 <= r` before the cast `(size_t)r` the `int` result may be negative, and the cast is a conversion that may not fit (record 0022 items 1 and 2); the one error is `conversion` at the `ensures` clause
// Pre-registered from the port's own claims (record 0075 Part P), before any run: conversion at the marked line (the auditor's probe of the same edit: `conversion` at the ensures line, 8.3 s, c23)
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

int vf_strlen(const char *s)
    CERASTES_REQUIRES(cerastes_string(s) && cerastes_strlen(s) <= INT_MAX)
    CERASTES_ENSURES(r, cerastes_string(s) && (size_t)r == cerastes_strlen(s))  // <- here
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && (size_t)i <= cerastes_strlen(s))
  CERASTES_DECREASES(cerastes_strlen(s) - (size_t)i)
  for (;; i++) {
    if (s[i] == 0) {
      break;
    }
  }
  return i;
}

int main(void)
{
  int n = vf_strlen("Hello, world!");
  CERASTES_CHECK(n == 13);
  (void)n;
  return 0;
}

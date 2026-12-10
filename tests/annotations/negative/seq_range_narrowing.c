// expect: error conversion @ L13
// expect: error postcondition @ L13
// mode: c23, c++20
// twin: tests/annotations/seq_range_to_seq.c
// Pins: 0074 items 4 and 7: a range function into `S(signed char)` from `const int *`: the element conversion row
// Pre-registered from record 0074 (Part A), before any run: conversion at the return line; corrected before its first run (question 160, il-analyst report 3): one cause gives two native errors at the same line, the element's `conversion` row and the function's own implied `ensures` (item 4, `sq_in(result, lo, hi)`, category `postcondition`, proved with the body), so both are expected there (their line moved down by the added expect line); the caller's `check` that failed as a cascade is removed so that the file names one cause
#include <cerastes.h>
#include <stddef.h>

CERASTES_PURE cerastes_seq(signed char) first_of(const int *a, int n)
    CERASTES_REQUIRES(0 < n && cerastes_reads_range(a, n))
{
  return cerastes_seq_of(signed char, a[n - 1]);  // <- here
}

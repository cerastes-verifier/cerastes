// expect: error conversion @ L12
// expect: error postcondition @ L12
// mode: c23, c++20
// twin: tests/annotations/seq_of_boundaries.c
// Pins: 0074 item 4: an element that is an unconstrained `int` for a `signed char` sequence
// Pre-registered from record 0074 (Part A), before any run: conversion at the return line; corrected before its first run (question 160, il-analyst report 3): one cause gives two native errors at the same line, the element's `conversion` row and the function's own implied `ensures` (item 4, `sq_in(result, lo, hi)`, category `postcondition`, proved with the body), so both are expected there (their line moved down by the added expect line); the caller's `check` that failed as a cascade is removed so that the file names one cause; a first run said "nothing to verify" for the file without a caller (a `pure` function is verified only when something with a body or a contract names it), so an ordinary function names it in a `requires`, which proves nothing and cannot fail (a second correction, appended below the code: no line moves)
#include <cerastes.h>
#include <stddef.h>

CERASTES_PURE cerastes_seq(signed char) from_int(int x)
{
  return cerastes_seq_of(signed char, x);  // <- here
}

void use_from_int(void)
    CERASTES_REQUIRES(cerastes_seq_len(from_int(0)) < 10)
{
}

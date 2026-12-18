// expect: error permission @ L11
// mode: c23
// c-only: a string literal has type char[4] in C and const char[4] in C++
// twin: tests/memory/lit_ptr_local_init.c
// Pins: `*("abc" + 1) = c`: as lit_write_star_literal_c.c (corrected the same way; the file was lit_reject_store_deref_offset_c.c)
// Pre-registered from record 0075 item 10 (j) (Audit C1's d/w2.c) (Part C1), before any run: rejected cerastes-unsupported_expression at the marked line; now error permission at the marked line
#include <cerastes.h>
#include <stddef.h>
void put(char c)
{
  *("abc" + 1) = c;  // <- here
}

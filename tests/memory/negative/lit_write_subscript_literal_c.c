// expect: error permission @ L11
// mode: c23
// c-only: a string literal has type char[4] in C and const char[4] in C++
// twin: tests/memory/lit_ptr_local_init.c
// Pins: `"abc"[1] = c`: the subscript form of the same store (a subscript is a read-only element address of the literal): permission, "writes to a string literal" (UNCERTAIN: it may instead be refused like the two indirection forms, then the expectation becomes `rejected` under question 160 with that reason)
// Pre-registered from record 0075 item 10 (j) (Part C1), before any run: permission at the marked line
#include <cerastes.h>
#include <stddef.h>
void put(char c)
{
  "abc"[1] = c;  // <- here
}

// expect: rejected cerastes-string @ L14
// mode: c23, c++20
// twin: tests/memory/heap_char_calloc_empty_string.c
// Pins: 0075 item 16 (e) (positive identification of the root): the allocation as the string argument itself, `strlen((char *)calloc(n, 1))`, is a call's result, not a named buffer: refused at the call, home M8 (as str_reject_arg_call_result.c); the root is only the initializer of a declared pointer local
// Pre-registered from record 0075 item 16 ("Amended before H's code"), before any run; rejected cerastes-string at the marked line; UNSURE: the tag and the line (the refusal may come from the allocation's discarded-result rule first: `cerastes-unsupported_expression` at the same line)
#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>
#include <string.h>

int f(int n)
    CERASTES_REQUIRES(1 <= n && n <= 100)
{
  size_t len = strlen((char *)calloc(n, 1));  // <- here
  return (int)len;
}

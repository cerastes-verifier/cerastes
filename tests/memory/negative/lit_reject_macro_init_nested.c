// expect: rejected cerastes-unsupported_declaration @ L10
// mode: c23, c++20
// twin: tests/memory/lit_macro_user_array_init.c
// Pins: a macro that expands to another macro (`#define OUTER INNER`) as a file-scope array initializer: refused at the declaration
// Pre-registered from record 0075 item 2 and question 637 (Part A's array initializers share the written-literal predicate; edg-backend-c2's probe pa/m5.c (a)) (Part C1), before any run: rejected cerastes-unsupported_declaration at the marked line (tag and line to be confirmed by the first run)
#include <cerastes.h>
#include <stddef.h>
#define INNER "in"
#define OUTER INNER
char a[] = OUTER;  // <- here
int main(void)
{
  return a[0];
}

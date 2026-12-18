// expect: rejected cerastes-unsupported_declaration @ L9
// mode: c23, c++20
// twin: tests/memory/lit_macro_user_array_init.c
// Pins: a macro whose body has a comment between two literals (`#define CMT "c" /* x */ "d"`) as a file-scope array initializer: refused at the declaration (the text is not exactly quoted literals)
// Pre-registered from record 0075 item 2 and question 637 (Part A's array initializers share the written-literal predicate; edg-backend-c2's probe pa/m5.c (c)) (Part C1), before any run: rejected cerastes-unsupported_declaration at the marked line (tag and line to be confirmed by the first run)
#include <cerastes.h>
#include <stddef.h>
#define CMT "c" /* x */ "d"
char c[] = CMT;  // <- here
int main(void)
{
  return c[0];
}

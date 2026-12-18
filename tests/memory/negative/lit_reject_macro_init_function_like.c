// expect: rejected cerastes-unsupported_declaration @ L9
// mode: c23, c++20
// twin: tests/memory/lit_macro_user_array_init.c
// Pins: a function-like macro used as a file-scope array initializer, `char g[] = MSG(1);`: the literal is in the macro's body, not a written object-like macro of the program: refused at the declaration
// Pre-registered from record 0075 item 2 and question 637 (Part A's array initializers share the written-literal predicate; edg-backend-c2's probe pa/m3.c) (Part C1), before any run: rejected cerastes-unsupported_declaration at the marked line (tag and line to be confirmed by the first run)
#include <cerastes.h>
#include <stddef.h>
#define MSG(x) "fn"
char g[] = MSG(1);  // <- here
int main(void)
{
  return g[0];
}

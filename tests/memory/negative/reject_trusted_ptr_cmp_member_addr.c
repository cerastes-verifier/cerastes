// expect: rejected cerastes-unsupported_expression @ L17
// mode: c23, c++20
// twin: tests/memory/trusted_ptr_cmp_same_root.c
// Pins: 0037 item 12 as amended in M4.6 session 9 (question 663): a member address is not same-root: `&s->a == &s->b` compares the addresses of two members of one object, not a bare parameter with element offsets. The encoder already refuses the address of a member in a contract (`unsupported_expression`, taking an address in a contract, read off frozen/base: probe on the baseline), so the rule is never reached and the pin holds the combined outcome: refused at that line
// Pre-registered from decision 0037 item 12 as amended in M4.6 session 9 (question 663, the second build: orderings, same-root, frame tie, chain exception), before any run on the new binary: rejected cerastes-unsupported_expression at the marked comparison, both modes, and nothing else printed
#include <cerastes.h>
#include <stdbool.h>
#include <stddef.h>

struct S {
  char a;
  char b;
};

bool apart(struct S *s)
    CERASTES_REQUIRES(cerastes_owns(*s))
    CERASTES_ENSURES(r, cerastes_owns(*s) && r == (&s->a == &s->b));  // <- here

int f(void)
    CERASTES_ENSURES(r, r == 0)
{
  struct S s = {0, 0};
  bool t = apart(&s);
  if (t) {
    return 1;
  }
  return 0;
}

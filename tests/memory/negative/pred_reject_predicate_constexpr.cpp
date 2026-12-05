// expect: rejected cerastes-predicate @ L12
// mode: c++20
// twin: tests/memory/pred_create_dispose.c
// Pins: 0069 item 1 (home M7, as the encoder's text names it: a `constexpr` predicate); audit A should-fix 2 (`judge_predicate`, constexpr); the template, member and lambda forms of item 1 are refused before the predicate rule by older tests (a template: tests/annotations/negative/template_predicate_returns_int.cpp and the `unsupported_declaration` templates; a lambda: EDG #1835 for the attribute; a member: the unsupported struct rules), so no pin of their own
// Pre-registered from record 0069 item 1 and audit A should-fix 2, before any run; the tag `predicate` at the predicate, once (C++ only: `constexpr` is C++, and C23's `constexpr` is a different feature)
#include <cerastes.h>

struct cell {
  int x;
};

[[cerastes::predicate]] constexpr bool constexpr_cell(struct cell *c)  // <- here
{
  return cerastes_owns_block(c);
}

void use(struct cell *c)
    CERASTES_REQUIRES(constexpr_cell(c))
{
  (void)c;
}

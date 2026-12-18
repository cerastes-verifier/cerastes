// expect: rejected cerastes-string @ L15
// mode: c++20
// twin: tests/memory/lit_defarg_explicit.cpp
// Pins: a default that is a CALL on a literal (= id("abc")): the tree is shared by the calls that use the default, so keying a block by the call node would not tell them apart; the refusal keys on the front end's flag of the call's operand. the front end gives every call that uses the default the same node (a default `= id("abc")` the same tree), so it would be one block for every call while C++ evaluates the default at each call and leaves it unspecified whether successive evaluations give one object ([dcl.fct.default]/9, [lex.string]/9): `g() == g()` verified on frozen/c1 (Audit C1's B1). Refused (M8) at the call that evaluates the default; the text is "a string literal in a default argument (each call may evaluate it to another object: M8, record 0075 item 10 (g))" (not checked by the harness: rejtexts.py)
// Pre-registered from record 0075 item 10 (g) (Audit C1's p/a4f_defarg_call.cpp) (Part C1), before any run: rejected cerastes-unsupported_expression at the call that uses the default (UNCERTAIN: tag and line). CORRECTED under question 160 (first run on frozen/c1b, report 2 of test-mutator-c4): the refusal is reported at the declaration's default argument, the line of the literal (marked), not at the call; the tag is cerastes-unsupported_expression for a bodiless function with no contract on the parameter and cerastes-string for the others (a string parameter's contract); the harness checks tag and line only
#include <cerastes.h>
#include <stddef.h>
const char *id(const char *p)
    CERASTES_REQUIRES(cerastes_reads_range(p, 4))
    CERASTES_ENSURES(r, cerastes_reads_range(p, 4) && r == p)
{
  return p;
}

const char *g(const char *p = id("abc"))  // <- here
    CERASTES_REQUIRES(cerastes_reads_range(p, 4))
    CERASTES_ENSURES(r, cerastes_reads_range(p, 4) && r == p)
{
  return p;
}

int main()
{
  const char *a = g();
  return a == nullptr ? 1 : 0;
}

// expect: rejected spec_only_redeclares @ L18
// expect: frontend-warning implicit_func_decl @ L15
// expect: frontend-warning decl_incompatible_with_previous_use @ L18
// expect: native-ok
// mode: c23
// twin: tests/annotations/lemma_dbl_twice.c
// Pins: 0074 items 14 (iv) and 16 (b): a lemma that calls a lemma defined after it reaches an implicit real declaration of `b`, and the lemma `b` is then the front end's error spec_only_redeclares at its declarator (mutual recursion cannot be written without a prototype, which EDG refuses)
// Pre-registered from record 0074 (Part L), before any run: one rejection `cerastes-ghost` at the marked lines (a lemma that calls a lemma defined after it (mutual recursion cannot be written without a prototype, which EDG refuses; in C the call reaches an implicit real declaration of `b`, a name the lemma `b` then shares: the edg-backend's report 1.7, R3 and R13)). UNSURE: (a) in C23 EDG accepts the call with two warnings (`implicit_func_decl` at the call, `decl_incompatible_with_previous_use` at the second lemma), read from the edg-backend's probe s01, not run by me; (b) the cerastes refusal's line (the call's, or the second lemma's: R3 reports a name declared elsewhere at the lemma's declarator). the first run may correct an expect line by hand (question 160) with the reason written in this header.
#include <cerastes.h>
#include <stddef.h>

CERASTES_LEMMA(void a(int x)
    CERASTES_REQUIRES(0 <= x)
{
  b(x);  // <- here
})

CERASTES_LEMMA(void b(int x)  // <- here2
    CERASTES_REQUIRES(0 <= x)
{
})

int keep(int x)
{
  return x;
}

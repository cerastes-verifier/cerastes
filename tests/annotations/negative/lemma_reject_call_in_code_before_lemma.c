// expect: rejected spec_only_redeclares @ L16
// expect: frontend-warning implicit_func_decl @ L13
// expect: frontend-warning decl_incompatible_with_previous_use @ L16
// mode: c23
// twin: tests/annotations/lemma_dbl_twice.c
// Pins: 0074 items 14 (iv) and 16 (b): in C23 a call of the lemma's name before its definition declares an implicit real function, and the lemma that follows is then the front end's error spec_only_redeclares at its declarator (before the merged fork cerastes's uniqueness rule, now a second net, refused it)
// Pre-registered from record 0074 item 16 (session 4, settled before Part L's code), before any run: one rejection `cerastes-ghost` at the marked lines (a real call of a lemma's name in code before the lemma's definition (item 16 (b): in C23 EDG declares an implicit real function `lem` at the call, a warning only, and the lemma then shares its name; the name is not unique over the IL)). UNSURE: (a) the two EDG warnings and their lines are the edg-backend's probes s01 and u01 (read from its report, not run by me): `implicit_func_decl` at the call, `decl_incompatible_with_previous_use` at the lemma; (b) the cerastes refusal (R3, S1) is at the lemma's line, the second one; the call in `use` names the implicit real routine, which is not a use of the lemma. the first run may correct an expect line by hand (question 160) with the reason written in this header.
#include <cerastes.h>
#include <stddef.h>

void use(int x)
{
  lem(x);  // <- here
}

CERASTES_LEMMA(void lem(int x)  // <- here2
    CERASTES_REQUIRES(0 <= x)
{
})

int keep(int x)
{
  return x;
}

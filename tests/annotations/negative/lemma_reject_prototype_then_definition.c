// expect: rejected spec_only_bad_form @ L11
// expect: rejected spec_only_redeclares @ L12
// expect: native-ok
// mode: c23, c++20
// twin: tests/annotations/lemma_dbl_twice.c
// Pins: 0074 item 16: a lemma prototype followed by its definition (the only way to write mutual recursion; record 0074 cold-read-2 should-fix 5: refused, M8): EDG refuses the prototype (a function declaration is not `G`'s one function definition) and then the definition (it declares the name again)
// Pre-registered from record 0074 (Part L), before any run: rejections `spec_only_bad_form, spec_only_redeclares` at the marked lines (a lemma prototype followed by its definition (the only way to write mutual recursion; record 0074 cold-read-2 should-fix 5: refused, M8): EDG refuses the prototype (a function declaration is not `G`'s one function definition) and then the definition (it declares the name again)). UNSURE: the two EDG tags and lines are the edg-backend's probe q02 (#3617 at the prototype, #3618 at the definition), read from its report, not run by me; both modes agree. the first run may correct an expect line by hand (question 160) with the reason written in this header.
#include <cerastes.h>
#include <stddef.h>

CERASTES_LEMMA(void mu(int x))  // <- here
CERASTES_LEMMA(void mu(int x) { })  // <- here2

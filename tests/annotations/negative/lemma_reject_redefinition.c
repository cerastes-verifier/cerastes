// expect: rejected already_defined_with_pos @ L12
// expect: rejected spec_only_redeclares @ L12
// expect: native-ok
// mode: c23, c++20
// twin: tests/annotations/lemma_dbl_twice.c
// Pins: 0074 item 16: two lemmas of one name (item 16: a name nothing else declares, a lemma included): EDG refuses the second definition twice (it is defined already, and spec-only code cannot redeclare)
// Pre-registered from record 0074 (Part L), before any run: rejections `already_defined_with_pos, spec_only_redeclares` at the marked line (two lemmas of one name (item 16: a name nothing else declares, a lemma included): EDG refuses the second definition twice (it is defined already, and spec-only code cannot redeclare)). UNSURE: none: both EDG errors (#3369 `already_defined_with_pos`, #3618 `spec_only_redeclares`) at the second definition are what the edg-backend-l3 probe printed. the first run may correct an expect line by hand (question 160) with the reason written in this header.
#include <cerastes.h>
#include <stddef.h>

CERASTES_LEMMA(void rd(int x) { })
CERASTES_LEMMA(void rd(int x) { })  // <- here

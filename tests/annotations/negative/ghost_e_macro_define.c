// expect: frontend-error cerastes-annotation_macro_changed @ L9
// expect: native-ok
// mode: c23, c++20
// twin: tests/annotations/seq_empty.c
// Mutation of the twin: the attribute name `ghost` (the one `CERASTES_GHOST` and `CERASTES_LEMMA` write) is defined as a macro after the include: `[[cerastes::ghost(...)]]` would then name another attribute.
// Pins: 0074 item 13 (M4.5f3 Part E: `ghost` joins `is_protected_macro_name`, record 0008 item 2 and 0011 item 2): a `#define` of the attribute name `ghost`, outside the real header, is `annotation_macro_changed` at the directive; stays after Parts G and L
// Pre-registered from record 0074 (Part E), before any run: one frontend-error at the directive; no EDG redefinition warning (`ghost` is not defined before, unlike seq_macro_define_ghost.c's `CERASTES_GHOST`); the first run may correct the form of the line (a warning line to list) with the reason written here (question 160)
#include <cerastes.h>
#define ghost x

int half(int x) CERASTES_REQUIRES(x >= 0);

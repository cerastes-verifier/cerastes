// expect: frontend-error cerastes-annotation_macro_changed @ L10
// expect: frontend-warning bad_macro_redef @ L10
// expect: native-ok
// mode: c23, c++20
// twin: tests/annotations/seq_empty.c
// Mutation of the twin: the macro `CERASTES_LEMMA(...)` is redefined (to what another compiler reads, the anchor alone (record 0074 item 13), but not what the front end reads) after the include.
// Pins: 0074 items 1, 2 and 13 (the sequence names join `annotation_macro_changed`'s protected list, record 0008 item 2 and 0011 item 2): a `#define` or `#undef` of a name the sequence surface or the ghost macros depend on, outside the real header, is `annotation_macro_changed` at the directive
// Pre-registered from record 0074 (Part A), before any run: one frontend-error at the directive, with EDG's redefinition warning at the same line
#include <cerastes.h>
#define CERASTES_LEMMA(...) CERASTES_LEMMA_ANCHOR_

int half(int x) CERASTES_REQUIRES(x >= 0);

// expect: frontend-error cerastes-annotation_macro_changed @ L8
// mode: c23, c++20
// twin: tests/annotations/seq_empty.c
// Mutation of the twin: the operation macro `cerastes_seq_take` is undefined after the include.
// Pins: 0074 items 1, 2 and 13 (the sequence names join `annotation_macro_changed`'s protected list, record 0008 item 2 and 0011 item 2): a `#define` or `#undef` of a name the sequence surface or the ghost macros depend on, outside the real header, is `annotation_macro_changed` at the directive
// Pre-registered from record 0074 (Part A), before any run: one frontend-error at the directive
#include <cerastes.h>
#undef cerastes_seq_take

int half(int x) CERASTES_REQUIRES(x >= 0);

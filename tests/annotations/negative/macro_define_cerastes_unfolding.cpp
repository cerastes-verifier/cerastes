// expect: frontend-error cerastes-annotation_macro_changed @ L7
// expect: frontend-warning bad_macro_redef @ L7
// twin: tests/annotations/contracts/requires_decl.cpp
// Mutation of the twin: the macro `cerastes_unfolding(P, e)` is defined after the include.
// Pins: 0069 item 11 (the four protected names join `annotation_macro_changed`'s list, record 0008 item 2 and 0011 item 2): the macro `cerastes_unfolding(P, e)` is a protected name, so a `#define` of it after the include is `annotation_macro_changed` at the `#define`
#include <cerastes.h>
#define cerastes_unfolding(P, e) 0  // <- here

int half(int x) CERASTES_REQUIRES(x >= 0);

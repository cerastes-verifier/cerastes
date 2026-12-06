// expect: frontend-error cerastes-annotation_macro_changed @ L7
// expect: native-ok
// twin: tests/annotations/contracts/requires_decl.cpp
// Mutation of the twin: the function `cerastes_unfolding_` that the macro expands to is defined after the include.
// Pins: 0069 item 11 (the four protected names join `annotation_macro_changed`'s list, record 0008 item 2 and 0011 item 2): the function `cerastes_unfolding_` that the macro expands to is a protected name, so a `#define` of it after the include is `annotation_macro_changed` at the `#define`
#include <cerastes.h>
#define cerastes_unfolding_ 1  // <- here

int half(int x) CERASTES_REQUIRES(x >= 0);

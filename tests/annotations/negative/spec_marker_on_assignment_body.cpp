// expect: frontend-error cerastes-spec_marker_on_special_member @ L10
// expect: native-ok
// twin: tests/annotations/spec_functions/spec_marker_first_declaration.cpp
// Mutation of the twin: the marker on an assignment operator with a body (the defaulted one is the front end's error since commit P).
// Pins: 0006 item 10: the `operator=` branch of spec_marker_on_special_member (Audit B; owed by the pin move 10)
#include <cerastes.h>

struct S {
  int a;
  CERASTES_PURE S& operator=(const S&) { return *this; }  // <- here
};

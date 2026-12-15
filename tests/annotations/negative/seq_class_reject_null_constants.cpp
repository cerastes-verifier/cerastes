// expect: rejected no_constructor_for_conversion @ L13
// expect: rejected no_constructor_for_conversion @ L14
// expect: rejected no_constructor_for_conversion @ L15
// expect: rejected no_matching_operator_function @ L16
// mode: c++20
// twin: tests/annotations/seq_class_empty.cpp
// Pins: 0074 item 12 (c) (the header's constructors take no null constant: `f(NULL)`, `f(nullptr)`, `f(0)`, `s == nullptr` are compile errors in the front end, g++ and clang++ alike; not native-ok for that reason): a null constant never converts to a sequence, so no pointer reaches the verifier as one
// Pre-registered from record 0074 (Part X), before any run: four front-end rejections (EDG #415 no_constructor_for_conversion for the three calls, #349 no_matching_operator_function for the comparison: measured with the P92b wrapper header, the `note` lines that follow the last error are not errors)
#include <cerastes.h>
#include <stddef.h>

CERASTES_PURE int f(cerastes::seq<int> s) { return s.size() == 0 ? 0 : 1; }
CERASTES_PURE int use_null(void) { return f(NULL); }  // <- here
CERASTES_PURE int use_nullptr(void) { return f(nullptr); }  // <- here
CERASTES_PURE int use_zero(void) { return f(0); }  // <- here
CERASTES_PURE bool use_equal(cerastes::seq<int> s) { return s == nullptr; }  // <- here

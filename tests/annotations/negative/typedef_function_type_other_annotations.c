// expect: frontend-error wrong_entity_for_attribute @ L8
// expect: frontend-error wrong_entity_for_attribute @ L10
// expect: frontend-error wrong_entity_for_attribute @ L12
// twin: tests/annotations/requires_on_typedef.cpp
// Pins: record 0076 item 12: only `requires` and `ensures` have the flag: `decreases`, `pure` and `predicate` on a typedef of a function type stay refused
#include <cerastes.h>

typedef int measured_fn(int x) CERASTES_DECREASES(x);  // <- here

typedef int pure_fn(int x) [[cerastes::pure]];  // <- here

typedef int predicate_fn(int x) [[cerastes::predicate]];  // <- here

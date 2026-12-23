// expect: rejected cerastes-contract_not_after_parameters @ L13
// expect: rejected cerastes-contract_not_after_parameters @ L13
// twin: tests/memory/contract_each_declarator.cpp
// Mutation of the twin: the contract of the declaration of two functions is written in front of it (the `[[cerastes::...]]` spelling), the same as
// `aa`'s earlier one; `bb` has only `ensures(true)` behind its parameter list.  Two errors, the leading `requires` and `ensures`.
// Pins: decision 0007, amendment (2026-12-23, M5b), question 1010.  Unsound before the fork fix 76cfd06573: `bb` lost the leading contract without
// a diagnostic, and this file was reported as verified, with `caller` passing `g == 0` to `bb`.
#include <cerastes.h>

int g;

void aa() [[cerastes::requires(cerastes::owns(::g) && ::g > 0)]] [[cerastes::ensures(cerastes::owns(::g))]];
[[cerastes::requires(cerastes::owns(::g) && ::g > 0)]] [[cerastes::ensures(cerastes::owns(::g))]] void aa(), bb() [[cerastes::ensures(true)]];  // <- here

void caller() [[cerastes::requires(cerastes::owns(::g))]] [[cerastes::ensures(cerastes::owns(::g))]]
{
  g = 0;
  bb();
}

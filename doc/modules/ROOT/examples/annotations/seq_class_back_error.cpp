// expect: error overflow @ L11
// mode: c++20
// back() is the last element, index size() - 1: on a sequence that may be empty the unsigned subtraction goes below zero, and that row fails (the length is bounded above, so the length's own row holds).
// Derived from tests/annotations/negative/seq_class_back_empty.cpp.
// tag::source[]
#include <cerastes.h>

CERASTES_PURE int last_element(cerastes::seq<int> s)
    CERASTES_REQUIRES(s.size() < 1000000)
{
  return s.back();
}
// end::source[]

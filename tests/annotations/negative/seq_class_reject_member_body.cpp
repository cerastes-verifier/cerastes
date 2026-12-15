// expect: rejected cerastes-unsupported_declaration @ L13
// expect: rejected cerastes-sequence @ L20
// expect: native-ok
// mode: c++20
// twin: tests/annotations/seq_class_size.cpp
// Pins: 0074 item 12 (home M7): a member of the header's class given a body by the user (`size()` defined out of class): the routine is `defined`, not the header's declaration: the call is refused, never read as `_len`
// Pre-registered from record 0074 (Part X), before any run: one rejection `sequence` at the call `s.size()` (the line of the use). Corrected after the first look at frozen/x2 (question 160): x2 also refuses the user's out-of-class body itself, `unsupported_declaration` (decision 0012: a body for a template member is not supported) at its opening brace, a correct and intended refusal, so that line is added and the line numbers shift by one
#include <cerastes.h>
#include <stddef.h>

template <class T>
decltype(sizeof 0) cerastes::seq<T>::size() const noexcept
{  // <- here
  return 0;
}

CERASTES_PURE bool has_body(cerastes::seq<int> s)
    CERASTES_ENSURES(r, r)
{
  return s.size() == 0;  // <- here
}

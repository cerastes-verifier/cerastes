// expect: rejected cerastes-unsupported_declaration @ L24
// expect: rejected cerastes-unsupported_declaration @ L25
// expect: rejected cerastes-unsupported_declaration @ L28
// expect: rejected cerastes-unsupported_declaration @ L32
// expect: rejected cerastes-unsupported_declaration @ L40
// expect: rejected cerastes-unsupported_declaration @ L41
// expect: rejected cerastes-unsupported_declaration @ L44
// expect: rejected cerastes-unsupported_declaration @ L48
// expect: rejected cerastes-unsupported_declaration @ L56
// expect: rejected cerastes-unsupported_declaration @ L57
// expect: rejected cerastes-unsupported_declaration @ L60
// expect: rejected cerastes-unsupported_declaration @ L64
// expect: rejected cerastes-unsupported_declaration @ L71
// expect: rejected cerastes-unsupported_declaration @ L75
// expect: native-ok
// mode: c++20
// twin: tests/annotations/seq_class_empty.cpp
// Pins: 0074 item 12 (home M7; a user's own class is simply not the header's, it keeps today's refusal of a class by value in a `pure` function): `other::seq<int>` (another namespace), `cerastes::seq2<int>` (a template the user adds to the header's namespace), `cerastes::seq<T*>`'s partial specialization (a user template that is not the header's primary) and a class derived from `cerastes::seq<int>`
// Pre-registered from record 0074 (Part X), before any run: four rejections `unsupported_declaration` ("a pure function takes or returns a struct by value", the rule of decision 0044 item 4 that predates the class), one per function (edg-backend-x report 1 section 2: "the user's own `seq` is simply not ours and keeps today's rules"; provisional until its report 2: a different tag for the derived class is a question-160 candidate). Corrected after the first look at frozen/x2 (question 160): the reader also refuses each of the user's own class templates at its declaration (`a template`, `a class template`, the member template: decision 0012, 14 lines in all), a correct and intended refusal that precedes the use; the four pre-registered use lines are L32, L48, L64 and L75 now that ten expect lines were added
#include <cerastes.h>
#include <stddef.h>

namespace other {
template <class T>  // <- here
class seq  // <- here
{
public:
  decltype(sizeof 0) size() const noexcept;  // <- here
};
} // namespace other

CERASTES_PURE int in_other_namespace(other::seq<int> s)  // <- here
    CERASTES_ENSURES(r, r == 0)
{
  (void)s;
  return 0;
}

namespace cerastes {
template <class T>  // <- here
class seq2  // <- here
{
public:
  decltype(sizeof 0) size() const noexcept;  // <- here
};
} // namespace cerastes

CERASTES_PURE int in_cerastes_namespace(cerastes::seq2<int> s)  // <- here
    CERASTES_ENSURES(r, r == 0)
{
  (void)s;
  return 0;
}

namespace cerastes {
template <class T>  // <- here
class seq<T*>  // <- here
{
public:
  decltype(sizeof 0) size() const noexcept;  // <- here
};
} // namespace cerastes

CERASTES_PURE int partial_specialization(cerastes::seq<int*> s)  // <- here
    CERASTES_ENSURES(r, r == 0)
{
  (void)s;
  return 0;
}

struct derived : cerastes::seq<int>  // <- here
{
};

CERASTES_PURE int from_derived(derived d)  // <- here
    CERASTES_ENSURES(r, r == 0)
{
  (void)d;
  return 0;
}

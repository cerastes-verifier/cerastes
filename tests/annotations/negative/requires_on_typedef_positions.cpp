// expect: frontend-error wrong_entity_for_attribute @ L13
// expect: frontend-error wrong_entity_for_attribute @ L17
// expect: frontend-error wrong_entity_for_attribute @ L22
// expect: frontend-error wrong_entity_for_attribute @ L31
// expect: frontend-error wrong_entity_for_attribute @ L36
// expect: frontend-error wrong_entity_for_attribute @ L38
// expect: frontend-warning set_but_not_used @ L23
// expect: native-ok
// twin: tests/annotations/requires_on_typedef.cpp
// Pins: record 0076 item 12: a contract on a typedef of a pointer to a function, on a member, block-scope or template typedef, on a declaration with two names and on a parenthesized declarator stays refused by the front end
#include <cerastes.h>

typedef int (*pointer_fn)(int x) CERASTES_REQUIRES(x >= 0);  // <- here

struct holder
{
  typedef int member_fn(int x) CERASTES_REQUIRES(x >= 0);  // <- here
};

void block()
{
  typedef int block_fn(int x) CERASTES_REQUIRES(x >= 0);  // <- here
  block_fn *q = nullptr;
  (void)q;
}


template <class T>
struct templated
{
  typedef int template_fn(T x) CERASTES_REQUIRES(x >= 0);  // <- here
};

templated<int>::template_fn *instance = nullptr;

typedef int first_of_two(int x) CERASTES_REQUIRES(x >= 0), second_of_two(int);  // <- here

typedef int (in_parentheses)(int x) CERASTES_REQUIRES(x >= 0);  // <- here

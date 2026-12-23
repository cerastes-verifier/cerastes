// expect: rejected cerastes-unsupported_declaration @ L17
// expect: rejected cerastes-unsupported_declaration @ L21
// expect: rejected cerastes-unsupported_declaration @ L23
// expect: rejected cerastes-unsupported_declaration @ L33
// expect: rejected cerastes-unsupported_declaration @ L35
// expect: rejected cerastes-call_without_contract @ L39
// mode: c23, c++20
// twin: tests/memory/fnptr_ct_typedef_twice.c
// Pins: record 0076 item 12 (M8): a function declared through a contract type: only declared and called, beside its own prototype with a contract, before and after a plain definition, and through a second typedef name
#include <cerastes.h>

typedef int limit_fn(int x)
    CERASTES_ENSURES(r, r >= 0);

typedef limit_fn alias_fn;

limit_fn only_declared;  // <- here

int beside_prototype(int x)
    CERASTES_ENSURES(r, r == x);
limit_fn beside_prototype;  // <- here

limit_fn before_definition;  // <- here
int before_definition(int x)
{
  return x < 0 ? 0 : x;
}

int after_definition(int x)
{
  return x < 0 ? 0 : x;
}
limit_fn after_definition;  // <- here

alias_fn through_alias;  // <- here

int use(void)
{
  return only_declared(1) > 0;
}

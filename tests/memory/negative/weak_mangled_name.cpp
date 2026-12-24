// expect: rejected cerastes-unsupported_declaration @ L6
// twin: tests/memory/static_local_counter.c
// Pins: 0076 item 8, question 832: g++ reads the name of `#pragma weak` as a symbol, so the mangled name of `count` makes it weak;
// the front end marks no entity of that name
#include <cerastes.h>
#pragma weak _Z5countv

int count()
{
  return 7;
}
int main()
{
  int r = count();
  CERASTES_CHECK(r == 7);
  return 0;
}

// expect: rejected cerastes-unsupported_declaration @ L8
// mode: c23, c++20
// twin: tests/memory/static_local_counter.c
// Pins: 0076 item 8, question 832: clang expands the macro `F` and makes `count` weak, so that another file's definition replaces
// it; the front end marks no entity `F`
#include <cerastes.h>
#define F count
#pragma weak F

int count(void)
{
  return 7;
}
int main(void)
{
  int r = count();
  CERASTES_CHECK(r == 7);
  return 0;
}

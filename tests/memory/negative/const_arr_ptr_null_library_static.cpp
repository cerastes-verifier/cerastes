// expect: rejected cerastes-unsupported_expression @ L12
// expect: rejected cerastes-unsupported_expression @ L22
// mode: c++20
// twin: tests/memory/const_arr_ptr_null_written.c
// Pins: a computed null that the front end folds wrongly (a library type's size) as an element of a static and of a static local `const` array of pointers is refused: only a written null is taken
// Pre-registered from record 0078 item 7 (Part A) and the ruling on question 2018, before edg-backend-b's build
#include <string>
#include <cerastes.h>

static int g;

static int *const T[2] = {(int *)(sizeof(std::string) - 24), &g};  // <- here

bool files()
{
  int *p = T[0];
  return p == nullptr;
}

bool local_static()
{
  static int *const L[2] = {(int *)(sizeof(std::string) - 24), &g};  // <- here
  int *p = L[0];
  return p == nullptr;
}

int main()
{
  return 0;
}

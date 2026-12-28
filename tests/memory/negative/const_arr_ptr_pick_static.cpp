// expect: rejected cerastes-unsupported_expression @ L13
// expect: rejected cerastes-unsupported_expression @ L23
// mode: c++20
// twin: tests/memory/const_arr_ptr_pick_written.c
// Pins: an address that the front end picked by a library type's size as an element of a static and of a static local `const` array of pointers is refused
// Pre-registered from record 0078 item 7 (Part A) and the ruling of question 2018's sibling road, before edg-backend-b's build
#include <string>
#include <cerastes.h>

static int g;
static int h;

static int *const T[2] = {(sizeof(std::string) == 24) ? &g : &h, nullptr};  // <- here

bool files()
{
  int *p = T[0];
  return p == &g;
}

bool local_static()
{
  static int *const L[2] = {(sizeof(std::string) == 24) ? &g : &h, nullptr};  // <- here
  int *p = L[0];
  return p == &g;
}

int main()
{
  return 0;
}

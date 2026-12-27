// expect: rejected cerastes-unsupported_expression @ L20
// expect: rejected cerastes-unsupported_expression @ L27
// mode: c++20
// twin: tests/memory/const_arr_ptr_pick_written.c
// Pins: the same picked address as an element of a frozen local array and of a frozen local structure's array member is refused
// Pre-registered from record 0078 item 7 (Part A) and the ruling of question 2018's sibling road, before edg-backend-b's build
#include <string>
#include <cerastes.h>

static int g;
static int h;

struct s {
  int *p[2];
  int n;
};

bool array()
{
  int *const F[2] = {(sizeof(std::string) == 24) ? &g : &h, nullptr};  // <- here
  int *p = F[0];
  return p == &g;
}

bool member()
{
  const struct s m = {{(sizeof(std::string) == 24) ? &g : &h, &g}, 1};  // <- here
  int *p = m.p[0];
  return p == &g;
}

int main()
{
  return 0;
}

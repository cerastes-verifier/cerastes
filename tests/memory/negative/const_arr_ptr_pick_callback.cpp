// expect: rejected cerastes-unsupported_expression @ L28
// expect: rejected cerastes-unsupported_expression @ L29
// expect: rejected cerastes-unsupported_expression @ L33
// mode: c++20
// twin: tests/memory/const_arr_ptr_pick_written.c
// Pins: a function picked by a library type's size as an element's callback member and as a cell of a matrix of function pointers is refused
// Pre-registered from record 0078 item 7 (Part A) and the ruling of question 2018's sibling road, before edg-backend-b's build
#include <string>
#include <cerastes.h>

static int inc(int x)
{
  return x == 0 ? 1 : 0;
}

static int dec(int x)
{
  return x == 0 ? 2 : 0;
}

typedef int (*fn)(int);

struct cmd {
  int id;
  fn run;
};

static const struct cmd K[2] = {{1, (sizeof(std::string) == 24) ? inc : dec}, {2, dec}};  // <- here
static const fn M[1][2] = {{(sizeof(std::string) == 24) ? inc : dec, dec}};  // <- here

bool element()
{
  return K[0].run == inc;
}

bool matrix()
{
  return M[0][0] == inc;
}

int main()
{
  return 0;
}

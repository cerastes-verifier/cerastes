// expect: rejected cerastes-unsupported_expression @ L24
// expect: rejected cerastes-unsupported_expression @ L25
// expect: rejected cerastes-unsupported_expression @ L26
// expect: rejected cerastes-unsupported_expression @ L27
// expect: rejected cerastes-unsupported_expression @ L41
// expect: rejected cerastes-unsupported_expression @ L46
// mode: c++20
// twin: tests/memory/const_arr_ptr_null_written.c
// Pins: a computed null as a cell of a matrix of function pointers and as an element's callback member is refused
// Pre-registered from record 0078 item 7 (Part A) and the ruling on question 2018, before edg-backend-b's build
#include <string>
#include <cerastes.h>

static int same(int x)
{
  return x;
}

struct ops {
  int (*f)(int);
  int n;
};

static int (*const F[1][2])(int) = {{(int (*)(int))(1 - 1), same}};  // <- here
static int (*const G[1][2])(int) = {{(int (*)(int))(sizeof(std::string) - 24), same}};  // <- here
static const struct ops O[2] = {{(int (*)(int))(1 - 1), 1}, {same, 2}};  // <- here
static const struct ops P[2] = {{(int (*)(int))(sizeof(std::string) - 24), 1}, {same, 2}};  // <- here

bool f()
{
  return F[0][0] == nullptr;
}

bool g()
{
  return G[0][0] == nullptr;
}

bool o()
{
  return O[0].f == nullptr;
}

bool p()
{
  return P[0].f == nullptr;
}

int main()
{
  return 0;
}

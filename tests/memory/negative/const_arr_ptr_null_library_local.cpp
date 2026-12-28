// expect: rejected cerastes-unsupported_expression @ L17
// expect: rejected cerastes-unsupported_expression @ L21
// mode: c++20
// twin: tests/memory/const_arr_ptr_null_written.c
// verify-options: --stdlib=libc++
// Pins: the same computed null as an element of a frozen local array and of an array member of a `const` structure
// Pre-registered from record 0078 item 7 (Part A) and the ruling on question 2018, before edg-backend-b's build. Tied to libc++ (record 0083 item 9): `sizeof(std::string) - 24`, the computed null it pins, is 0 only under libc++ (8 under libstdc++).
#include <string>
#include <cerastes.h>
static int g;

struct s {
  int *p[2];
  int n;
};

static const struct s K = {{(int *)(sizeof(std::string) - 24), &g}, 1};  // <- here

bool frozen()
{
  int *const F[2] = {(int *)(sizeof(std::string) - 24), &g};  // <- here
  int *p = F[0];
  return p == nullptr;
}

bool member()
{
  int *p = K.p[0];
  return p == nullptr;
}

int main()
{
  return 0;
}

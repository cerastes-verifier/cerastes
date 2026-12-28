// expect: rejected cerastes-unsupported_expression @ L16
// expect: rejected cerastes-unsupported_expression @ L17
// expect: rejected cerastes-unsupported_expression @ L18
// twin: tests/memory/null_written_forms.c
// verify-options: --stdlib=libstdc++
// Pins: question 2018: the computed null of null_computed_global_wrong.cpp written with the number of libstdc++, `sizeof(std::string) - 32` (32 there, 24 under libc++). Tied to libstdc++ (record 0083 item 9): the computed null is 0 only there.
#include <array>
#include <string>
#include <cerastes.h>
// 24 bytes for the front end's libc++, 32 for libstdc++: the g++ binary's pointer is `(int*)8`, not null
#define N ((int*)(sizeof(std::string) - 32))

struct S { int* p; int n; };
static int g;

static int* G = N;  // <- here
static S G_member = {N, 1};  // <- here
static int* G_elements[2] = {N, &g};  // <- here

int main()
{
  CERASTES_CHECK(G == nullptr);
  CERASTES_CHECK(G_member.p == nullptr);
  CERASTES_CHECK(G_elements[0] == nullptr);
  return G != nullptr || G_member.p != nullptr || G_elements[0] != nullptr;
}

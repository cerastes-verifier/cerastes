// expect: rejected cerastes-unsupported_expression @ L16
// expect: rejected cerastes-unsupported_expression @ L17
// expect: rejected cerastes-unsupported_expression @ L18
// twin: tests/memory/null_written_forms.c
// verify-options: --stdlib=libc++
// Pins: question 2018: a computed null as the initial value of a global, of a global structure's member and of a global array's element (its own file: a refusal in a function can hide those of the file's objects); each verified on `main`. Tied to libc++ (record 0083 item 9): `sizeof(std::string) - 24`, the computed null it pins, is 0 only under libc++ (8 under libstdc++).
#include <array>
#include <string>
#include <cerastes.h>
// 24 bytes for the front end's libc++, 32 for libstdc++: the g++ binary's pointer is `(int*)8`, not null
#define N ((int*)(sizeof(std::string) - 24))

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

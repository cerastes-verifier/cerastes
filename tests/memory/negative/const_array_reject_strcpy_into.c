// expect: rejected incompatible_param @ L13
// mode: c23, c++20
// twin: tests/memory/const_array_global_int.c
// Pins: strcpy into a const char array: the front end's error for passing const char * to char * (no cerastes row is reached)
// Pre-registered from record 0075 item 11 (c) (Part C2), before any run: rejected (the front end's diagnostic) at the call
#include <cerastes.h>
#include <stddef.h>
#include <string.h>
static const char K[4] = "abc";

int main(void)
{
  strcpy(K, "ab");  // <- here
  return K[0];
}

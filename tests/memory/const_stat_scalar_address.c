// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0078 item 4 (S15, the plan's flip; was `negative/reject_address_of_const_global.c`, 0041 item 2, question 78): the address of a `const` global is the address of its read-only block, and a read through it gives the initializer's value
#include <cerastes.h>

const int G = 5;
int address_of_global(void) { const int *p = &G; return *p; }

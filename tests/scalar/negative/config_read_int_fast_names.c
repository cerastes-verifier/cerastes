// expect: rejected cerastes-config_macro_read @ L15
// expect: rejected cerastes-config_macro_read @ L16
// expect: rejected cerastes-config_macro_read @ L17
// expect: rejected cerastes-config_macro_read @ L18
// expect: rejected cerastes-config_macro_read @ L19
// expect: rejected cerastes-config_macro_read @ L20
// expect: rejected cerastes-config_macro_read @ L21
// expect: rejected cerastes-config_macro_read @ L22
// mode: c23, c++20
// twin: tests/scalar/stdint_fast_types.c
// Pins: question 2027 (Audit E, B3): each of the other eight of the ten names, one function a line, so that each name of the list is refused by itself. Each
// claim is the front end's value or size, so only the refusal fails the test
#include <cerastes.h>

long max32(void) CERASTES_ENSURES(r, r == 2147483647) { return __INT_FAST32_MAX__; }  // <- here
unsigned long umax16(void) CERASTES_ENSURES(r, r == 65535) { return __UINT_FAST16_MAX__; }  // <- here
unsigned long umax32(void) CERASTES_ENSURES(r, r == 4294967295UL) { return __UINT_FAST32_MAX__; }  // <- here
int width16(void) CERASTES_ENSURES(r, r == 16) { return __INT_FAST16_WIDTH__; }  // <- here
int width32(void) CERASTES_ENSURES(r, r == 32) { return __INT_FAST32_WIDTH__; }  // <- here
unsigned long type32(void) CERASTES_ENSURES(r, r == 4) { return sizeof(__INT_FAST32_TYPE__); }  // <- here
unsigned long utype16(void) CERASTES_ENSURES(r, r == 2) { return sizeof(__UINT_FAST16_TYPE__); }  // <- here
unsigned long utype32(void) CERASTES_ENSURES(r, r == 4) { return sizeof(__UINT_FAST32_TYPE__); }  // <- here

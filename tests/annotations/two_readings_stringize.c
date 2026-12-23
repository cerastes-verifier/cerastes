// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0011 item 4 (question 1020), `#` and `##` beside an annotation that is not their operand, and `#` on an annotation macro that is not expanded first (both readings hold the string "CERASTES_CHECK(1)"). The twins: negative/two_readings_stringize_bound.c, negative/two_readings_lemma_stringized.c, negative/two_readings_pure_marker.c, negative/two_readings_command_line.c
// Pre-registered from record 0011 item 4, sub-item "No annotation that changes the program beside it" (question 1020), before the build with the check exists: verifies in both modes (the two readings are the same tokens).
#include <cerastes.h>

#define STR(x) #x
#define LOG(msg, ...) char what[sizeof(#msg)]; __VA_ARGS__
#define DECL(n, ...) int v_##n = 0; __VA_ARGS__

int h(void)
    CERASTES_ENSURES(r, r == 24)
{
  LOG(start, CERASTES_CHECK(1 == 1);)
  DECL(a, CERASTES_CHECK(v_a == 0);)
  char text[sizeof(STR(CERASTES_CHECK(1)))];
  return (int)(sizeof(text) + sizeof(what)) + v_a;
}

// expect: rejected cerastes-line_directive_in_verify @ L9
// mode: c23
// c-only: in C++ an excess initializer is the front end's hard error #146, which a system region does not drop
// twin: tests/scalar/sysroute_free_quoted.c
// Pins: 0011 item 4 (question 628): a linemarker pair closed with flags `2 3` marks the primary's continuation as a system file; the walk never reports the continuation, so the only thing between that text and the encoder is `line_directive_in_verify` at the opening linemarker (audit SYS3, S1; probe q10.c): the excess initializer after the pair is read with the front end's relaxation (#1162 dropped) and must not be verified
// Pre-registered from audit SYS3 (S1) and the rule, before any run of this test: rejected line_directive_in_verify at the first linemarker (line 9), and no program_file_read_as_system (the pair has no include); the line is a question-160 candidate
#include <cerastes.h>

# 1 "foo.h" 1
int sysroute_lms_x;
# 12 "tests/scalar/negative/sysroute_linemarker_pair_system.c" 2 3
int sysroute_lms_a[3] = {1, 2, 3, 4};

int use(int x)
{
  return x;
}

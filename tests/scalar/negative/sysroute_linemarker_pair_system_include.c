// expect: rejected cerastes-program_file_read_as_system @ L12
// mode: c23, c++20
// twin: tests/scalar/sysroute_free_quoted.c
// Pins: 0011 item 4 (question 628): a pair closed with flags `2 3` marks the primary's continuation as a system file, and a file included below it by quotes inherits the front end's flag; the continuation itself is the program's own text (never marked by the walk), so the included file is refused at its include line in the primary (audit SYS3, S1; probe q4.c)
// Pre-registered from audit SYS3 (S1) and the rule, before any run of this test: rejected program_file_read_as_system at the quoted include after the flagged pair (line 12), the shape probe q4.c reported at its include line; the pair's own line_directive_in_verify is not expected because the new check is first and ends the run; a question-160 candidate
#include <cerastes.h>

# 1 "foo.h" 1
int sysroute_lmi_x;
# 11 "tests/scalar/negative/sysroute_linemarker_pair_system_include.c" 2 3
int sysroute_lmi_y;
#include "../headers/sysroute_multichar.h"

int use(int x)
{
  return x;
}

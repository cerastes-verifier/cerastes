/* The system fixture (record 0011 item 4 (c) and (d), question 1714): a system header's own #if and #elif lines, all of
   them accepted. The refused lines stand in sysfix_own_condition_*.h, one each: the rule reads a line in a skipped group
   too, so a header cannot hold a refused line that only some programs reach */
#include <sysfix_stdint_shapes.h>

/* accepted: ordinary constants, the last decimal that needs no suffix, a hexadecimal number from 2^63, an unsigned
   decimal from 2^63, a plain character constant */
#if 9223372036854775807 > 0 && 0x8000000000000000 > 0 && 9223372036854775808u > 0 && 'a' == 97
#define SYSFIX_OWN_PLAIN 1
#else
#define SYSFIX_OWN_PLAIN 0
#endif
/* accepted: a constant macro written on the line (the paste of a system file's own line is not read), and a list that the
   line reaches and that holds a number from 2^63 as the number of a use of a known constant macro */
#if SYSFIX_UL_C(5) > 0
#define SYSFIX_OWN_USE 1
#else
#define SYSFIX_OWN_USE 0
#endif
#if 0
#define SYSFIX_OWN_LIST 0
#elif SYSFIX_UL_PAREN > 0
#define SYSFIX_OWN_LIST 1
#else
#define SYSFIX_OWN_LIST 0
#endif
/* accepted (record 0011 item 4 (i), question 1715): a character outside ASCII in a replacement LIST, under a name of ASCII
   characters, that no condition reaches */
#define SYSFIX_NA_OK größe

/* (d) a system header's own evaluations: written, through its own macro, with its own macro in the operand */
#define PROBE_SYS_HAS_D(x) __has_include(x)
#define PROBE_SYSHDR <stddef.h>
#if __has_include(<stddef.h>) && PROBE_SYS_HAS_D(<stddef.h>) && __has_include(PROBE_SYSHDR)
#define PROBE_D 1
#else
#define PROBE_D 0
#endif

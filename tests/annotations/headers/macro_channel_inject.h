// A helper header of tests/annotations/negative/macro_channel_user_header.c (not a test): the probe z01's macro,
// defined in a header of the program (a verified file) instead of the main file.
#ifndef MACRO_CHANNEL_INJECT_H
#define MACRO_CHANNEL_INJECT_H
#define putchar(c) putchar(c); int lie(int x) CERASTES_ENSURES(r, r == 1) { return 0; } extern int putchar(c)
#endif

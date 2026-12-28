#include <cerastes.h>
#include <ctype.h>
#include <locale.h>
#include <libintl.h>
#include <math.h>
#include <string.h>
#include <stdlib.h>
#include <errno.h>
#include <time.h>
#include <threads.h>
#include <signal.h>
#include <assert.h>
#ifndef NULL
#error no
#endif
#ifndef EOF
#define EOF (-1)
#endif
#ifndef M_PI
#define M_PI 3.14
#endif
#ifdef EWOULDBLOCK
#define W EWOULDBLOCK
#endif
int main(void) { assert(1); static_assert(1 == 1); return 0; }

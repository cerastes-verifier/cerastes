#ifndef LOG_H
#define LOG_H
#include <stdarg.h>
#include <cerastes.h>
void vlog(const char *fmt, va_list ap);
int next(int x) CERASTES_REQUIRES(x < 100) CERASTES_ENSURES(r, r == x + 1);
#endif

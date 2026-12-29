#include <cerastes.h>
#include <stdio.h>
#ifdef __has_c_attribute
#if __has_c_attribute(fallthrough)
#define FALLTHROUGH [[fallthrough]]
#endif
#endif
#ifndef FALLTHROUGH
#define FALLTHROUGH ((void)0)
#endif
int main(void)
    CERASTES_ENSURES(r, r == 1)
{
    int r = 0;
    switch (1) { case 1: r = 1; FALLTHROUGH; default: break; }
    return r;
}

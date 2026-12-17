#include <ul_both.h>
#include <ul_after.h>
#if UL_BOTH != 1
#error "the later directory won"
#endif
#ifndef UL_AFTER
#error "the directory after was not searched"
#endif

int f(int x)
{
  return x;
}
